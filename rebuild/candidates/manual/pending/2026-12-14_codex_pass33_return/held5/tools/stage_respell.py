# stage_respell.py <repo> <codex respell dir> <stage dir> addr... : copy Codex's respell unit <addr>/<addr>.cpp and <addr>_test.cpp to the landed row's
# Source / TestSource paths under <stage dir>/rebuild (text copies; nothing from the package is run).
import sys,re,os,shutil
repo,X,st=sys.argv[1:4]
ps=open(repo+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
for a in sys.argv[4:]:
    kv=ent[a]; d=st+'/rebuild/src/compiled/'+kv['Source']; t=st+'/rebuild/tests/'+kv['TestSource']
    os.makedirs(os.path.dirname(d),exist_ok=True); os.makedirs(os.path.dirname(t),exist_ok=True)
    shutil.copy(f'{X}/{a}/{a}.cpp',d); shutil.copy(f'{X}/{a}/{a}_test.cpp',t)
    tt=open(t,errors='replace').read(); print(a,kv['Source'],'pass' if kv.get('PassPattern','') in tt else 'NO_PASS_PATTERN', 'flags='+kv.get('CompilerFlags','-'), 'srcflags='+(re.search(r'// Flags:(.*)',open(d,errors="replace").read()) or [0,'-'])[1].strip())
