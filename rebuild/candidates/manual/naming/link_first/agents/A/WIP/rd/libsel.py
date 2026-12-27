import sys,struct
d=open(sys.argv[1],'rb').read(); pat=[x.encode() for x in sys.argv[2:]]; p=8; ln=b''
while p<len(d):
    h=d[p:p+60]; n=h[:16].rstrip(); sz=int(h[48:58]); b=d[p+60:p+60+sz]; p+=60+sz+(sz&1)
    if n==b'//': ln=b; continue
    if n==b'/' : continue
    if n[:1]==b'/': o=int(n[1:]); n=ln[o:ln.index(b'\0',o)] if b'\0' in ln[o:] else n
    if struct.unpack_from('<H',b,0)[0]!=0x14c: continue
    _,ns,ts,sp,nsy,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*nsy; sel={}; S=[]; i=0
    while i<nsy:
        nm,val,sec,ty,cl,na=struct.unpack_from('<8sIhHBB',b,sp+18*i)
        if nm[:4]==b'\0\0\0\0': q=st+struct.unpack('<I',nm[4:])[0]; nm=b[q:b.index(b'\0',q)]
        nm=nm.rstrip(b'\0')
        if cl==3 and na and val==0 and sec>0 and sec not in sel: sel[sec]=(b[sp+18*(i+1)+14],struct.unpack_from('<I',b,sp+18*(i+1))[0])
        if any(x in nm for x in pat): S.append((sec,val,nm,cl))
        i+=1+na
    for sec,val,nm,cl in S:
        if sec>0:
            r=20+oh+40*(sec-1); fl=struct.unpack_from('<I',b,r+36)[0]; rp=struct.unpack_from('<I',b,r+20)[0]; ln2=struct.unpack_from('<I',b,r+16)[0]
            print(n.decode().split('\\')[-1],nm.decode()[:90],'sec',sec,'len',ln2,'COMDAT' if fl&0x1000 else 'plain','sel',sel.get(sec),b[rp+val:rp+val+min(ln2,20)].hex() if fl&0x20 else '')
