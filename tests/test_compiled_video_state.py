"""Original and compiled C agree on scoped video state; setter bytes still differ."""
from pathlib import Path
import hashlib,json,random,sys
import pytest
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from matching import source_bodies
from probe_matching import inspect_artifact
from matching import rodata_status
from mips_leaf import execute
from test_video_callers import image,code,HASHES
from video_model import SLOTS,state
PROOFS=ROOT/'local/build/video_state_proofs.json'
def sha(data):return hashlib.sha256(data).hexdigest()

def compiled(version,name):
    if not PROOFS.is_file():pytest.skip('Run tests/prepare_video_state.py explicitly with local inputs/tools')
    report=json.loads(PROOFS.read_text())[version][name];trial=report['trials'][0]
    assert report['source']['body_sha256']==sha(source_bodies()[name][1].encode()),'Re-prepare video state after body changes'
    assert report['source']['header_sha256']==sha((ROOT/'include/sf/recovered.h').read_bytes()),'Re-prepare video state after header changes'
    assert report['bindings']['config_sha256']==sha((ROOT/'config/ps1_matching.json').read_bytes()),'Re-prepare video state after binding changes'
    assert report['bindings']['recovered_manifest_sha256']==sha((ROOT/'config/recovered_functions.json').read_bytes())
    assert report['input']['sha256']==HASHES[version] and report['complete']
    assert trial['compiler']=='gcc-2.7.2-cdk' and trial['compiler_extra_flags']==[] and trial['status']=='compared'
    assert trial['assembler_flags']==['-G8','--dont-force-G0']
    entry=SLOTS[name][1 if version.startswith('prototype') else 0]
    artifact=ROOT/trial['artifact_elf'];raw,sections=inspect_artifact(artifact,name,entry)
    assert rodata_status({},sections) is None
    assert sha(raw)==trial['code']['compiled_sha256'] and len(raw)==(16 if name=='SetVideoMode' else 36)
    assert trial['exact']==(name!='SetVideoMode')
    return raw

@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',['SetVideoMode','EGSDeviceSetVideoType'])
def test_original_vs_compiled_video_state(sandbox,version,name):
    im=image(version);proto=version.startswith('prototype');base,length=sandbox
    entry,original_code=code(im,name,proto);compiled_code=compiled(version,name)
    original_callees=dict([code(im,'SetVideoMode',proto)]) if name=='EGSDeviceSetVideoType' else {}
    compiled_callees={SLOTS['SetVideoMode'][1 if proto else 0]:compiled(version,'SetVideoMode')} if original_callees else {}
    rng=random.Random('compiled video');differences=set()
    for case in range(1024):
        initial,value,args,out=state(base,length,proto,case,rng);results=[]
        for body,callees in [(original_code,original_callees),(compiled_code,compiled_callees)]:
            memory=initial.clone();regs=[];log=[];calls=[]
            result,_=execute(body,entry,[value],memory.regions[base],base,max_steps=128,code_regions=callees,
              stack_pointer=base+length-0x40,global_pointer=im['gp'],data_regions={a:b for a,b in memory.regions.items() if a!=base},
              access_log=log,call_trace=calls,registers_out=regs)
            results.append((result,memory.regions,log,calls,regs))
        left,right=results
        assert left[:4]==right[:4],(version,name,case,hex(value))
        changed={i for i,(a,b) in enumerate(zip(left[4],right[4])) if a!=b}
        assert changed<={1,3},(version,name,case,changed)
        differences.update(changed)
    assert differences=={1,3} # Documented caller-clobbered AT/V1; not byte identity.
