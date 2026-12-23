#!/usr/bin/env python3
"""cmpinc.py ROWS OUT.tsv [NEWINC] [k n] : every landed row of ROWS compiled with HEAD's headers and with NEWINC in front (same source path); whole objects compared
(coordinator/objeq_rename.py, no map). OUT: row, result (EQUAL / DIFFERS / NEWFAIL / OLDFAIL), first differences. Rows already in OUT are skipped. Part k of n."""
import os,sys,re,subprocess,pickle,time
from pathlib import Path
S=os.environ['S']; L=os.environ['L']; W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline'); sys.argv,av=['x'],sys.argv
import verify_and_land as V
def rt(exe,args,e,_t=100):
    cmd=['nice','-n','10']+([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    try: return subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd,124,'','TIMEOUT')
V.run_tool=rt; C,ent=pickle.load(open(L+'/incl.pkl','rb')); NEW=av[3] if len(av)>3 else L+'/tree/include'; k,n=(int(av[4]),int(av[5])) if len(av)>5 else (0,1)
O=L+'/t/%d'%k; os.makedirs(O,exist_ok=True)
def cc(a,obj,inc):
    kv=ent[a]; V.use_toolset(kv.get('Compiler','')); fl=V.BASE_FLAGS+[f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]; e=dict(V.env())
    if inc: e['INCLUDE']='Z:'+inc.replace('/','\\')+';'+e['INCLUDE']
    if os.path.exists(obj): os.remove(obj)
    r=V.cl(['/nologo','/c']+fl+V.row_defines(fl)+['/Fo'+obj,W+'/rebuild/src/compiled/'+kv['Source']],e); return r.returncode==0 and os.path.exists(obj),r.stdout+r.stderr
done={l.split('\t')[0] for l in open(av[2])} if os.path.exists(av[2]) else set(); rows=[a for i,a in enumerate(open(av[1]).read().split()) if i%n==k and a not in done]; t=time.time(); f=open(av[2],'a')
for a in rows:
    h,m=O+'/%s.head.obj'%a,O+'/%s.new.obj'%a; ok,msg=cc(a,m,NEW)
    if not ok: r=('NEWFAIL',' | '.join(re.findall(r'(?:error|TIMEOUT)[^\n]*',msg))[:300])
    else:
        ok,msg=cc(a,h,'')
        if not ok: r=('OLDFAIL',' | '.join(re.findall(r'(?:error|TIMEOUT)[^\n]*',msg))[:300])
        else:
            q=subprocess.run(['python3','-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/objeq_rename.py',h,m],capture_output=True,text=True); r=('EQUAL','') if q.returncode==0 else ('DIFFERS',' | '.join(q.stdout.splitlines()[:4])[:500])
    f.write('%s\t%s\t%s\n'%((a,)+r)); f.flush()
    if r[0]=='EQUAL':
        for x in (h,m): os.path.exists(x) and os.remove(x)
print(len(rows),'rows',round(time.time()-t),'s')
