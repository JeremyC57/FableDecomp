"""maydtor.py ADDR=Class ... : the checks of EXTRA_RULES 2026-12-19 on Fable.exe and both type dumps."""
import os,sys,struct,re,capstone
S=os.environ['S']; d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8)+(struct.unpack_from('<I',d,o+40*k+36)[0],) for k in range(n)]
def off(v):
    for vs,va,rs,rp,c in SEC:
        if va+0x400000<=v<va+0x400000+rs: return rp+v-va-0x400000
def rd(v): x=off(v); return struct.unpack_from('<I',d,x)[0] if x is not None else 0
def cls(t):
    c=rd(t-4)
    if off(c) is None: return None
    td=rd(c+12); x=off(td)
    if x is None or d[x+8:x+12] not in(b'.?AV',b'.?AU'): return None
    return d[x+8:d.index(b'\0',x+8)].decode()[4:-2],rd(c+4)
T={}
for vs,va,rs,rp,c in SEC:
    if c&0x20000000 or c&0x80000000: continue
    for i in range(4,rs-3,4):
        v=va+0x400000+i
        w=struct.unpack_from('<I',d,rp+i)[0]
        if 0x401000<=w<0x1230000:
            q=cls(v)
            if q: T.setdefault(q[0],[]).append((v,q[1]))
flags={}
for f in('tpi_r','tpi_f'):
    cur=None; F={}
    for l in open(S+'/%s.txt'%f,errors='replace'):
        if l.startswith('== '): cur=l.split(' size ')[0][3:].strip()
        else:
            m=re.match(r'\s+~(\S+) void',l)
            if m and cur: F.setdefault(cur,set()).add('COMPGEN' if 'COMPGEN' in l else 'user')
    flags[f]=F
calls={}
for vs,va,rs,rp,c in SEC:
    if c&0x20000000:
        b=d[rp:rp+rs]
        for m in re.finditer(rb'[\xe8\xe9]',b):
            i=m.start()
            if i+5<=len(b): calls.setdefault((va+0x400000+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff,[]).append(va+0x400000+i)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for x in sys.argv[1:]:
    a,c=x.split('='); a=int(a,16); mang='@'.join(reversed(c.split('::')))
    tabs=T.get(mang,[]); st=[]; size=0; far=a
    for i in md.disasm(d[off(a):off(a)+700],a):
        size=i.address+i.size-a
        m=re.search(r'\], (0x1[0-9a-f]{6})$',i.op_str)
        if i.mnemonic=='mov' and m and int(m[1],16)>=0x1220000: st.append(int(m[1],16))
        j=re.fullmatch('0x([0-9a-f]+)',i.op_str)
        if i.mnemonic[0]=='j' and j and a<int(j[1],16)<a+700: far=max(far,int(j[1],16))
        if (i.mnemonic=='ret' or i.mnemonic=='jmp') and i.address>=far: break
    s0=[hex(rd(t)) for t,_ in tabs]
    cl=[hex(q) for q in calls.get(a,[])]
    viaslot0=any(rd(t)<=q<rd(t)+120 for t,_ in tabs for q in calls.get(a,[]))
    print('%08x %-34s Ego_r %s FableWin %s | size %d own tables %s stores %s own? %s | slot0 %s called from slot0: %s (%d calls)'%(a,c,flags['tpi_r'].get(c),flags['tpi_f'].get(c),size,[hex(t)+'+%x'%q for t,q in tabs],[(hex(s),(cls(s) or ['?'])[0]) for s in st],any(s==t for s in st for t,_ in tabs),s0,viaslot0,len(cl)))
