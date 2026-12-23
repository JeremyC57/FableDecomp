"""homenames.py OBJDIR ROW... : every name the own function of a row refers to whose retail address has another landed name (self_symbols / Leaf line): row, address, name used, landed name"""
import sys,os
A=sys.argv; sys.argv=[A[0]]
sys.path[:0]=[os.environ['KEEP']]
import samebytes as B, struct, re, glob
S_={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and len(q[0])==8: S_[q[0]]=q[1]
IAT=0
for a in A[2:]:
    p='%s/%s.obj'%(A[1],a); o=B.HC.Obj(p); s0=S_.get(a) or B.leaf(int(a,16)); h=int(a,16)
    e=[(v,sc) for nm,v,sc,ty,cl in o.sym.values() if nm==s0 and sc>0]
    if len(e)!=1: print(a,'no definition',s0); continue
    v,sc=e[0]; s=o.sec[sc-1]; c=o.d[s[4]:s[4]+s[3]]; seen=set()
    for k in range(s[7]):
        x,si,t=struct.unpack_from('<IIH',o.d,s[5]+10*k); nm=o.sym[si][0]; ss=o.sym[si][2]
        r=struct.unpack_from('<I',B.im,h-0x400000+x-v)[0]; ad=struct.unpack_from('<i',c,x)[0]; to=((r+h+x-v+4) if t==20 else r)-ad&0xffffffff
        if (nm,to) in seen: continue
        seen.add((nm,to)); w=S_.get('%08x'%to) or B.leaf(to)
        if w and w!=nm: print(a,'%08x'%to,nm,'landed:',w,sep='\t')
        elif not w and t==20: print(a,'%08x'%to,nm,'no landed row',sep='\t')
