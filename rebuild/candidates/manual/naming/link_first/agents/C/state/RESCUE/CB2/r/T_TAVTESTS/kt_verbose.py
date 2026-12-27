"""kit_tests.py KIT [addr...]: run the behaviour test of every row of a built kit as the landing gate does (verify_and_land.behaviour_of: test alone, then linked with the row object).
The staged sources, tests and headers are read from the kit's stage/ through a copy of the include tree; the worktree is not changed. The pre-check does not run tests.
Env S (scratch lane root) and W (a clean worktree that holds rebuild/tests). Keep the output as <kit>/logs/kit_tests.log; ship.sh asks for it (one-gate kits). Written by NE2, 2026-12-22;
the same day corrected: tests now see the staged headers and sources (FABLE_HDR_OVERLAY)."""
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
# (NE3, 2026-12-22) the staged tests too: an include-only funclet test (`#include "../tests/..."`) must read the parent's staged test, as in the landed tree
if os.path.isdir(KD+'/stage/rebuild/tests'): shutil.copytree(KD+'/stage/rebuild/tests',T/'rebuild/tests',dirs_exist_ok=True)
PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
# B7, 2026-12-23: the catalog as the landing will write it (CATALOG_EDITS.tsv), and a copy of it beside the staged sources: cc.py reads a row's Compiler (toolset) there
if os.path.exists(KD+'/CATALOG_EDITS.tsv'):
    for l in open(KD+'/CATALOG_EDITS.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)<4: continue
        i=PS.index("Address = '%s'"%q[0]); j=PS.index('\n    }',i); b=PS[i:j]; v="%s = '%s'"%(q[1],q[2]); w="%s = '%s'"%(q[1],q[3])
        if w in b: continue
        if q[3]=='-': b=b.replace(v,'')   # the edit takes the field away
        else: b=b.replace(v,w) if v in b else b+'\n        '+w
        PS=PS[:i]+b+PS[j:]
(T/'rebuild').mkdir(exist_ok=True); open(T/'rebuild/build_candidates.ps1','w',encoding='utf-8-sig').write(PS)
def verb(text,a,patt,work,e,sobj):
    import re
    tp=work/(a+'.test.cpp'); tp.write_text(text,encoding='utf-8'); to=work/(a+'.t.obj'); out=[]
    tc=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%to,str(tp)],e)
    if not to.exists(): return 'TCC_FAIL '+(tc.stdout or '')[-300:]
    for nm,objs in (('ALONE',[to]),('WITH_ROW',[sobj,to])):
        x=work/(a+nm+'.exe'); lk=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x]+[str(o) for o in objs],V.toolset_env(e))
        if lk.returncode or not x.exists(): out.append(nm+': no link '+' '.join(re.findall(r'(?:LNK\d+: )[^\n]{0,90}',lk.stdout or '')[:2])); continue
        try: r=subprocess.run(([V.WINE] if V.WINE else [])+[str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=60); out.append('%s: rc %d %s'%(nm,r.returncode,(r.stdout or '').strip()[:140]))
        except subprocess.TimeoutExpired: out.append(nm+': timeout')
    return ' | '.join(out)
LT='tools/decomp_pipeline/linux_lane/lane_tools/'; bad=0
os.environ['FABLE_HDR_OVERLAY']=str(T/'rebuild/include'); e=V.env()   # the copy is searched before rebuild/include, also for ../src (a '/I/unix/path' switch does not survive tool_args under Wine)
assert T.name in e['INCLUDE'].split(';')[1],e['INCLUDE']
rows=[r for r in open(KD+'/rows.txt').read().split() if not only or r in only]
def f(k,p):
    q=KD+'/stage/rebuild/'+k+'/'+p; return q if os.path.exists(q) else 'rebuild/'+k+'/'+p
for a in rows:   # every staged source goes to its own path in the copy, so Option S includes resolve to the staged text
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; s=re.search(r"Source = '([^']*)'",b)[1]; d=T/'rebuild/src/compiled'/s; d.parent.mkdir(parents=True,exist_ok=True); shutil.copyfile(f('src/compiled',s),d)
for a in rows:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    s=T/'rebuild/src/compiled'/g('Source'); o=T/'w'/(a+'.obj'); fl=[x for x in g('CompilerFlags').split() if x not in('/O2','/Oy','/W3')]
    r=subprocess.run(['timeout','200','nice','-n','10','python3','-I',LT+'c32x/fx/cc.py',str(s),str(o),'-I'+str(T/'rebuild/include')]+fl,capture_output=True,text=True)
    (T/'w'/(a+'.cpp')).write_text(V.vc71(Path(s).read_text(encoding='utf-8')),encoding='utf-8')   # as verify_and_land.parity_of leaves it: 95 landed tests include "<address>.cpp" (account B, 2026-12-23)
    if not o.exists(): print(a,'ROW_COMPILE_FAIL',(r.stdout+r.stderr)[-300:]); bad+=1; continue
    t=open(f('tests',g('TestSource'))).read()
    res=verb(t,a,g('PassPattern'),T/'w',e,o); print(a,res,flush=True); bad+=res!='PASS'
shutil.rmtree(T,ignore_errors=True)
print('KIT_TESTS',K,len(rows),'rows,',bad,'not PASS')
