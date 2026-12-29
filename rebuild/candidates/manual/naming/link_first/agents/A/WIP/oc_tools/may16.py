import sys,struct,re,collections,subprocess
from capstone import *
exe,S=sys.argv[1:3]; d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(v):
    for vs,va,rs,rp in sec:
        if va<=v-0x400000<va+rs: return v-0x400000-va+rp
def w(v):
    q=off(v); return struct.unpack_from('<I',d,q)[0] if q is not None else 0
def rtti(t):
    try:
        td=w(w(t-4)+12); q=off(td+8); return d[q:q+70].split(b'\0')[0].decode() if q and d[q:q+4]==b'.?AV' else None
    except Exception: return None
md=Cs(CS_ARCH_X86,CS_MODE_32); F=collections.defaultdict(lambda:collections.defaultdict(set))
for k in 'rf':
    c=None
    for l in open(S+'/tpi_%s.txt'%k,errors='replace'):
        m=re.match(r'== (\S+)',l)
        if m: c=m[1]; continue
        m=re.match(r'\s+(~?\w+) void \(\) \[(\w+)\]',l)
        if m and c: F[c,m[1]][k].add(m[2])
L='''006B7380 D CEnvironment'''.split('\n')
vs,va,rs,rp=sec[0]; calls=collections.defaultdict(list); want={int(l.split()[0],16) for l in L}
for i in range(rs-5):
    if d[rp+i] in(0xe8,0xe9):
        t=(0x400000+va+i+5+struct.unpack_from('<i',d,rp+i+1)[0])&0xffffffff
        if t in want: calls[t].append(0x400000+va+i)
for l in L:
    a,kd,c=l.split(); a=int(a,16); f=F[c,('~' if kd=='D' else '')+c]
    tabs=[]
    for i in md.disasm(d[off(a):off(a)+0x300],a):
        m=re.match(r'dword ptr \[\w+\], (0x[0-9a-f]+)$',i.op_str)
        if i.mnemonic=='mov' and m and int(m[1],16)>0x1220000: tabs.append((m[1],rtti(int(m[1],16))))
        if i.mnemonic in('ret','int3') or (i.mnemonic=='jmp' and not a<=int(i.op_str,16)<a+0x300): break
    s0=[]
    if kd=='D':
        for x in calls[a]:
            for b in range(x-12,x+1):
                bs=struct.pack('<I',b)
                for vs2,va2,rs2,rp2 in sec[1:]:
                    q=d.find(bs,rp2,rp2+rs2)
                    if q>=0 and (q-rp2)%4==0: s0.append((hex(b),rtti(0x400000+va2+q-rp2)))
    print('%08x'%a,kd,c,{k:sorted(v) for k,v in f.items()},'callers',[hex(x) for x in calls[a]],tabs[-2:],s0)
