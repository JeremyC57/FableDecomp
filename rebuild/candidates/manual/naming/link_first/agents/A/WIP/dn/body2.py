# reads variable names across: Fable.exe function <-> the same function (PDB name) of ego_r.exe / FableWin.exe
import sys,struct,re,bisect,difflib,collections,csv,capstone
exe,pdb,oexe,objs,names,desc,out,seg_=sys.argv[1:9]
csv.field_size_limit(1<<30)
class PE:
    def __init__(s,p):
        s.b=open(p,'rb').read(); b=s.b; pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]
        o=pe+24+struct.unpack_from('<H',b,pe+20)[0]; s.base=struct.unpack_from('<I',b,pe+52)[0]
        s.s=[(b[o+40*i:o+40*i+8].rstrip(b'\0').decode('latin1'),)+struct.unpack_from('<4I',b,o+40*i+8) for i in range(n)]
    def sec(s,va):
        r=va-s.base
        for i,(n,vs,v,rs,rp) in enumerate(s.s):
            if v<=r<v+max(vs,rs): return i
        return -1
    def read(s,va,n):
        i=s.sec(va); nm,vs,v,rs,rp=s.s[i]; r=va-s.base-v; return s.b[rp+r:rp+min(r+n,rs)]
F=PE(exe); O=PE(oexe)
# PDB publics and data symbols
pb=open(pdb,'rb').read(); sym={}
for m in re.finditer(rb'\x0e\x11....(....)(..)([?_@][\x21-\x7e]{1,400})\0',pb,re.S):
    off=struct.unpack('<I',m.group(1))[0]; sg=struct.unpack('<H',m.group(2))[0]
    if 0<sg<=len(O.s) and off<max(O.s[sg-1][1],O.s[sg-1][3]): sym.setdefault(O.base+O.s[sg-1][2]+off,set()).add(m.group(3).decode())
loc={}
for m in re.finditer(rb'[\x0c\x0d]\x11....(....)(..)([\x21-\x7e]{1,300})\0',pb,re.S):   # S_LDATA32 / S_GDATA32
    off=struct.unpack('<I',m.group(1))[0]; sg=struct.unpack('<H',m.group(2))[0]
    if 0<sg<=len(O.s) and off<max(O.s[sg-1][1],O.s[sg-1][3]): loc.setdefault(O.base+O.s[sg-1][2]+off,set()).add(m.group(3).decode('latin1'))
print('publics',len(sym),'data records',len(loc))
of={}
for l in open(objs,encoding='latin1'):
    c=l.rstrip('\n').split('\t')
    if len(c)>6:
        try: of.setdefault(c[6],(int(c[2],16),int(c[3])))
        except ValueError: pass
rows=[r for r in csv.DictReader(open(names,encoding='utf8'),delimiter='\t')]
code=sorted((int(r['address'],16),r['symbol']) for r in rows if '00401000'<=r['address']<'01220000')
starts=[a for a,_ in code]
data={int(r['address'],16):(r['symbol'],r['status']) for r in rows if '00401000'<=r['address']<'01220000'}
desc_dir='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/oc/dn'
want=set(int(l.split('\t')[0],16) for l in open(desc,encoding='utf8') if re.match(r'01[2-4]',l) and not re.search(r'\t(\?\?_|\?\$S)',l))
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def dis(P,va,n):
    r=[]
    for i in md.disasm(P.read(va,n),va):
        if i.mnemonic=='int3': break
        d=0; k=[]
        for op in i.operands:
            if op.type==2:
                v=op.imm&0xffffffff
                if i.group(1) or i.group(2) or i.group(7):
                    k.append('T')
                    if i.mnemonic=='call' or (i.mnemonic=='jmp' and not(va<=v<va+n)): d=v
                elif P.sec(v)>0: k.append('D')
                else: k.append(hex(v) if v<0x10000 else 'I')
            elif op.type==3:
                v=op.mem.disp&0xffffffff
                if P.sec(v)>0: k.append('MD')
                else: k.append('M%x'%v)
            else: k.append('R')
        r.append((i.mnemonic+' '+','.join(k),d))
        if len(r)>4000: break
    return r
t=F.s[0]; tx=F.b[t[4]:t[4]+t[3]]
used=collections.defaultdict(set)
for m in ():
    v=struct.unpack('<I',m.group(1))[0]
    if v in data:
        va=F.base+t[2]+m.start(); j=bisect.bisect_right(starts,va)-1
        if j>=0: pass


cs=dict(code); byname={}
def size(a):
    j=bisect.bisect_right(starts,a); e=starts[j] if j<len(starts) else a+0x400
    return min(e-a,8000)
def trim(L):
    # end at the last ret/jmp before padding
    n=len(L)
    while n and L[n-1][0].split()[0] in('nop','int3','lea','mov') : n-=1
    return [x[0] for x in L[:n]]
def fun(P,a,n): return trim(dis(P,a,n))
osz={q:n for q,n in of.values()}
def ratio(A,B):
    if not A or not B: return 0
    return difflib.SequenceMatcher(None,A,B,autojunk=False).ratio()
csv.field_size_limit(1<<30)

import os
bn=collections.defaultdict(list)
for k_ in of:
    m=re.match(r'\?(\w+)@((?:\w+@)+)@',k_)
    if m: bn['::'.join(reversed(m.group(2).strip('@').split('@'))),m.group(1)].append(k_)
g=open(out,'w')
for l in open(desc_dir+'/rec.txt'):
    m=re.match(r'([0-9a-f]{8}) (\S+) \| free: \d+ (.*)',l)
    if not m: continue
    a=int(m.group(1),16); A=fun(F,a,size(a)); q=re.match(r'\?(\w+)@((?:\w+@)+)@',m.group(2)); c='::'.join(reversed(q.group(2).strip('@').split('@')))
    res=[]
    for f in m.group(3).split():
        for k_ in bn.get((c,f),()):
            B=fun(O,of[k_][0],min(of[k_][1],8000)); res.append((ratio(A,B),len(B),k_))
    res.sort(reverse=True)
    g.write('%s %s n%d'%(m.group(1),m.group(2)[:70],len(A))+' => '+' ; '.join('%.2f/%d %s'%(x,n,k_[:90]) for x,n,k_ in res[:2])+'\n')
