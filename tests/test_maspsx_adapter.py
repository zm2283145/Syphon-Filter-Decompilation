"""Independent compiler/assembler regressions; no game instructions or bytes.

Fixtures are authored C or tiny synthetic assembler inputs solely for testing
the generic adapter. Recovered EGSListAdd remains clean C in its own source.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys
import pytest
ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/'local/build/maspsx_adapter_tests'
OUT.mkdir(parents=True,exist_ok=True)
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(ROOT/'tests'))
from elf32 import function_bytes
from mips_leaf import execute
pytestmark=pytest.mark.skipif(
    sys.platform!='linux' or not (ROOT/'local/toolchain/gcc-2.7.2-psx/cc1').is_file()
    or not shutil.which('mipsel-linux-gnu-as') or not shutil.which('mipsel-linux-gnu-ld'),
    reason='Requires bootstrapped pinned MIPS tools on Linux')
GP=0x80018000
ENTRY=0x80004000
INPUT=0x80070000
VALUE=0x13579bdf
ROWS=[]

def fingerprint():
    return {p.relative_to(ROOT/'local/toolchain/maspsx').as_posix():hashlib.sha256(p.read_bytes()).hexdigest()
            for p in (ROOT/'local/toolchain/maspsx').rglob('*.py') if '__pycache__' not in p.parts}

@pytest.fixture(scope='session',autouse=True)
def report_results():
    before=fingerprint()
    yield
    after=fingerprint()
    assert before==after
    (OUT/'adapter_regression_results.json').write_text(json.dumps({
        'scope':'Independent synthetic compiler/GP/load-delay tests; no game instruction fixtures.',
        'pinned_checkout_unchanged':True,'pinned_python_sha256':before,
        'adapter_sha256':hashlib.sha256((ROOT/'tools/maspsx_adapter.py').read_bytes()).hexdigest(),
        'cases':ROWS},indent=2)+'\n')

def source_assembly(name,extent,index,threshold):
    directory=OUT/'adapter_regression'/name
    directory.mkdir(parents=True,exist_ok=True)
    src,asm=directory/'fixture.i',directory/'fixture.s'
    bound='' if extent is None else str(extent)
    src.write_text(f'extern unsigned fixture_state[{bound}];\nunsigned independent_store(unsigned *source){{fixture_state[{index}]=*source;return fixture_state[{index}];}}\n')
    subprocess.run([str(ROOT/'local/toolchain/gcc-2.7.2-psx/cc1'),'-quiet','-O2',f'-G{threshold}','-mips1','-mcpu=3000','-msoft-float',str(src),'-o',str(asm)],cwd=ROOT,check=True)
    return directory,asm

def synthetic_assembly(name,externs,operand):
    directory=OUT/'adapter_regression'/name
    directory.mkdir(parents=True,exist_ok=True)
    asm=directory/'fixture.s'
    asm.write_text(externs+'\n.text\n.align 2\n.globl independent_store\n.ent independent_store\nindependent_store:\n\tlw\t$2,0($4)\n#nop\n\tsw\t$2,'+operand+'\n\tj\t$31\n\tnop\n.end independent_store\n')
    return directory,asm

def assemble(directory,asm,mode,threshold,dont_force=True,version='2.77',check=True):
    driver=ROOT/('local/toolchain/maspsx/maspsx.py' if mode=='stock' else 'tools/maspsx_adapter.py')
    obj=directory/(mode+'.o')
    with asm.open('rb') as stream:
        result=subprocess.run([sys.executable,str(driver),'--aspsx-version='+version,'--run-assembler',f'-G{threshold}',*(['--dont-force-G0'] if dont_force else []),'-o',str(obj)],cwd=ROOT,stdin=stream,capture_output=True,text=True)
    if check:assert result.returncode==0,result.stderr
    return obj,result

def link_execute(directory,obj,mode,symbol_address,index):
    ld=directory/(mode+'.ld');elf=directory/(mode+'.elf')
    ld.write_text(f'PROVIDE(fixture_state = 0x{symbol_address:08X});\n_gp = 0x{GP:08X};\nSECTIONS {{ .text 0x{ENTRY:08X} : SUBALIGN(4) {{ *(.text) }} /DISCARD/ : {{ *(.reginfo) *(.MIPS.abiflags) *(.comment) *(.note*) }} }}\n')
    subprocess.run(['mipsel-linux-gnu-ld','-T',str(ld),'-e','independent_store','-o',str(elf),str(obj)],cwd=ROOT,check=True,capture_output=True)
    code=function_bytes(elf,'independent_store')
    memory=bytearray(VALUE.to_bytes(4,'little')+bytes(12))
    target=symbol_address+4*index
    region=min(symbol_address,target)-16
    data=bytearray([0xa5]*64)
    result,_=execute(code,ENTRY,[INPUT],memory,INPUT,max_steps=64,data_regions={region:data},global_pointer=GP)
    actual=int.from_bytes(data[target-region:target-region+4],'little')
    return code,actual,result

# Eligible externs must get a load-delay NOP; other modes must remain bytewise
# identical. Placement tests exercise signed GPREL16 boundaries and LO carry.
CASES=[
    ('small_base',2,0,8,GP+0x100,True,'2.77',True),
    ('small_plus_negative_gp',2,1,8,GP-0x104,True,'2.77',True),
    ('positive_gprel_limit',2,1,8,GP+32760,True,'2.77',True),
    ('negative_gprel_limit',2,0,8,GP-32768,True,'2.77',True),
    ('threshold_four',1,0,4,GP+0x100,True,'2.77',True),
    ('over_four',2,1,4,GP+0x100,True,'2.77',False),
    ('large_signed_lo_carry',3,1,8,0x8001fffc,True,'2.77',False),
    ('zero_threshold',2,0,0,GP+0x100,True,'2.77',False),
    ('unknown_extent',None,0,8,GP+0x100,True,'2.77',False),
    ('forced_backend_g0',2,0,8,GP+0x100,False,'2.77',False),
    ('version_disallows_gp',2,0,8,GP+0x100,True,'2.08',False)]

@pytest.mark.parametrize('name,extent,index,threshold,address,dont_force,version,changes',CASES)
def test_compiler_gp_load_delay(name,extent,index,threshold,address,dont_force,version,changes):
    directory,asm=source_assembly(name,extent,index,threshold)
    result={}
    for mode in ['stock','extern_context']:
        obj,_=assemble(directory,asm,mode,threshold,dont_force,version)
        code,value,returned=link_execute(directory,obj,mode,address,index)
        result[mode]={'code':code,'value':value,'return':returned}
    assert result['extern_context']['value']==VALUE
    if changes:
        assert result['stock']['value']!=VALUE
        assert result['stock']['code']!=result['extern_context']['code']
    else:
        assert result['stock']['value']==VALUE
        assert result['stock']['code']==result['extern_context']['code']
    ROWS.append({'fixture':name,'kind':'compiler_C','threshold':threshold,'dont_force_G0':dont_force,'version':version,
                 'symbol_address':hex(address),'index':index,'adapter_changes_bytes':changes,
                 'stock_value':result['stock']['value'],'adapter_value':result['extern_context']['value'],
                 'stock_sha256':hashlib.sha256(result['stock']['code']).hexdigest(),
                 'adapter_sha256':hashlib.sha256(result['extern_context']['code']).hexdigest()})

def test_supported_plus_negative_addend():
    directory,asm=synthetic_assembly('plus_negative_addend','.extern fixture_state,0x8','fixture_state+-4')
    result={}
    for mode in ['stock','extern_context']:
        obj,_=assemble(directory,asm,mode,8)
        result[mode]=link_execute(directory,obj,mode,GP+0x104,-1)
    assert result['stock'][1]==result['extern_context'][1]==VALUE
    ROWS.append({'fixture':'plus_negative_addend','kind':'synthetic_ASM','stock_value':result['stock'][1],'adapter_value':result['extern_context'][1],
                 'scope':'Both modes correct; stock uses LUI while declared context selects valid GP addressing. No stock-hazard failure claimed here.'})

@pytest.mark.parametrize('extent,threshold,changes',[(8,8,True),(12,8,False),(8,0,False)])
def test_plain_minus_form_is_rejected_only_when_gp_eligible(extent,threshold,changes):
    name=f'plain_minus_{extent}_{threshold}'
    directory,asm=synthetic_assembly(name,f'.extern fixture_state,{extent}','fixture_state-4')
    aware_obj,result=assemble(directory,asm,'extern_context',threshold,check=False)
    if changes:
        assert result.returncode!=0 and 'Unsupported small-extern minus form' in result.stderr
        ROWS.append({'fixture':name,'status':'rejected_unsupported_shape','threshold':threshold})
    else:
        assert result.returncode==0,result.stderr
        stock_obj,_=assemble(directory,asm,'stock',threshold)
        aware=link_execute(directory,aware_obj,'extern_context',GP+0x104,-1)
        stock=link_execute(directory,stock_obj,'stock',GP+0x104,-1)
        assert aware[0]==stock[0] and aware[1]==stock[1]==VALUE
        ROWS.append({'fixture':name,'status':'unchanged_non_GP','threshold':threshold})

@pytest.mark.parametrize('externs,reason',[
    ('.extern fixture_state,4\n.extern fixture_state,8','Conflicting extern sizes'),
    ('.extern fixture_state,4+4','Unsupported extern-size expression'),
    ('.extern fixture_state,4\n.comm fixture_state,8\n.sdata\nfixture_state:\n.word 0','Extern/definition size conflict')])
def test_ambiguous_declarations_fail_closed(externs,reason):
    directory,asm=synthetic_assembly('bad_decl_'+str(len(ROWS)),externs,'fixture_state')
    _,result=assemble(directory,asm,'extern_context',8,check=False)
    assert result.returncode!=0 and reason in result.stderr
    ROWS.append({'fixture':reason,'status':'rejected_ambiguous_input'})

@pytest.mark.parametrize('operand',['fixture_state-0x4','fixture_state -4','fixture_state - 4','fixture_state +4','fixture_state+0x4','fixture_state($3)','fixture_state+4($3)','fixture_state -4($3)','fixture_state-0x4($3)'])
def test_unsupported_small_operand_spellings_fail_closed(operand):
    directory,asm=synthetic_assembly('unsupported_operand_'+str(len(ROWS)),'.extern fixture_state,8',operand)
    _,result=assemble(directory,asm,'extern_context',8,check=False)
    assert result.returncode!=0 and 'Unsupported small-extern' in result.stderr
    ROWS.append({'fixture':operand,'status':'rejected_unsupported_shape'})

@pytest.mark.parametrize('suffix',['($4)','+4($4)','+-4($4)','-4($4)'])
def test_indexed_small_extern_expands_absolutely_like_stock(suffix):
    # An indexed small-extern load: every spelling assembles to lui $at / addu $at,$at,$4 / lw ...($at), byte-identical
    # to the stock assembler (which does not know the extern is small). Indexed stores stay rejected (see above).
    name='indexed_load_'+suffix.replace('(','_').replace(')','').replace('$','').replace('+','p').replace('-','m')
    directory=OUT/'adapter_regression'/name
    directory.mkdir(parents=True,exist_ok=True)
    asm=directory/'fixture.s'
    asm.write_text('.extern fixture_state,8\n.text\n.align 2\n.globl independent_store\n.ent independent_store\nindependent_store:\n'
                   '\tlw\t$2,fixture_state'+suffix+'\n\taddu\t$2,$2,$5\n\tj\t$31\n\tnop\n.end independent_store\n')
    codes={}
    for mode in ['stock','extern_context']:
        obj,_=assemble(directory,asm,mode,8)
        ld=directory/(mode+'.ld');elf=directory/(mode+'.elf')
        ld.write_text(f'PROVIDE(fixture_state = 0x{GP+0x100:08X});\n_gp = 0x{GP:08X};\nSECTIONS {{ .text 0x{ENTRY:08X} : SUBALIGN(4) {{ *(.text) }} /DISCARD/ : {{ *(.reginfo) *(.MIPS.abiflags) *(.comment) *(.note*) }} }}\n')
        subprocess.run(['mipsel-linux-gnu-ld','-T',str(ld),'-e','independent_store','-o',str(elf),str(obj)],cwd=ROOT,check=True,capture_output=True)
        codes[mode]=function_bytes(elf,'independent_store')
    assert codes['stock']==codes['extern_context']
    words=[int.from_bytes(codes['stock'][i:i+4],'little') for i in range(0,len(codes['stock']),4)]
    assert any(w>>16==0x3c01 for w in words) and 0x00240821 in words  # lui $at ; addu $at,$at,$a0
    assert all((w>>21)&31!=28 and (w>>16)&31!=28 for w in words)  # $gp is never used
    ROWS.append({'fixture':name,'status':'indexed_absolute_like_stock'})

def test_absolute_la_spells_out_aspsx_expansion():
    directory=OUT/'adapter_regression'/'absolute_la'
    directory.mkdir(parents=True,exist_ok=True)
    asm=directory/'fixture.s'
    asm.write_text('.extern fixture_state,4\n.text\n.align 2\n.globl independent_store\n.ent independent_store\nindependent_store:\n\tla\t$2,fixture_state\n\tj\t$31\n\tnop\n.end independent_store\n')
    words={}
    for flags in ([],['--absolute-la']):
        obj=directory/('abs.o' if flags else 'gp.o')
        with asm.open('rb') as stream:
            result=subprocess.run([sys.executable,str(ROOT/'tools/maspsx_adapter.py'),'--aspsx-version=2.77','--run-assembler','-G8','--dont-force-G0',*flags,'-o',str(obj)],cwd=ROOT,stdin=stream,capture_output=True,text=True)
        assert result.returncode==0,result.stderr
        ld=directory/(obj.stem+'.ld');elf=directory/(obj.stem+'.elf')
        ld.write_text(f'PROVIDE(fixture_state = 0x{GP+0x100:08X});\n_gp = 0x{GP:08X};\nSECTIONS {{ .text 0x{ENTRY:08X} : SUBALIGN(4) {{ *(.text) }} /DISCARD/ : {{ *(.reginfo) *(.MIPS.abiflags) *(.comment) *(.note*) }} }}\n')
        subprocess.run(['mipsel-linux-gnu-ld','-T',str(ld),'-e','independent_store','-o',str(elf),str(obj)],cwd=ROOT,check=True,capture_output=True)
        code=function_bytes(elf,'independent_store')
        words[bool(flags)]=[int.from_bytes(code[i:i+4],'little') for i in range(0,len(code),4)]
    assert words[False][0]==0x27820000|0x100
    address=GP+0x100
    assert words[True][0]==0x3C020000|((address+0x8000)>>16)&0xFFFF
    assert 0x24420000|(address&0xFFFF) in words[True] and all(w>>16!=0x2782 for w in words[True])
    ROWS.append({'fixture':'absolute_la','status':'GP by default; absolute lui/addiu with --absolute-la'})

def test_negative_immediate_sltu_expands_through_at():
    # SF1's assembler: unsigned compare against a constant >= 0xFFFF8000 uses li $at (see SLTU_AT in the adapter).
    text='\t.text\n\tsltu\t$2,$4,-1\n\tsltu\t$3,$5,7\n'
    out=subprocess.run([sys.executable,'tools/maspsx_adapter.py','--aspsx-version=2.77'],input=text,cwd=ROOT,
                       capture_output=True,text=True,check=True).stdout
    lines=[l.split('#',1)[0].strip() for l in out.splitlines() if l.split('#',1)[0].strip()]
    assert lines[lines.index('li\t$at,-1')+1]=='sltu\t$2,$4,$at'
    assert 'sltu\t$3,$5,7' in lines
