"""Original versus compiled C, with a hypothetical callee stack observer.

The observer is not a claim about real BIOS strcmp. It distinguishes frame
layout even where different SP/save offsets leave identical stack bytes.
"""
from pathlib import Path
import hashlib,json,random
import pytest
from compare_builds import exe_info
from elf32 import function_bytes
from mips_leaf import execute
from hog_model import Contract,model,state
from prepare_hog_frame import ROOT,PROOFS,bodies,sha,NAME

def compiled(version):
    if not PROOFS.exists():pytest.skip('Run python tests/prepare_hog_frame.py for local compiler evidence')
    reports=json.loads(PROOFS.read_text())[version];exact,clean=bodies();result=[]
    header_sha=sha((ROOT/'include/sf/recovered.h').read_bytes())
    config=json.loads((ROOT/'config/ps1_matching.json').read_text());fn=next(f for f in config['functions']if f['name']==NAME)
    target=fn['prototype_target_sha256'if version.startswith('prototype')else'target_sha256']
    for kind,body in [('exact',exact),('clean',clean)]:
        report=reports[kind]
        assert report['source']['body_sha256']==sha(body.encode()),'Re-run tests/prepare_hog_frame.py after HOG edits'
        assert report['source']['header_sha256']==header_sha,'Re-run tests/prepare_hog_frame.py after header edits'
        assert report['complete'] and len(report['trials'])==1
        trial=report['trials'][0];assert trial['compiler']=='gcc-2.7.2-cdk' and trial['status']=='compared'
        raw=function_bytes(ROOT/trial['artifact_elf'],NAME)
        assert sha(raw)==trial['code']['compiled_sha256']
        assert (sha(raw)==target)==(kind=='exact')
        result.append(raw)
    return result

@pytest.mark.parametrize('version',['retail-1.0','retail-1.1','prototype-1998-11-11'])
@pytest.mark.parametrize('profile',['standard','mutation'])
def test_EGSHogGetBlockByName_compiled_target_frame(sandbox,version,profile):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);prototype=version.startswith('prototype')
    expected_sha='ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if prototype else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'
    assert image['sha256']==expected_sha
    experiment,clean=compiled(version);entry=0x800d99f0 if prototype else 0x800dfd64
    original=image['data'][entry-image['load']:entry-image['load']+332]
    assert original==experiment and original!=clean
    base,length=sandbox;stack=base+length-0x40;compare=0x800e64d4 if prototype else 0x800ec884
    rng=random.Random('compiled frame '+profile);completed=attempts=calls=differences=0
    def run(code,initial,args,case):
        memory=initial.clone();contract=Contract(memory,args[0],args[2],case,profile);events=[];log=[];trace=[];registers=[]
        def response(values,unused_memory,unused_base):
            events.append((tuple(values[:2]),tuple(values[4:6])))
            return contract.compare(*values[:2])
        result,_=execute(code,entry,args,memory.arena,base,max_steps=8192,hooks={compare:response},hook_arg_counts={compare:6},call_trace=trace,stack_pointer=stack,global_pointer=image['gp'],data_regions={0:memory.ram,0x80000000:memory.ram},access_log=log,registers_out=registers)
        return result,memory,contract.events,events,log,trace,registers
    while completed<128:
        case=attempts;attempts+=1;assert attempts<12000
        initial,args,_,_=state(base,length,NAME,case,rng);oracle=initial.clone()
        try:model(NAME,oracle,args,Contract(oracle,args[0],args[2],case,profile))
        except ValueError:continue
        target=run(original,initial,args,case);actual=run(experiment,initial,args,case);baseline=run(clean,initial,args,case)
        detail=(version,profile,case,args)
        assert actual[0]==target[0] and actual[1].ram==target[1].ram and actual[1].arena==target[1].arena,detail
        assert actual[2:]==target[2:],detail
        assert baseline[0]==target[0] and baseline[1].ram==target[1].ram and baseline[1].arena==target[1].arena,detail
        differences+=baseline[3]!=target[3]
        for event in target[3]:
            words=tuple(int.from_bytes(initial.arena[stack-base-48+offset:stack-base-48+offset+4],'little')for offset in [16,20])
            assert event[1]==words,detail
        calls+=len(target[3]);completed+=1
    assert calls>0 and differences>0
