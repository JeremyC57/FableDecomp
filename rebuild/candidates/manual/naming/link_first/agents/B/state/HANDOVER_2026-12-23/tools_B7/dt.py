import struct,sys
d=open(sys.argv[1],'rb').read(); n=struct.unpack_from('<H',d,2)[0]; sp,ns=struct.unpack_from('<II',d,8); st=sp+18*ns
def nm(i):
    r=d[sp+18*i:sp+18*i+8]
    return (r.rstrip(b'\0') if r[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',r[4:])[0]:].split(b'\0')[0]).decode('latin1')
i=0
while i<ns:
    s=struct.unpack_from('<h',d,sp+18*i+12)[0]
    if sys.argv[2] in nm(i) and s>0 and nm(i)[0]=='?':
        o=20+40*(s-1); rp=struct.unpack_from('<I',d,o+24)[0]; nr=struct.unpack_from('<H',d,o+32)[0]; sz=struct.unpack_from('<I',d,o+16)[0]
        print(sz,[nm(struct.unpack_from('<I',d,rp+10*k+4)[0])[:26] for k in range(nr) if '??1' in nm(struct.unpack_from('<I',d,rp+10*k+4)[0])]); break
    i+=1+d[sp+18*i+17]
