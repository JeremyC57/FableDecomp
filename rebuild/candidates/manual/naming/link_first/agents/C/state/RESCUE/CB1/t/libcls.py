"""libcls.py LIB CLASS: which members of a COFF library define functions of CLASS, with selection; names and numbers only"""
import os,struct,sys
b=open(sys.argv[1],'rb').read(); c=sys.argv[2]; p=8; names=b''
while p+60<=len(b):
    h=b[p:p+60]; n=int(h[48:58]); d=b[p+60:p+60+n]; nm=h[:16].decode().strip(); p+=60+n+(n&1)
    if nm=='//': names=d; continue
    if nm=='/' or len(d)<20 or struct.unpack_from('<H',d,0)[0]!=0x14c: continue
    if nm[0]=='/' and nm[1:].isdigit(): nm=names[int(nm[1:]):].split(b'\0')[0].split(b'\n')[0].decode()
    m,ns,_,ps,cnt,oh,_=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*cnt; i=0; sel={}; Y=[]
    while i<cnt:
        e=d[ps+18*i:ps+18*i+18]; s=e[:8].rstrip(b'\0') if e[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0')[0]; v,sc,ty,cl,ax=struct.unpack('<IhHBB',e[8:])
        if cl==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=d[ps+18*(i+1)+14]
        Y.append((s.decode('latin-1'),sc,ty)); i+=1+ax
    o=[(s,sel.get(sc)) for s,sc,ty in Y if sc>0 and ty==0x20 and '@'+c+'@@' in '@'+s.replace('??0','@').replace('??1','@').replace('??_G','@').replace('??_E','@') and s.split('@@')[0].endswith(c)]
    if o: print(os.path.basename(nm.replace('\\','/')),' '.join('%s:%s'%(s.split('@@')[0][:40],x) for s,x in o))
