# und.py OBJ.. : undefined externals
import struct,sys
for o in sys.argv[1:]:
    b=open(o,'rb').read(); _,ns,_,ps,nsy,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nsy; i=0; u=[]; d=[]
    while i<nsy:
        n,v,sec,ty,cl,ax=struct.unpack_from('<8sIhHBB',b,ps+18*i); i+=1+ax
        nm=b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0')[0].decode() if n[:4]==b'\0'*4 else n.rstrip(b'\0').decode()
        if cl==2 and sec==0 and v==0: u.append(nm)
        if cl==2 and sec>0: d.append(nm)
    print('==',o.split('/')[-2],'undefined',len(u),'defined',len(d)); print('\n'.join(sorted(u)))
