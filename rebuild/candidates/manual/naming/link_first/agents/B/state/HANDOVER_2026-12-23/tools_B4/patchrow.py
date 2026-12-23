"""patchrow.py KDIR ADDR SRC [OBJ] : put a changed text (and object) of one built kit row into KDIR/out, n/, k10/src and edits.patch (needs KDIR/BASE)"""
import hashlib,shutil,re,subprocess,os,sys
B='LANEROOT/p9_b4/'; K,a,src=sys.argv[1:4]; ob=sys.argv[4] if len(sys.argv)>4 else None; K=B+K+'/'; R=K+'out/'
t=open(src,'rb').read(); open(B+'k10/src/%s.cpp'%a,'wb').write(t)
F=open(R+'FILES.tsv').read().split('\n'); n=0
for i,l in enumerate(F):
    q=l.split('\t')
    if re.search('_%s\\.cpp$'%a,q[0]): open(R+q[3],'wb').write(t); q[1]=hashlib.sha1(t).hexdigest(); q[2]=str(t.count(b'\n')); F[i]='\t'.join(q); n+=1; rel=q[0]
assert n==1; open(R+'FILES.tsv','w').write('\n'.join(F))
if ob: shutil.copy(ob,R+'_work/obj/%s.new.obj'%a); shutil.copy(ob,K+'n/%s.obj'%a)
base=open(K+'BASE').read().strip(); X='SCRATCH/hx/'
for p,d in ((X+'a/'+rel,subprocess.run(['git','-C',B+'w2','show',base+':'+rel],capture_output=True).stdout),(X+'b/'+rel,t)): os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(d)
d=subprocess.run(['git','diff','--no-index','--no-color','--no-prefix','a/'+rel,'b/'+rel],capture_output=True,text=True,cwd=X,errors='surrogateescape').stdout
p=K+'edits.patch'; P=re.split(r'(?m)^(?=diff --git )',open(p,errors='surrogateescape').read()); n=0
for i,x in enumerate(P):
    if x.startswith('diff --git a/%s '%rel): P[i]=d; n+=1
print(a,'patch blocks replaced',n,'diff lines',d.count('\n')); assert n==1; open(p,'w',errors='surrogateescape').write(''.join(P))
