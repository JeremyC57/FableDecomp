# ctl.py [ROW..] : every row's own object with its new test (must pass), then with one error at a time in the row (the test must FAIL, not merely fail to link)
import os,sys,re,subprocess
assert os.environ.get("FABLE_ROOT"),"run e.sh first"
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_NR402_1'); w=R/'em'; w.mkdir(exist_ok=True); os.environ['FABLE_HDR_OVERLAY']=str(R/'inc'); e=V.env()
E={}
for l in (R/'ctl.txt').read_text().split('\n'):
    if l.strip(): a,x,y=l.split(' | '); a,_,h=a.partition(' @'); g=lambda s:s.replace('\\|','|').replace('\\\\','\1').replace('\\n','\n').replace('\1','\\'); E.setdefault(a,[]).append((g(x),g(y),h))
def run(exe):
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20); return r.returncode,(r.stdout.strip().split('\n') or [''])[-1][:80]
    except subprocess.TimeoutExpired: return 'timeout',''
GR={}
_ps=open('rebuild/build_candidates.ps1',encoding='latin-1').read()
for _a in (R/'in.txt').read_text().split():   # the row's own flags as the catalog has them
    _i=_ps.index("Address = '%s'"%_a); _m=re.search(r"CompilerFlags = '([^']*)'",_ps[_i:_ps.index('\n    }',_i)]); GR[_a]=[x for x in (_m[1].split() if _m else []) if x not in ('/O2','/Oy','/W3')]
for _q in (l.rstrip('\n').split('\t') for l in (open(S+'/lanes/CB2/extra/C_NR402_1/CATALOG_EDITS.tsv') if os.path.exists(S+'/lanes/CB2/extra/C_NR402_1/CATALOG_EDITS.tsv') else [])):   # and as the kit sets them
    if len(_q)>3 and _q[1]=='CompilerFlags': GR[_q[0]]=[x for x in _q[3].split() if x not in ('/O2','/Oy','/W3')]
print('flags',GR)
inc=['-I'+str(R/'inc'),'-I'+W+'/rebuild/include']
n=c=0
for a in a_[1:] or sorted(p.stem for p in (R/'et').glob('*.cpp')):
    U=(R/'e'/(a+'.cpp')).read_text(encoding='latin-1')
    _t=re.fullmatch(r'#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"','\n'.join(q for q in U.splitlines() if q.strip() and not q.startswith('//')))
    if _t and (R/'e'/(_t[1]+'.cpp')).exists(): U=(R/'e'/(_t[1]+'.cpp')).read_text(encoding='latin-1')   # a thin row of a row of the kit: the errors go into the text it includes
    T=(R/'et'/(a+'.cpp')).read_text(); own=re.search(r'#include "\.\./src/compiled/\S+"',T)
    for x,y,h in [('','','')]+E.get(a,[]):
        O=w/'inc'/'engine'; O.mkdir(parents=True,exist_ok=True); [q.unlink() for q in list(O.glob('*.h'))+list((w/'inc').glob('stlport/*.h'))]; H=''   # one error in a shared header: ROW @Header.h | old | new
        if h:
            h=h if '/' in h or h=='fable_string.h' else 'engine/'+h; q=R/'inc'/h; H=(q if q.exists() else Path(W)/'rebuild/include'/h).read_text(encoding='latin-1')
            if H.count(x)!=1: print('COUNT',a,h,repr(x),H.count(x)); continue
            for q in (R/'inc/engine').glob('*.h'): (O/q.name).write_bytes(q.read_bytes())
            (w/'inc'/h).parent.mkdir(exist_ok=True); (w/'inc'/h).write_text(H.replace(x,y),encoding='latin-1')
        elif x and U.count(x)!=1: print('COUNT',a,repr(x),U.count(x)); continue
        cpp=w/(a+'.u.cpp'); obj=w/(a+'.u.obj'); tc=w/(a+'.t.cpp'); to=w/(a+'.t.obj'); exe=w/(a+'.exe'); [p.unlink(missing_ok=True) for p in (obj,to,exe)]
        src=U.replace(x,y) if x and not h else U; os.environ['FABLE_HDR_OVERLAY']=str((w if h else R)/'inc'); cpp.write_text(src,encoding='latin-1')
        r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(cpp),str(obj)]+GR.get(a,[])+(['-I'+str(w/'inc')] if h else [])+inc,capture_output=True,text=True)
        if not obj.exists(): print('COMPILE',a,x[:50],(r.stdout+r.stderr)[-300:]); continue
        tc.write_text(T.replace(own.group(0),'#include "%s"'%cpp.name) if own else T)
        q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+str(R/'inc'),'/I'+W+'/rebuild/include',f'/Fo{to}',str(tc)],V.toolset_env(e))
        if not to.exists(): print('TEST COMPILE',a,q.stdout[-600:]); break
        l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}']+([] if own else [str(obj)])+[str(to)],V.toolset_env(e))
        z=run(exe) if exe.exists() else ('LINK',l.stdout[:3000]); good=z[0]==0 and 'PASS' in z[1]   # as the build judges it: exit code 0 and the PASS line; a program that breaks down has none
        if x: n+=1; c+=not good and z[0]!='LINK'
        print(('MISSED ' if good else 'caught ') if x else ('good ' if good else 'BAD TEST '),a,repr(x[:60]),z,flush=True)
        if not x and not good: break
print('CONTROLS',n,'caught',c)
