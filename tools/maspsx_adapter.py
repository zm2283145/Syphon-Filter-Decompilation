"""Generic maspsx adapter: declared extern sizes inform GP decisions.

The pinned checkout is imported unchanged. This adds symbol metadata before
its normal processing; no instruction text or target addresses are rewritten.
"""
from pathlib import Path
import re,runpy,sys
ROOT=Path(__file__).resolve().parents[1]
TOOL=ROOT/'local/toolchain/maspsx'
sys.path.insert(0,str(TOOL))
import maspsx

ABSOLUTE_EXTERNS=()
ABSOLUTE_LA=False
# SF1's assembler expands `sltu rd,rs,-N` (an unsigned compare against a constant >= 0xFFFF8000, e.g.
# `x < 0xFFFFFFFF`) as `li $at,-N; sltu rd,rs,$at`, although maspsx's 2.77 profile (sltu_at off from 2.60)
# leaves it to GNU as, which emits `sltiu rd,rs,-N`. Evidence (local scan of the US retail MAIN text outside
# the embedded PCHAN.HOG and of the qualified code of all 17 overlay banks): the $at form occurs at
# 0x80084590 and 0x80086A70 and a negative-immediate sltiu occurs nowhere, so the expansion is applied to
# every SF1 build. No credited row contains either form.
SLTU_AT=True

class ExternAwareProcessor(maspsx.MaspsxProcessor):
    def __init__(self,*args,**kwargs):
        if SLTU_AT:
            kwargs['sltu_at']=True
        super().__init__(*args,**kwargs)

    def preprocess_lines(self):
        if ABSOLUTE_EXTERNS:
            # Symbols that the original module reached with absolute (lui)
            # addressing although the compiler saw a small extern: drop their
            # size directive so neither GP selection nor GNU as treats them as small.
            # Ported from SF2 tools/maspsx_adapter.py (claude/sf2-main-b 81548c3).
            self.lines=[line for line in self.lines if not re.fullmatch(
                r'\s*\.extern\s+('+'|'.join(map(re.escape,ABSOLUTE_EXTERNS))+r')\s*,.*',
                line.split('#',1)[0].rstrip())]
        super().preprocess_lines()
        # The CLI otherwise appends a trailing-G0 for GNU as. Do not enable
        # extern GP selection when the effective backend threshold is zero.
        if '--dont-force-G0' not in sys.argv or not self.gp_allow:
            return
        externs={}
        for line in self.lines:
            text=line.split('#',1)[0].strip()
            match=re.fullmatch(r'\.extern\s+([A-Za-z_.$][A-Za-z_0-9.$]*)\s*,\s*(0[xX][0-9a-fA-F]+|[0-9]+)\s*',text)
            if not match:
                if text.startswith('.extern') and ',' in text:
                    raise ValueError('Unsupported extern-size expression: '+text)
                continue
            symbol=match[1]
            size=int(match[2],16 if match[2].lower().startswith('0x') else 10)
            if symbol in externs and externs[symbol]!=size:
                raise ValueError('Conflicting extern sizes: '+symbol)
            externs[symbol]=size
        for symbol,size in externs.items():
            if 0<size<=self.sdata_limit and self.gp_allow:
                for definitions in [self.sdata_entries,self.sbss_entries]:
                    if symbol in definitions and definitions[symbol]!=size:
                        raise ValueError('Extern/definition size conflict: '+symbol)
                self.sdata_entries.setdefault(symbol,size)
        if ABSOLUTE_LA and not self.gp_allow_la:
            # ASPSX before 2.80 never selects GP addressing for la (maspsx
            # gp_allow_la), but GNU as would from the small .extern size. Spell
            # out its absolute expansion for plain small-extern la operands.
            sized={symbol for symbol,size in externs.items() if 0<size<=self.sdata_limit}
            lines=[];reorder=True
            for line in self.lines:
                text=maspsx.strip_comments(line).strip()
                if text in ('.set\tnoreorder','.set noreorder'):reorder=False
                elif text in ('.set\treorder','.set reorder'):reorder=True
                match=re.fullmatch(r'la\s+(\$[0-9a-z]+)\s*,\s*([A-Za-z_.$][A-Za-z_0-9.$]*)',text)
                if match and match[2] in sized:
                    if not reorder:raise ValueError('Unsupported noreorder la: '+text)
                    lines+=[f'lui\t{match[1]},%hi({match[2]})',f'addiu\t{match[1]},{match[1]},%lo({match[2]})']
                    continue
                lines.append(line)
            self.lines=lines
        # Pinned _uses_gp understands symbol+N and symbol+-N, but not symbol-N.
        # Fail closed for that unresolved small-extern shape, rather than
        # silently emitting a store with the same load-delay defect.
        small={symbol for symbol,size in externs.items() if 0<size<=self.sdata_limit}
        for line in self.lines:
            text=maspsx.strip_comments(line)
            pieces=text.split(None,1)
            if len(pieces)!=2 or pieces[0] not in (*maspsx.load_mnemonics,*maspsx.store_mnemonics,'la'):
                continue
            # Preserve the lexical operand: whitespace/minus forms can evade
            # the pinned parser's basename lookup even when GNU as accepts them.
            if ',' not in pieces[1]:continue
            operand=pieces[1].split(',',1)[1].strip()
            for symbol in small:
                match=re.match(r'^'+re.escape(symbol)+r'(?![A-Za-z_0-9.$])(.*)$',operand)
                if not match:continue
                suffix=match[1]
                # An indexed small-extern LOAD: GNU as expands every spelling (sym($r), sym+N($r), sym+-N($r), sym-N($r))
                # absolutely, lui $at,%hi(sym+N); addu $at,$at,$r; load rt,%lo(sym+N)($at), as ASPSX does in retail
                # (DoSoundTick 0x800C3ADC: lui $1,0x8011; addu $1,$1,$2; lhu $3,26688($1)). Indexed STORES stay
                # rejected: GNU as gives them `addu $at,$r,$gp` for sym($r)/sym+N($r) and no retail evidence exists. Round 10.
                if pieces[0] in maspsx.load_mnemonics and re.fullmatch(r'(?:\+-?[0-9]+|-[0-9]+)?\(\$[0-9a-z]+\)',suffix):continue
                if suffix.lstrip().startswith('-'):
                    raise ValueError('Unsupported small-extern minus form: '+operand)
                if suffix and not re.fullmatch(r'\+-?[0-9]+',suffix):
                    raise ValueError('Unsupported small-extern operand form: '+operand)

def main():
    global ABSOLUTE_EXTERNS,ABSOLUTE_LA
    if '--absolute-la' in sys.argv:
        sys.argv.remove('--absolute-la')
        ABSOLUTE_LA=True
    for arg in list(sys.argv):
        if arg.startswith('--absolute-externs='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if not all(re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --absolute-externs name list: '+arg)
            ABSOLUTE_EXTERNS=names
    maspsx.MaspsxProcessor=ExternAwareProcessor
    runpy.run_path(str(TOOL/'maspsx.py'),run_name='__main__')

if __name__=='__main__':main()
