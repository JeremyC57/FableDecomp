import sys,struct
for p in sys.argv[1:]:
    d=open(p,'rb').read(); m,n,ts,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*ns; i=0; print(p.split('/')[-1])
    while i<ns:
        b,v,sc,ty,cl,na=struct.unpack_from('<8sIhHBB',d,ps+18*i); nm=b.rstrip(b'\0').decode() if b[:4]!=b'\0'*4 else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0')[0].decode('latin1')
        if sc>0 and cl==2 and ty==0x20:
            s=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(sc-1)); print('  ',nm[:90],'size',s[3],'align',1<<(((s[9]>>20)&15)-1))
        i+=1+na
