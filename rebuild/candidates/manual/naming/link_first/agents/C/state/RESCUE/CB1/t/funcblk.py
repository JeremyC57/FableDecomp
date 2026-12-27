"""funcblk.py OBJ ADDR SYMBOL: the row's unwind block (.text$x) and the named parent function v Fable.exe, relocation fields masked"""
import os,struct,sys
def rd(p):
    d=open(p,'rb').read(); m,n,ts,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*ns; S=[]; Y={}; i=0
    for k in range(n):
        h=d[20+oh+40*k:20+oh+40*k+40]; sz,ro,rr=struct.unpack_from('<III',h,16); nr=struct.unpack_from('<H',h,32)[0]; S.append((h[:8].rstrip(b'\0').decode(),d[ro:ro+sz],[struct.unpack_from('<IIH',d,rr+10*j) for j in range(nr)],))
    while i<ns:
        b,v,sc,ty,cl,na=struct.unpack_from('<8sIhHBB',d,ps+18*i); s=b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1'); Y[i]=(s,v,sc); i+=1+na
    return S,Y
def exe(va,n):
    d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    for k in range(ns):
        vs,v,rs,r=struct.unpack_from('<IIII',d,o+40*k+8)
        if v<=va-0x400000<v+max(vs,rs): q=va-0x400000-v+r; return d[q:q+n]
S,Y=rd(sys.argv[1]); va=int(sys.argv[2],16); sym=sys.argv[3]
for i,(n,by,rel) in enumerate(S):
    if n=='.text$x':
        e=bytearray(exe(va,len(by))); b=bytearray(by)
        for a,s,t in rel: b[a:a+4]=e[a:a+4]=bytes(4)
        print('.text$x',len(by),'EQUAL' if b==e else 'DIFFER',[(a,hex(t),Y[s][0]) for a,s,t in rel])
for s,v,sc in Y.values():
    if s==sym and sc>0: print('function',sym,len(S[sc-1][1]),'bytes')
