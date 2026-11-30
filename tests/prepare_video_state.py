"""Explicitly prepare ignored PS1 evidence for the faithful video-state setter.

The setter stays nonmatching; compiled behavior is checked below an exact caller.
Requires supplied originals and pinned tools, never runs during normal tests.
"""
from pathlib import Path
import hashlib,json,subprocess,sys,uuid
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from matching import linux_run,source_bodies
PROOFS=ROOT/'local/build/video_state_proofs.json'
NAMES=['SetVideoMode','EGSDeviceSetVideoType']
def sha(data):return hashlib.sha256(data).hexdigest()

def main():
    if not sys.platform.startswith('linux'):
        linux_run(['python3','tests/prepare_video_state.py']);return
    names=source_bodies();behavior=json.loads((ROOT/'config/behavior_recovered_functions.json').read_text())
    setter=next(f for f in behavior['functions'] if f['name']=='SetVideoMode')
    assert setter['matching'] is setter['matching_slot_eligible'] is False
    run=uuid.uuid4().hex[:12];reports={}
    for version in ['retail-1.0','retail-1.1','prototype-1998-11-11']:
        reports[version]={}
        for name in NAMES:
            output='video-state-'+run+'-'+version+'-'+name
            args=[sys.executable,'tools/probe_matching.py',name,'--build',version,'--compiler','gcc-2.7.2-cdk','--out',output]
            if name=='SetVideoMode':args+=['--target-sha256',setter['prototype_target_sha256' if version.startswith('prototype') else 'target_sha256']]
            subprocess.run(args,cwd=ROOT,check=True)
            report=json.loads((ROOT/'local/probes'/output/'results.json').read_text());trial=report['trials'][0]
            assert report['complete'] and trial['status']=='compared'
            assert trial['exact']==(name!='SetVideoMode')
            assert report['source']['body_sha256']==sha(names[name][1].encode())
            reports[version][name]=report
    PROOFS.parent.mkdir(parents=True,exist_ok=True)
    PROOFS.write_text(json.dumps(reports,indent=2)+'\n')
    print('Prepared six current shared-source video-state compiler comparisons; setter remains nonmatching.')
if __name__=='__main__':main()
