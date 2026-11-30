"""Explicit ignored-local m2c bootstrap. Status/ordinary tests never download."""
from pathlib import Path
import argparse,hashlib,json,os,re,subprocess,sys,zipfile
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').exists())
def load_pin(path=None):
    candidates=[ROOT/'config/m2c_toolchain.json',Path(__file__).with_name('m2c_toolchain.json')]
    pin=json.loads(Path(path or next(p for p in candidates if p.exists())).read_text())
    if pin.get('schema_version')!=1 or pin.get('repository')!='https://github.com/matt-kempster/m2c.git'or not re.fullmatch('[0-9a-f]{40}',pin.get('commit','')):
        raise ValueError('Invalid pinned m2c repository/revision')
    if pin.get('target')!='mipsel-gcc-c'or not re.fullmatch('[0-9a-f]{64}',pin.get('graphviz_sha256','')):
        raise ValueError('Invalid target or wheel hash')
    if not re.fullmatch(r'[0-9]+\.[0-9]+\.[0-9]+',pin.get('graphviz_version','')) or pin.get('graphviz_wheel')!='graphviz-'+pin['graphviz_version']+'-py3-none-any.whl':raise ValueError('Invalid wheel basename/version')
    return pin
def ignored_path(path,root=ROOT):
    path=Path(path).resolve();base=(Path(root)/'local').resolve()
    if not base.is_relative_to(Path(root).resolve())or not path.is_relative_to(base)or path==base:raise ValueError('Output/install must remain beneath ignored local/')
    return path
def tree_hash(path):
    records=[]
    for p in sorted(Path(path).rglob('*')):
        if p.is_file()and'__pycache__'not in p.parts and p.suffix!='.pyc':records.append([p.relative_to(path).as_posix(),hashlib.sha256(p.read_bytes()).hexdigest()])
    return hashlib.sha256(json.dumps(records,separators=(',',':')).encode()).hexdigest()
def paths(root=ROOT,pin=None):
    pin=pin or load_pin();tag='m2c-'+pin['commit'][:12]
    base=Path(root)/'local/toolchain'
    return base/tag,base/'m2c-deps',base/'m2c-downloads',base/(tag+'-install.json')

def verify_wheel_tree(wheel,deps):
    with zipfile.ZipFile(wheel)as archive:
        expected={name:archive.read(name)for name in archive.namelist()if name.startswith('graphviz/')and not name.endswith('/')}
    actual={p.relative_to(deps).as_posix():p.read_bytes()for p in (deps/'graphviz').rglob('*')if p.is_file()and'__pycache__'not in p.parts and p.suffix!='.pyc'}
    if not expected or actual!=expected:raise RuntimeError('Installed graphviz differs from pinned wheel contents')
def verify(pin,root=ROOT):
    repository,deps,downloads,receipt=paths(root,pin)
    for path in [repository,deps,downloads,receipt]:ignored_path(path,root)
    if not(repository/'m2c.py').is_file()or not receipt.is_file():raise RuntimeError('m2c not explicitly bootstrapped; run bootstrap_m2c.py --install')
    revision=subprocess.check_output(['git','-C',str(repository),'rev-parse','HEAD'],text=True).strip()
    if revision!=pin['commit']or subprocess.check_output(['git','-C',str(repository),'status','--porcelain'],text=True).strip():raise RuntimeError('m2c checkout is not pinned/clean')
    record=json.loads(receipt.read_text())
    expected=dict(commit=pin['commit'],graphviz_version=pin['graphviz_version'],graphviz_sha256=pin['graphviz_sha256'])
    if any(record.get(k)!=v for k,v in expected.items()):raise RuntimeError('m2c installation receipt/pin mismatch')
    if tree_hash(deps/'graphviz')!=record.get('graphviz_tree_sha256'):raise RuntimeError('Local graphviz source changed')
    if hashlib.sha256((repository/'m2c.py').read_bytes()).hexdigest()!=record.get('entry_sha256'):raise RuntimeError('m2c entry changed')
    return repository,deps,record
def install(pin,root=ROOT):
    repository,deps,downloads,receipt=paths(root,pin)
    for p in [repository,deps,downloads,receipt]:ignored_path(p,root)
    if not repository.exists():
        repository.mkdir(parents=True);subprocess.run(['git','init',str(repository)],check=True)
        subprocess.run(['git','-C',str(repository),'config','--local','core.autocrlf','false'],check=True)
        subprocess.run(['git','-C',str(repository),'config','--local','core.eol','lf'],check=True)
        subprocess.run(['git','-C',str(repository),'remote','add','origin',pin['repository']],check=True)
        subprocess.run(['git','-C',str(repository),'fetch','--depth=1','origin',pin['commit']],check=True)
        subprocess.run(['git','-c','core.autocrlf=false','-c','core.eol=lf','-C',str(repository),'checkout','--detach',pin['commit']],check=True)
    revision=subprocess.check_output(['git','-C',str(repository),'rev-parse','HEAD'],text=True).strip()
    if revision!=pin['commit']or subprocess.check_output(['git','-C',str(repository),'status','--porcelain'],text=True).strip():raise RuntimeError('Refusing to alter existing non-pinned/modified checkout')
    downloads.mkdir(parents=True,exist_ok=True);wheel=downloads/pin['graphviz_wheel']
    if not wheel.exists():subprocess.run([sys.executable,'-m','pip','download','--no-deps','--only-binary=:all:','--dest',str(downloads),'graphviz=='+pin['graphviz_version']],check=True)
    if hashlib.sha256(wheel.read_bytes()).hexdigest()!=pin['graphviz_sha256']:raise RuntimeError('Pinned graphviz wheel hash mismatch')
    if not(deps/'graphviz').exists():subprocess.run([sys.executable,'-m','pip','install','--no-deps','--no-compile','--target',str(deps),str(wheel)],check=True)
    verify_wheel_tree(wheel,deps)
    record=dict(commit=pin['commit'],graphviz_version=pin['graphviz_version'],graphviz_sha256=pin['graphviz_sha256'],
                graphviz_tree_sha256=tree_hash(deps/'graphviz'),entry_sha256=hashlib.sha256((repository/'m2c.py').read_bytes()).hexdigest())
    if receipt.exists()and json.loads(receipt.read_text())!=record:raise RuntimeError('Existing receipt differs; inspect local tool state manually')
    receipt.write_text(json.dumps(record,indent=2)+'\n');return verify(pin,root)
def run_m2c(assembly,pin=None,root=ROOT):
    pin=pin or load_pin();repository,deps,receipt=verify(pin,root)
    assembly=ignored_path(assembly,root);text=assembly.read_text()
    for line in text.splitlines():
        stripped=line.strip()
        if stripped.startswith('.')and stripped!='.text'and not re.fullmatch(r'\.L[0-9A-Fa-f]+:',stripped):raise ValueError('m2c adapter accepts only .text and local instruction labels; no data/include directives')
    env=dict(os.environ,PYTHONDONTWRITEBYTECODE='1',PYTHONPATH=str(deps))
    command=[sys.executable,str(repository/'m2c.py'),'--target',pin['target'],'--no-cache','--globals','used','--valid-syntax','--deterministic-vars',str(assembly)]
    result=subprocess.run(command,text=True,capture_output=True,env=env,cwd=root,timeout=60)
    return dict(returncode=result.returncode,stdout=result.stdout,stderr=result.stderr,command=command,tool=receipt)
def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--install',action='store_true');parser.add_argument('--pin',type=Path);args=parser.parse_args();pin=load_pin(args.pin)
    _,_,receipt=(install(pin)if args.install else verify(pin));print(json.dumps(dict(status='pinned',**receipt)))
if __name__=='__main__':main()
