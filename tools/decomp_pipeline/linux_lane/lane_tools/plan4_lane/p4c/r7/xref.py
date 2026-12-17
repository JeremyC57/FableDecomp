import struct, sys, bisect, csv
def load(p):
    b=open(p,'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; opt=struct.unpack_from('<H',b,pe+20)[0]
    ib=struct.unpack_from('<I',b,pe+24+28)[0]; secs=[]
    for i in range(n):
        o=pe+24+opt+40*i; name=b[o:o+8].rstrip(b'\0').decode(); vs,va,rs,ro=struct.unpack_from('<IIII',b,o+8); secs.append((name,ib+va,vs,ro,rs))
    return b,ib,secs
exe=sys.argv[1]; b,ib,secs=load(exe)
for t in sys.argv[2:]:
    pat=struct.pack('<I',int(t,16)); hits=[]
    for name,va,vs,ro,rs in secs:
        if not name.startswith('.text'): continue
        i=b.find(pat,ro,ro+rs)
        while i>=0: hits.append(va+i-ro); i=b.find(pat,i+1,ro+rs)
    print(t, ' '.join('%08x'%h for h in hits))
