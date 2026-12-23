"""homes.py : COMDAT selection of every row's leaf, old and new object"""
import os,sys,struct
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
F=os.environ['L']+'/bc/'; K=os.environ['KEEP']+'/BANK_CLASS_1/'
def sel(p,leaf):
    D=open(p,'rb').read(); n=struct.unpack_from('<H',D,2)[0]; so,ns=struct.unpack_from('<II',D,8); st=so+18*ns; i=0; r={}; secs={}
    while i<ns:
        q=so+18*i; nm=D[q:q+8]; nm=(D[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0] if nm[:4]==b'\0'*4 else nm.rstrip(b'\0')).decode('latin1') if True else 0
        v,sc,ty,cl,ax=struct.unpack_from('<IhHBB',D,q+8)
        if cl==3 and ax and sc>0 and nm.startswith('.') : secs.setdefault(sc,D[q+18+14])
        if nm==leaf and sc>0: r=sc
        i+=1+ax
    fl=struct.unpack_from('<I',D,20+40*(r-1)+36)[0] if r else 0
    return (secs.get(r) if fl&0x1000 else 'strong') if r else None
# changed.tsv: address, old self, new self
for l in open(K+'changed.tsv'):
    a,x,y=l.rstrip('\n').split('\t')[:3]
    if not os.path.exists(F+a+'.o.obj') or not os.path.exists(F+a+'.n.obj'): print(a,'no object'); continue
    p,q=sel(F+a+'.o.obj',x),sel(F+a+'.n.obj',y)
    if p!=q: print(a,p,'->',q,y)
