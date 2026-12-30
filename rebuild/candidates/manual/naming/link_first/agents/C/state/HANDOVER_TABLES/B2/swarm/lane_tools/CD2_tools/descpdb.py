"""descpdb.py KIT..: descriptive lines (add, replace) whose very name stands in the bytes of Ego_r.pdb, FableWin.pdb or Ego_d.pdb: expected 0. Also the names of the class records, for members"""
import sys,os,mmap
S='SCRATCH/'; L=S+'lanes/CD2/'; D=S+'pdb/debug tlc/'
F={p:open(D+p+'.pdb','rb') for p in('Ego_r','FableWin','Ego_d')}; P={p:mmap.mmap(F[p].fileno(),0,access=mmap.ACCESS_READ) for p in F}
f=lambda n:[p for p in P if P[p].find(b'\0'.join([b'',n.encode(),b''])[1:])>=0 or P[p].find(n.encode()+b'\0')>=0]
print('control: ??0CAnimFromFileInfo@@QAE@XZ in',f('??0CAnimFromFileInfo@@QAE@XZ'),'| ??0NoSuchClass@@QAE@XZ in',f('??0NoSuchClass@@QAE@XZ'))
n=bad=0
for k in sys.argv[1:]:
    for l in open(L+f'in/{k}/DESCRIPTIVE.tsv'):
        q=l.rstrip('\n').split('\t')
        if q[0] not in('add','replace'): continue
        n+=1; h=f(q[2])
        if h: bad+=1; print(k,q[1],q[2],h,'|',q[3])
print('DESCPDB lines',n,'to correct',bad)
