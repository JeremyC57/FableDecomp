# syms.py ADDR... : compile each landed row with its catalog flags (run from the worktree root) and print its function COMDATs with selection
import os, sys, re, subprocess
R=os.getcwd(); LT='tools/decomp_pipeline/linux_lane/lane_tools'; sys.path.insert(0, os.path.join(R, LT, 'pk_all')); sys.dont_write_bytecode=True
import pk_all as P
S=os.environ['S']; OD=S+'/p4b/ep8/obj'
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
for a in sys.argv[1:]:
    src=os.environ.get('SRC') or 'rebuild/src/compiled/'+ent[a]['Source']
    fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
    o=f'{OD}/{a}.obj'
    r=subprocess.run([sys.executable,'-I',os.path.join(LT,'c32x','fx','cc.py'),src,o]+fl,capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): print(a,'COMPILE FAIL',r.stdout[-800:],r.stderr[-800:]); continue
    syms,secs,raw,relocs=P.coff(o); print(a, ' '.join(fl) or '-', sorted(P.functions(syms,secs)))
