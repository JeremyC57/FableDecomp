import struct,sys
d=open(sys.argv[1],'rb').read(); n,=struct.unpack_from('<H',d,2); po,ns=struct.unpack_from('<2I',d,8); st=po+18*ns
sec={}; i=0
while i<ns:
    r=d[po+18*i:po+18*i+18]; v,s,ty,cl,ax=struct.unpack_from('<IhHBB',r,8)
    nm=r[:8].rstrip(b'\0').decode('latin1') if r[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0].decode('latin1')
    if s>0 and ty==0x20: sec.setdefault(s,[]).append(nm)
    i+=1+ax
for s in sorted(sec):
    h=d[20+40*(s-1):60+40*(s-1)]; z,=struct.unpack_from('<I',h,16)
    print(s,z,' '.join(x.replace('?$CPredicate_And@','&').replace('VCIsThingAlive@NScript@@','A') for x in sec[s])[:90])
