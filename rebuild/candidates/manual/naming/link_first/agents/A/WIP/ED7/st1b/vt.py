"""vt.py OBJ.. : each class table of a trial object against Fable.exe, slot by slot (table address = where the ctor stores it)"""
import sys,os,struct; AR=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path[:0]=[os.environ['KEEP']+'/used',os.environ['L']+'/kit_C_STRONG_1/tool/sd']; from scan import *
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,0x3c)[0]; ns,oh=struct.unpack_from('<H',X,pe+6)[0],struct.unpack_from('<H',X,pe+20)[0]
SE=[struct.unpack_from('<IIII',X,pe+24+oh+40*q+8) for q in range(ns)]
def rd(va,n):
    r=va-0x400000
    for vs,rv,rs,ro in SE:
        if rv<=r<rv+max(vs,rs): return X[ro+r-rv:ro+r-rv+n]
for p in AR:
    d=open(p,'rb').read(); so,nsym=struct.unpack_from('<II',d,8); st=so+18*nsym
    def sy(i):
        b=d[so+18*i:so+18*i+8]; v,sec,ty,cl,na=struct.unpack_from('<IhHBB',d,so+18*i+8)
        return (d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0].decode() if b[:4]==b'\0'*4 else b.rstrip(b'\0').decode()),v,sec,na
    i=0; tabs=[]; ctor=None
    while i<nsym:
        n,v,sec,na=sy(i)
        if sec>0 and n.startswith('??_7'): tabs.append((n,v,sec))
        if sec>0 and n.startswith('??0C') and 'NScript@@QAE@PAVCScriptDataBase' in n and '$' not in n: ctor=(n,v,sec)
        i+=1+na
    def rel(sec):
        h=20+40*(sec-1); sz,ptr,rp=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32); return sz,{a:sy(s)[0] for a,s,t in (struct.unpack_from('<IIH',d,rp+10*k) for k in range(nr))}
    home=int(sorted(T[ctor[0]])[0],16); sz,R=rel(ctor[2]); print('##',os.path.basename(p),ctor[0][:60],'%08x'%home)
    for a,n in sorted(R.items()):
        if n.startswith('??_7'):
            va=struct.unpack('<I',rd(home+a-ctor[1],4))[0]; t=[x for x in tabs if x[0]==n]
            if not t: print('  ',n[:60],'%08x'%va,'not defined here'); continue
            s2,R2=rel(t[0][2]); bad=0; sl=(s2-t[0][1])//4
            for k in range(sl):
                w=struct.unpack('<I',rd(va+4*k,4))[0]; m=R2.get(t[0][1]+4*k); H=T.get(m,())
                if '%08x'%w not in H: bad+=1; print('   slot',k,'%08x'%w,m,sorted(H)[:2])
            nx=struct.unpack('<I',rd(va+4*sl,4))[0]; print('  ',n[:70],'%08x'%va,'slots',sl,'bad',bad,'next word %08x'%nx)
