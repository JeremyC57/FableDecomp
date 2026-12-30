# homecmp.py KIT: outside copies of the kit's new names (nv/df/KIT.cb NEW lines, objects of copies_before) against the home's NEW object (nv/vtp/KIT/n): same instructions and same callee names? step 6b lists "DIFFERENT from the home" also for another spelling
import os,sys,re,subprocess,glob
L=os.environ['L']; K=sys.argv[1]
def dis(o,n):
    r=subprocess.run([sys.executable,L+'/tools/disobj.py',o,n],capture_output=True,text=True).stdout
    b=re.split(r'(?m)^(?=\S)',r); 
    for x in b:
        if x.startswith(n+' '): return re.sub(r'0x[0-9a-f]+ (?=[?_])','',x)
for l in open(f'{L}/nv/df/{K}.cb'):
    q=l.split()
    if q[0]!='NEW': continue
    a,row=q[1],q[3]; n=[x for x in q if x[0]=='?'][0]
    c=glob.glob(f'{L}/nv/df/{K}/obj/{row}*.obj') or glob.glob(f'{L}/nv/df/**/{row}.obj',recursive=True)
    h=f'{L}/nv/vtp/{K}/n/{a}.obj'
    if not c or not os.path.exists(h): print('NOOBJ',a,row,bool(c)); continue
    x,y=dis(h,n),dis(c[0],n)
    if x is None or y is None: print('NOFN',a,row,x is None,y is None,n[:60]); continue
    if x==y: print('SAME',a,row)
    else: print('OTHER',a,row,n[:60],[ (i.strip()[:150],j.strip()[:150]) for i,j in zip(x.splitlines(),y.splitlines()) if i!=j][:3])
