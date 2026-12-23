"""seldiff.py KEEPFOLDER OLDFMT NEWFMT : COMDAT selection of every row's own function, old object against new ({a} = address); lists every change and says whether HOME_CHANGE.tsv states it"""
import sys,os,struct
K=os.environ['KEEP']+'/'+sys.argv[1]+'/'
def sel(p,leaf):
    D=open(p,'rb').read(); so,ns=struct.unpack_from('<II',D,8); st=so+18*ns; i=0; sec=0; aux={}
    while i<ns:
        q=so+18*i; nm=D[q:q+8]; nm=(D[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0] if nm[:4]==b'\0'*4 else nm.rstrip(b'\0')).decode('latin1')
        v,sc,ty,cl,ax=struct.unpack_from('<IhHBB',D,q+8)
        if cl==3 and ax and sc>0 and nm.startswith('.'): aux.setdefault(sc,D[q+18+14])
        if nm==leaf and sc>0: sec=sc
        i+=1+ax
    if not sec: return None
    return aux.get(sec) if struct.unpack_from('<I',D,20+40*(sec-1)+36)[0]&0x1000 else 0
r=lambda n:dict(l.rstrip('\n').split('\t')[:2] for l in open(K+n) if l.count('\t'))
new=r('leaf.tsv') if os.path.exists(K+'leaf.tsv') else {}; old=r('oldself.tsv')
if os.path.exists(K+'changed.tsv'): 
    for l in open(K+'changed.tsv'): a,x,y=l.rstrip('\n').split('\t')[:3]; old[a]=x; new[a]=y
hc={l[:8] for l in open(K+'HOME_CHANGE.tsv')} if os.path.exists(K+'HOME_CHANGE.tsv') else set(); ch=[]; miss=[]
for a in sorted(new):
    p,q=sys.argv[2].format(a=a),sys.argv[3].format(a=a)
    if a not in old or not(os.path.exists(p) and os.path.exists(q)): miss.append(a); continue
    x,y=sel(p,old[a]),sel(q,new[a])
    if None in(x,y): miss.append(a+'?'); continue
    if x!=y: ch.append(a); print(a,x,'->',y,'stated' if a in hc else 'NOT STATED',new[a])
print(sys.argv[1],len(new),'rows',len(ch),'change;',sum(a in hc for a in ch),'stated; not measured:',' '.join(miss) or '-')
