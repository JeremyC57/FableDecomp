# gialive.py OBJDIR WHICH ROWFILE: the copy of ??_GCIsThingAlive in each row's object, grouped by its text (bytes and called names)
import os,sys,collections; L=os.environ['L']; sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC
F=sys.argv[4] if len(sys.argv)>4 else '??_GCIsThingAlive@NScript@@UAEPAXI@Z'
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),tuple((o,y[j]['name']) for o,j,t in s[i]['rel'])) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
G=collections.defaultdict(list)
for a in open(sys.argv[3]).read().split():
    p=f'{sys.argv[1]}/{a}.{sys.argv[2]}.obj'
    if not os.path.exists(p): print(a,'no object'); continue
    x=g(p); G[x.get(F)].append(a)
import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for c,v in sorted(G.items(),key=lambda z:-len(z[1])):
    print('==',len(v),'rows',' '.join(v)[:300])
    if c is None: print('  no copy'); continue
    r=dict(c[1]); print('  bytes',len(c[0]))
    for i in md.disasm(c[0],0): 
        n=[r[o] for o in range(i.address,i.address+i.size) if o in r]; print('   ',hex(i.address),i.mnemonic,i.op_str,*n)
