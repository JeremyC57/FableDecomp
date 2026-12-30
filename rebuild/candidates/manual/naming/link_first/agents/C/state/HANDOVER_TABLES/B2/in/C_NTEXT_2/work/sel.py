"""sel.py: selection of every row's own function in the kit's and HEAD's object (HEAD's by its leaf or its old name in HAND.tsv)"""
import struct,re
H={l.split('\t')[0]:l.split('\t')[1] for l in open('../in/C_NTEXT_2/HAND.tsv') if l.split('\t')[0]==l.rstrip('\n').split('\t')[-1]}
def sel(o,nm):
    b=open(o,'rb').read(); _,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; S={}; D={}
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; k=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if c==3 and a and v==0 and s>0 and k.startswith('.'): D[s]=b[sp+18*i+18+14]
        elif s>0 and (k==nm or '?A0x' in nm and k.split('?A0x')[0]==nm.split('?A0x')[0]): S=(s,c)
        i+=1+a
    if not S: return None
    f=struct.unpack_from('<I',b,20+oh+40*(S[0]-1)+36)[0]; return {1:'strong',2:'any'}.get(D.get(S[0]),D.get(S[0])) if f&0x1000 else 'plain'
for l in open('names.tsv'):
    r,n=l.rstrip('\n').split('\t'); a=sel(f'obj/n/{r}.obj',n); h=sel(f'obj/h/{r}.obj',H.get(r,n))
    if a=='any' or a!=h: print(r,h,'->',a,'template' if '??$' in n or '@?$' in n else 'ORDINARY',n[:60])
