"""sel.py: COMDAT selection of each row's own function, HEAD's object and the new one; and which names stand in a PDB name set"""
import struct
B='$S/lanes/CD2/s3/'; T=B+'../s1/tab/'; NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); S={}
for l in open(T+'self_symbols.tsv',encoding='latin1'): q=l.split('\t'); S[q[0]]=q[1]
P={'E':set(),'F':set(),'D':set()}
for k,f in(('E','egor_pdb_names.tsv'),('F','fablewin_pdb_names.tsv')):
    for l in open(T+f,encoding='latin1'): P[k].add(l.rstrip('\n').split('\t')[-1])
for l in open(T+'egod_carved_names.tsv',encoding='latin1'): P['D'].add(l.split('\t')[0])
def sel(p,sym):
    b=open(p,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; X={}; sec=None
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if c==3 and a and v==0 and s>0 and s not in X: X[s]=b[sp+18*(i+1)+14]
        if nm==sym and s>0: sec=s
        i+=1+a
    if sec is None: return '-'
    fl=struct.unpack_from('<I',b,20+oh+40*(sec-1)+36)[0]; return {1:'strong',2:'any'}.get(X.get(sec),'?') if fl&0x1000 else 'plain'
import re
for r,n in NM.items():
    h=open(B+f'head/{r}.cpp').read(); m=re.search(r'^// Leaf: *(\S+)',h,re.M); o=S.get(r) or (m.group(1) if m else ''); a=sel(B+f'obj/h/{r}.obj',o)
    if a=='-':
        import undef; 
    print(r,a,'->',sel(B+f'obj/n/{r}.obj',n),''.join(k for k in 'EFD' if n in P[k]) or 'none',n[:90],'' if a!='-' else '| was '+o[:60])
