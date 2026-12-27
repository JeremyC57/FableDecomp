import sys,struct
"""ctorsel.py REGEX OBJ...: COMDAT selection and size of the named functions in objects."""
import re
for p in sys.argv[2:]:
    d=open(p,'rb').read(); n,ts,st,ns,oh=struct.unpack_from('<HIIIH',d,2); i=0; sel={}; ln={}
    nm=lambda b: b.rstrip(b'\0').decode() if b[:4]!=b'\0\0\0\0' else d[st+18*ns+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1')
    while i<ns:
        b,v,sc,ty,cl,na=struct.unpack_from('<8sIhHBB',d,st+18*i)
        if sc>0 and cl==3 and na and v==0: ln[sc]=struct.unpack_from('<I',d,st+18*(i+1))[0]; sel[sc]=d[st+18*(i+1)+14]
        if sc>0 and cl==2 and ty==0x20 and re.search(sys.argv[1],nm(b)): print(p.split('/')[-1],nm(b),'selection',sel.get(sc),'bytes',ln.get(sc))
        i+=1+na
