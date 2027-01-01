"""pdblines7.py PDB OBJ OUT.tsv : first and last line record and the source file of every function of one object (FableWin.pdb, C13 lines). Reads only; the output stays in the lane."""
import sys,struct,os; sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb'); import msf
pdb,sub,o=sys.argv[1:4]; ns,_,read=msf.streams(pdb); dbi=read(3); sz=struct.unpack_from('<I',dbi,24)[0]; p=64; R=[]
pi=read(1); n=struct.unpack_from('<I',pi,28)[0]; st=pi[32:32+n]; q=32+n; cnt,cap,w=struct.unpack_from('<III',pi,q); pr=struct.unpack_from('<%dI'%w,pi,q+12); q+=12+4*w; w=struct.unpack_from('<I',pi,q)[0]; q+=4+4*w; NM={}
for i in range(cnt): k,v=struct.unpack_from('<II',pi,q+8*i); NM[st[k:st.index(b'\0',k)].decode()]=v
z=read(NM['/names']); zl=struct.unpack_from('<I',z,8)[0]; Z=z[12:12+zl]
while p<64+sz:
    fl,ms,sy,c11,c13=struct.unpack_from('<HHIII',dbi,p+32); q=p+64; n1=dbi.index(b'\0',q); nm=dbi[q:n1].decode('latin1'); n2=dbi.index(b'\0',n1+1); p=(n2+4)&~3
    if not nm.lower().endswith('\\'+sub) or ms==0xffff: continue
    m=read(ms); L=m[sy+c11:sy+c11+c13]; i=0; S=[]
    while i+8<=len(L): t,c=struct.unpack_from('<II',L,i); S.append((t,L[i+8:i+8+c])); i+=8+((c+3)&~3)
    fc=[b for t,b in S if t==0xF4][0]
    for t,b in S:
        if t!=0xF2: continue
        of,seg,fg,cb=struct.unpack_from('<IHHI',b,0); i=12
        while i<len(b):
            f,c,bl=struct.unpack_from('<III',b,i); s=struct.unpack_from('<I',fc,f)[0]; fn=Z[s:Z.index(b'\0',s)].decode('latin1')
            for k in range(c): a,l=struct.unpack_from('<II',b,i+12+8*k); R.append((seg,of+a,l&0xffffff,fn))
            i+=bl
F=[]
for l in open(os.environ['W']+'/ghidra_out/fablewin_obj_functions.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if q[0].endswith('\\'+sub): F.append((int(q[2],16),int(q[3]),q[-2],q[-1]))
va0={v for v,_,_,_ in F}; import collections; h=sorted(va0); d=collections.Counter(v-r for r in sorted({x[1] for x in R})[:60] for v in h if (v-r)%0x1000==0); B=max(d,key=lambda b:sum(r[1]+b in va0 for r in R))
T=sorted((v+B,l,f) for s,v,l,f in R); w=open(o,'w'); w.write('fablewin\tsize\tfirst\tlast\tfile\tname\tsymbol\n'); k=0
for v,z_,n,s in sorted(F):
    x=[(l,f) for a,l,f in T if v<=a<v+z_]
    if x: k+=1; w.write('%08x\t%d\t%d\t%d\t%s\t%s\t%s\n'%(v,z_,min(q[0] for q in x),max(q[0] for q in x if q[0]<0xf00000),x[0][1].split('\\')[-1],n,s))
print(len(T),'line records, base %x,'%B,k,'of',len(F),'functions with lines')
