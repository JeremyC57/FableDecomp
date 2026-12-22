"""kit_tests.py KIT [addr...]: run the behaviour test of every row of a built kit as the landing gate does (verify_and_land.behaviour_of: test alone, then linked with the row object).
The staged sources, tests and headers are read from the kit's stage/ through a copy of the include tree; the worktree is not changed. The pre-check does not run tests.
Env S (scratch lane root) and W (a clean worktree that holds rebuild/tests). Keep the output as <kit>/logs/kit_tests.log; ship.sh asks for it (one-gate kits). Written by NE2, 2026-12-22."""
import sys,os,re,subprocess,shutil
from pathlib import Path
S,W=os.environ['S'],os.environ['W']; K=sys.argv[1]; only=set(sys.argv[2:]); os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
def _rt(exe,args,e):
    cmd=([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    for t in (60,170):   # a cold or hung Wine tool: one retry
        try: return subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=t,stdin=subprocess.DEVNULL)
        except subprocess.TimeoutExpired: pass
    return subprocess.CompletedProcess(cmd,124,'','timeout')
V.run_tool=_rt
KD=S+'/codex_review/kits/'+K; T=Path(S+'/kit_tests/'+K+'.'+str(os.getpid())); shutil.rmtree(T,ignore_errors=True); (T/'w').mkdir(parents=True)
shutil.copytree('rebuild/include',T/'rebuild/include')
if os.path.isdir(KD+'/stage/rebuild/include'): shutil.copytree(KD+'/stage/rebuild/include',T/'rebuild/include',dirs_exist_ok=True)
PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); LT='tools/decomp_pipeline/linux_lane/lane_tools/'; e=V.env(); bad=0
rows=[r for r in open(KD+'/rows.txt').read().split() if not only or r in only]
def f(k,p):
    q=KD+'/stage/rebuild/'+k+'/'+p; return q if os.path.exists(q) else 'rebuild/'+k+'/'+p
for a in rows:   # every staged source goes to its own path in the copy, so Option S includes resolve to the staged text
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; s=re.search(r"Source = '([^']*)'",b)[1]; d=T/'rebuild/src/compiled'/s; d.parent.mkdir(parents=True,exist_ok=True); shutil.copyfile(f('src/compiled',s),d)
for a in rows:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    s=T/'rebuild/src/compiled'/g('Source'); o=T/'w'/(a+'.obj'); fl=[x for x in g('CompilerFlags').split() if x not in('/O2','/Oy','/W3')]
    r=subprocess.run(['timeout','200','nice','-n','10','python3','-I',LT+'c32x/fx/cc.py',str(s),str(o),'-I'+str(T/'rebuild/include')]+fl,capture_output=True,text=True)
    if not o.exists(): print(a,'ROW_COMPILE_FAIL',(r.stdout+r.stderr)[-300:]); bad+=1; continue
    t=open(f('tests',g('TestSource'))).read(); old=V.cl; V.cl=lambda x,y,old=old:old(x[:-1]+['/I'+str(T/'rebuild/include')]+x[-1:],y)
    res=V.behaviour_of(t,a,g('PassPattern'),T/'w',e,o); V.cl=old; print(a,res,flush=True); bad+=res!='PASS'
shutil.rmtree(T,ignore_errors=True)
print('KIT_TESTS',K,len(rows),'rows,',bad,'not PASS')
