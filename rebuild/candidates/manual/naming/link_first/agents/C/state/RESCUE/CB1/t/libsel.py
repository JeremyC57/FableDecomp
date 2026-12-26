"""libsel.py LIB 'SYMBOL': every member of a COFF library that defines or refers to SYMBOL: section size, COMDAT selection (1 strong, 2 pick-any), number of relocations. Prints no bytes."""
import os,struct,sys
b=open(sys.argv[1],'rb').read(); want=sys.argv[2]; p=8; names=b''; print(os.path.basename(sys.argv[1]))
while p+60<=len(b):
    h=b[p:p+60]; n=int(h[48:58]); d=b[p+60:p+60+n]; nm=h[:16].decode().strip(); p+=60+n+(n&1)
    if nm=='//': names=d; continue
    if nm=='/' or len(d)<20 or d[:4]==b'\0\0\xff\xff': continue
    if nm[0]=='/' and nm[1:].isdigit(): q=int(nm[1:]); nm=names[q:].split(b'\0')[0].split(b'\n')[0].decode()
    m,ns,_,ps,cnt,oh,_=struct.unpack_from('<HHIIIHH',d,0)
    if m!=0x14c or not ps: continue
    st=ps+18*cnt; Y=[]; i=0; sel={}
    while i<cnt:
        e=d[ps+18*i:ps+18*i+18]; s=e[:8].rstrip(b'\0') if e[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0')[0]
        v,sc,ty,cl,ax=struct.unpack('<IhHBB',e[8:]); s=s.decode('latin-1')
        if cl==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=d[ps+18*(i+1)+14]
        Y.append((s,v,sc,cl)); i+=1+ax
    for s,v,sc,cl in Y:
        if s==want:
            if sc>0: sh=struct.unpack_from('<8sIIIIIIHHI',d,20+oh+40*(sc-1)); print(' ',os.path.basename(nm.replace('\\','/')),'defines, size',sh[3],'selection',sel.get(sc),'relocs',sh[7],'comdat',bool(sh[9]&0x1000))
            else: print(' ',os.path.basename(nm.replace('\\','/')),'refers')
