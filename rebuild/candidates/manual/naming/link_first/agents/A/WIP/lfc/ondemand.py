# ondemand.py LIST.tsv (kit, home, name, table, owner): table store of the home, callers and words of the home, order of the homes inside the owner against their addresses
import struct,os,sys,capstone,collections
S=os.environ['S'];d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+rs: return ro+va-0x400000-rv
def va(i):
    for nm,vs,rv,rs,ro in sec:
        if ro<=i<ro+rs: return 0x400000+rv+i-ro
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def body(a,cap=0x1800):
    out=[];far=a
    for x in md.disasm(d[off(a):off(a)+cap],a):
        out.append(x)
        if x.mnemonic[0]=='j' and x.op_str.startswith('0x'):
            t=int(x.op_str,16)
            if a<t<a+cap: far=max(far,t)
        if x.address>=far and (x.mnemonic=='ret' or x.mnemonic=='jmp'): break
    return out
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
H={int(l[1],16):l for l in L if len(l[1])==8 and l[1][0]=='0'}
t0=off(0x401000); tx=[s for s in sec if s[0].startswith(b'.text')][0]; T0=tx[4];T1=T0+tx[3]
refs=collections.defaultdict(list)
i=T0
while i<T1-5:
    if d[i] in(0xe8,0xe9):
        t=va(i)+5+struct.unpack_from('<i',d,i+1)[0]
        if t in H: refs[t].append(('call' if d[i]==0xe8 else 'jmp',va(i)))
    i+=1
for a in H:
    b=struct.pack('<I',a);i=-1
    while 1:
        i=d.find(b,i+1)
        if i<0: break
        refs[a].append(('word',va(i)))
bad=0; own=collections.defaultdict(list)
for a,l in sorted(H.items()):
    tab=int(l[3],16); st=[x.address for x in body(a) if x.mnemonic=='mov' and x.op_str.endswith(', '+hex(tab))]
    if not st: bad+=1; print('NO TABLE STORE',l)
    own[(l[4],l[2][:3])].append(a)
    l.append(refs[a])
O=sorted({l[4] for l in L if l[4]!='NONE'})
extra={}
for ow in O:
    w=int(ow,16); B=body(w); seq=[]
    for x in B:
        for a,l in H.items():
            if x.mnemonic=='mov' and x.op_str.endswith(', '+hex(int(l[3],16))): seq.append((x.address,'store',l[3]))
            if x.mnemonic=='call' and x.op_str==hex(a): seq.append((x.address,'call',l[3],a))
    seq=sorted(set(seq)); 
    kind='??0' if any(l[2][:3]=='??0' and l[4]==ow for l in L) else '??1'
    tb=[]; 
    for s in seq:
        if s[2] not in tb: tb.append(s[2])
    order=[next((a for a,l in H.items() if l[3]==t and l[2][:3]==kind),None) for t in tb]
    miss=[l[1] for l in L if l[4]==ow and int(l[1],16) not in order]
    print('owner',ow,kind,'uses in order',[('%x'%a if a else '?')+('c' if any(s[1]=='call' and s[2]==t for s in seq) else 'i') for a,t in zip(order,tb)],'rising' if order==sorted(x for x in order if x) else 'NOT rising','missing',miss,'len %x'%(B[-1].address-w))
for a,l in sorted(H.items()): print(l[1],l[2][:40],l[4],' '.join('%s@%x'%r for r in l[5]) or 'no reference')
print('homes',len(H),'without table store',bad)
