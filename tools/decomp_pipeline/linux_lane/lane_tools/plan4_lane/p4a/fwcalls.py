import struct,subprocess,sys,re
exe,start,stop=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16)
want={int(x,16) for x in sys.argv[4:]}
d=open(exe,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
ib=struct.unpack_from('<I',d,pe+24+28)[0]
secs=[(struct.unpack_from('<I',d,pe+24+so+i*40+12)[0],struct.unpack_from('<I',d,pe+24+so+i*40+8)[0],struct.unpack_from('<I',d,pe+24+so+i*40+20)[0]) for i in range(n)]
def rd(a,k):
    r=a-ib
    for va,vs,raw in secs:
        if va<=r<va+vs: return d[raw+r-va:raw+r-va+k]
def res(t):
    for _ in range(3):
        b=rd(t,5)
        if b and b[0]==0xe9: t=t+5+struct.unpack_from('<i',b,1)[0]
        else: break
    return t
a=start
code=rd(start,stop-start)
out=subprocess.run(['objdump','-d','-M','intel','--start-address=%#x'%start,'--stop-address=%#x'%stop,exe],capture_output=True,text=True).stdout
for l in out.splitlines():
    m=re.search(r'^\s*([0-9a-f]+):.*\scall\s+0x([0-9a-f]+)',l)
    if m:
        t=res(int(m.group(2),16))
        print(m.group(1),hex(t),'<==' if t in want else '')
