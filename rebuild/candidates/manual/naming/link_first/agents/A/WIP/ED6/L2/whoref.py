"""whoref.py SYMBOL OBJ.. : every relocation that names SYMBOL: section, its flags, offset, the symbols the section defines"""
import struct,sys
W=sys.argv[1]
for p in sys.argv[2:]:
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; Y={};i=0; print('##',p)
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8); Y[i]=(n,s,c,v); i+=1+a
    print('   defined in section',[y[1] for y in Y.values() if y[0]==W])
    for k in range(ns):
        h=20+oh+40*k; nm=b[h:h+8].rstrip(b'\0').decode(); rp,lp,nr=struct.unpack_from('<IIH',b,h+24)
        for r in range(nr):
            va,si,ty=struct.unpack_from('<IIH',b,rp+10*r)
            if Y.get(si,('',))[0]==W: print('   section',k+1,nm,'offset',hex(va),'type',ty,'defines',[y[0][:100] for y in Y.values() if y[1]==k+1 and y[2] in(2,3) and y[0][0]!='.'])
