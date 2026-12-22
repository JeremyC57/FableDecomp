"""tobj_negtest.py KIT : negative tests of the $T pairing (NE_tobj in rb_ne2.py) on the kit's own object pairs. The untouched pair must pass; each damaged copy must fail:
 swap   every use of one $T table and of another exchanged consistently in the new object (function A unwinds through function B's table)
 one    a single relocation moved from one $T table to the other
 xbyte  one byte of an .xdata$x section changed          tbyte  one byte of a .text section changed
Last line: TOBJ_NEGTEST PASS / FAIL. The kit's objects are only read."""
import os,sys,struct,re,shutil
S=os.environ['S']; W=os.environ['W']; CO=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; src=open(S+'/ne/ne2/rb_ne2.py').read()
i=src.index('def NE_tobj'); ns={'os':os,'sys':sys}; exec(src[i:src.index('sys.argv[0]=RB;',i)],ns); F=ns['NE_tobj']
O=S+'/gen4/kitwork/%s/_work/obj/'%sys.argv[1]; T=S+'/ne/ne2/negtest/'; os.makedirs(T,exist_ok=True)
def secs(d):
    n,_,ps,ns_,opt=struct.unpack_from('<HIIIH',d,2); r=[]
    for k in range(n):
        o=20+opt+40*k; sz,ptr,rp,_,nr=struct.unpack_from('<IIIIH',d,o+16); r.append((d[o:o+8].rstrip(b'\0').decode(),sz,ptr,rp,nr))
    names={}; k=0
    while k<ns_:
        o=ps+18*k; b=d[o:o+8]
        if b[:4]!=b'\0\0\0\0': names[k]=b.rstrip(b'\0').decode('latin1')
        k+=1+d[o+17]
    return r,names
bad=0; n=0
def run(tag,a,data,want):
    global bad,n
    p=T+a+'.'+tag+'.obj'; open(p,'wb').write(data); m=T+a+'.'+tag+'.map'; shutil.copy(O+a+'.map',m); g=F(O+a+'.head.obj',p,m,CO); n+=1; ok=g==want; bad+=not ok
    print(a,tag,'compares equal' if g else 'refused','(expected)' if ok else '*** NOT EXPECTED ***')
for a in sys.argv[2:] or '012164e0 01216500 00c698d0 00c6a340'.split():
    d=open(O+a+'.new.obj','rb').read(); S_,N=secs(d); use=[(s[3]+10*j+4,struct.unpack_from('<I',d,s[3]+10*j+4)[0]) for s in S_ for j in range(s[4])]
    T_=[(o,k) for o,k in use if N.get(k,'')[:2]=='$T']; tab=sorted({k for _,k in T_}); run('same',a,d,True)
    text=[k for k in tab if any(s[3]<=o<s[3]+10*s[4] and s[0]=='.text$x' for s in S_ for o,q in T_ if q==k)]
    for grp,l in (('handler',text),('unwind',[k for k in tab if k not in text])):
        for x,y in zip(l,l[1:]):
            e=bytearray(d); f=bytearray(d); first=True
            for o,k in T_:
                if k in(x,y): struct.pack_into('<I',e,o,y if k==x else x)
                if k==x and first: struct.pack_into('<I',f,o,y); first=False
            run('swap_%s_%s_%s'%(grp,N[x][1:],N[y][1:]),a,bytes(e),False); run('one_%s_%s'%(grp,N[x][1:]),a,bytes(f),False)
    for tag,nm in (('xbyte','.xdata$x'),('tbyte','.text')):
        s=next(s for s in S_ if s[0]==nm and s[1]); e=bytearray(d); e[s[2]]^=1; run(tag,a,bytes(e),False)
print('TOBJ_NEGTEST','FAIL' if bad else 'PASS','%d cases, %d not as expected'%(n,bad))
