import sys,collections; sys.path.insert(0,sys.argv[1]); import size_stretch as Z
sys.path.insert(0,sys.argv[6]); import align_where as W
X,F,SS=sys.argv[2:5]; st=Z.Stretch(X,Z.starts(F)); nm={}
for l in open(SS,errors='replace'):
    q=l.split('\t')
    if len(q)>1 and q[0]!='address': nm[int(q[0],16)]=q[1]
P=sys.argv[5]; f,e=Z.pdb_align(P+'/FableWin.pdb',None),Z.pdb_align(P+'/Ego_r.pdb',None)
c=collections.Counter(); w=W.Where(X,Z.starts(F)); diff=0; wrong=[]
for a in st.f:
    b=[st.side(a,-1),st.side(a,1)]
    if b!=[w.side(a,-1),w.side(a,1)]: diff+=1
    B=min(b[0][0],b[1][0])>=Z.NEED; n=nm.get(a); C=Z.pdb_ok(f.get(n,'-'),e.get(n,'-')); s='filler' if st.byte(a-1) in Z.FILL and a%16==0 else 'not16' if a%16 else 'open'
    c[s,'B' if B else '-','C' if C else '-']+=1
    if s=='filler' and B and C: wrong.append(hex(a))
print(len(st.f),'starts; walker differs from account C\'s at',diff); [print(k,v) for k,v in sorted(c.items())]; print('wrong',wrong)
