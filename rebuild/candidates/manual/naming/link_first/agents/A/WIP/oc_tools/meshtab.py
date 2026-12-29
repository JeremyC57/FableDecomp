import struct,sys,re
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(va):
    r=va-0x400000
    for vs,ra,rs,rp in S:
        if ra<=r<ra+max(vs,rs): return r-ra+rp
def va(p):
    for vs,ra,rs,rp in S:
        if rp<=p<rp+rs: return p-rp+ra+0x400000
for m in re.finditer(rb'\.\?AV(C3DMeshFile\w*|CChunkedFile\w*)@@\0',d):
    td=va(m.start()-8); w=struct.pack('<I',td); p=d.find(w)
    while p>=0:
        c=p-12
        if d[c:c+4]==b'\0\0\0\0' and va(c):
            q=d.find(struct.pack('<I',va(c)))
            while q>=0:
                v=va(q+4); sl=struct.unpack_from('<4I',d,q+4)
                if v and 0x401000<=sl[0]<0x1220000:
                    a=sl[0]; b=d[off(a):off(a)+40]; t=None
                    for i in range(12):
                        if b[i]==0xe8: t=(a+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff; break
                    print('%-38s table %08x slot0 %08x -> %s'%(m.group(1).decode(),v,a,'%08x'%t if t else '?'))
                q=d.find(struct.pack('<I',va(c)),q+1)
        p=d.find(w,p+1)
