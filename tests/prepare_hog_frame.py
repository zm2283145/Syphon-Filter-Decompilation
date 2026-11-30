"""Prepare ignored compiler evidence for the authored HOG frame-area tests.

Requires local original inputs and the pinned PS1 tools. The diagnostic variant
removes only our documented storage declaration, never original instructions.
Run explicitly; ordinary host tests do not download or require these tools.
"""
from pathlib import Path
import hashlib,json,subprocess,sys,uuid
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from matching import source_bodies,linux_run
NAME='EGSHogGetBlockByName'
GAP='''#ifdef SF_PS1_MATCHING
    /* Observed target-frame area only; original purpose/declaration unknown. */
    uint8_t observed_frame_area_10[8];
#endif'''
PROOFS=ROOT/'local/build/hog_frame_proofs.json'
def sha(data):return hashlib.sha256(data).hexdigest()
def bodies():
    _,body=source_bodies()[NAME]
    if body.count(GAP)!=1:raise ValueError('Review HOG frame-area source before preparing variants')
    return body,body.replace(GAP,'',1)
def main():
    if not sys.platform.startswith('linux'):
        linux_run(['python3','tests/prepare_hog_frame.py']);return
    body,clean=bodies();directory=ROOT/'local/build/hog_frame';directory.mkdir(parents=True,exist_ok=True)
    candidate=directory/'clean.c';candidate.write_text('#include "sf/recovered.h"\n'+clean+'\n')
    run=uuid.uuid4().hex[:12];reports={}
    for version in ['retail-1.0','retail-1.1','prototype-1998-11-11']:
        reports[version]={}
        for kind in ['exact','clean']:
            out='hog-frame-'+run+'-'+version+'-'+kind
            args=[sys.executable,'tools/probe_matching.py',NAME,'--build',version,'--compiler','gcc-2.7.2-cdk','--out',out]
            if kind=='clean':args+=['--candidate',str(candidate)]
            subprocess.run(args,cwd=ROOT,check=True)
            report=json.loads((ROOT/'local/probes'/out/'results.json').read_text())
            trial=report['trials'][0]
            assert report['complete'] and trial['status']=='compared'
            assert trial['exact']==(kind=='exact')
            assert report['source']['body_sha256']==sha((body if kind=='exact'else clean).encode())
            reports[version][kind]=report
    PROOFS.write_text(json.dumps(reports,indent=2)+'\n')
    print('Prepared six current shared-source HOG compiler comparisons.')
if __name__=='__main__':main()
