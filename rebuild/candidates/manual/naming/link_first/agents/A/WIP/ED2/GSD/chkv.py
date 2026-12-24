import os,sys,re,glob,subprocess
sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['L']+'/h5'); R=sys.argv[1:]; sys.argv[1:]=[]; import lostcopies as LC, curetable as C
D=os.environ['L']+'/gsd/'; os.makedirs(D+'h',exist_ok=True); os.makedirs(D+'n',exist_ok=True)
for a in R:
    kv=C.ent[a]; s=C.text(kv); x,y=D+'h/%s.obj'%a,D+'n/%s.obj'%a; n=open(os.environ['L']+'/'+os.environ.get('VIEW','view')+'/draft/%s.cpp'%a).read()
    if not os.path.exists(x): C.comptext(s,x,kv)
    r=C.comptext(n,y,kv)
    if r is not True: print(a,'FAIL',subprocess.run(['python3','-I',C.T.LT+'/c32x/fx/cc.py',os.environ['L']+'/'+os.environ.get('VIEW','view')+'/draft/%s.cpp'%a,y]+C.T.fl(kv),capture_output=True,text=True).stdout[-1500:]); continue
    f=C.own(a,s); F0,V0=C.read(x); F1,V1=C.read(y); p,q=F0.get(f),F1.get(f) or next(iter([v for k,v in F1.items() if v[2]==1 and k.split("@")[0]==f.split("@")[0]]),None)
    print(a,f[:60],'OWN','same' if p and q and p[:2]==q[:2] else 'bytes same, names: %s'%[(i[2][:60],j[2][:60]) for i,j in zip(p[1],q[1]) if i!=j][:4] if p and q and p[0]==q[0] else 'DIFF %s'%((p and len(p[0]),q and len(q[0])),), '| vt', sorted(V0)==sorted(V1) and 'same names' or (len(V0),len(V1)),'sel',p and p[2],q and q[2])
    A=LC.allc(y); print('   copies ok',sum(v[1]=='SAME' for v in A.values()),'wrong',[('%08x'%v[0],k[:60],v[1][:80]) for k,v in A.items() if v[1]!='SAME']); st=[k[:70] for k,v in F1.items() if v[2]==1 and k!=f]; print('   strong',st,'| no address:',[k[:60] for k,v in F1.items() if v[2]==2 and k not in C.AT and k not in F0])
