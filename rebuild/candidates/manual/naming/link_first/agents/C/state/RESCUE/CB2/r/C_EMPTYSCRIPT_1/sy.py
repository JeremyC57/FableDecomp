import re,struct,subprocess,sys
o,t=sys.argv[1:3]; b=open(o,'rb').read(); _,ns,_,ps,nsy,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nsy; i=0; u=set(); d=set(); w=set()
while i<nsy:
    n,v,sec,ty,cl,ax=struct.unpack_from('<8sIhHBB',b,ps+18*i); i+=1+ax
    nm=b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0')[0].decode() if n[:4]==b'\0'*4 else n.rstrip(b'\0').decode()
    if cl==2: (d if sec>0 or v else u).add(nm)
    if cl==105: w.add(nm)
x=open(t).read(); m=set(re.findall(r'alternatename:([^=]+)=',x))
print('mapped in the test but defined in the object:'); print('\n'.join(sorted(m&d))); print('undefined, not mapped:',len(u-m)); print('\n'.join(sorted(u-m)))
