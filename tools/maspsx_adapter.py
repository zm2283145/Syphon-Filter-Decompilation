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

class ExternAwareProcessor(maspsx.MaspsxProcessor):
    def preprocess_lines(self):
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
                if suffix.lstrip().startswith('-'):
                    raise ValueError('Unsupported small-extern minus form: '+operand)
                if suffix and not re.fullmatch(r'\+-?[0-9]+',suffix):
                    raise ValueError('Unsupported small-extern operand form: '+operand)

def main():
    maspsx.MaspsxProcessor=ExternAwareProcessor
    runpy.run_path(str(TOOL/'maspsx.py'),run_name='__main__')

if __name__=='__main__':main()
