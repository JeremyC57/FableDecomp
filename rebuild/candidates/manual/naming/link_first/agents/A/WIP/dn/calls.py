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
                else: k.append('M')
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

used={a:1 for a in starts}
vote=collections.defaultdict(collections.Counter); fn=collections.defaultdict(set); nf=0
cs=dict(code)
sh,ns=map(int,seg_.split('/'))
for k_,(a,vs) in enumerate(sorted(used.items())):
    if k_%ns!=sh: continue
    if cs[a] not in of: continue
    j=bisect.bisect_right(starts,a); end=starts[j] if j<len(starts) else a+0x400
    A=dis(F,a,min(end-a,20000)); oa,on=of[cs[a]]; B=dis(O,oa,min(on,30000)); nf+=1
    if len(A)<2 or len(B)<2: continue
    sm=difflib.SequenceMatcher(None,[x[0] for x in A],[x[0] for x in B],autojunk=False)
    for i1,i2,n in sm.get_matching_blocks():
        for q in range(n):
            x,y=A[i1+q][1],B[i2+q][1]
            if x in data and y:
                w=n; vote[x][y]+=min(n,20); fn[(x,y)].add(a)
def val(x,y):
    a=F.read(x,8); b=O.read(y,8)
    if len(a)<4 or len(b)<4: return 'bss' if len(a)<4 and len(b)<4 else 'bss/init'
    if a[:4]==b[:4]: return 'zero' if a[:4]==b'\0'*4 else 'same'
    p,q=struct.unpack('<I',a[:4])[0],struct.unpack('<I',b[:4])[0]
    if F.sec(p)>=0 and O.sec(q)>=0:
        u=F.read(p,24).split(b'\0')[0]; w=O.read(q,24).split(b'\0')[0]
        return 'text same' if u and u==w else 'pointer'
    return 'byte same' if a[:1]==b[:1] else 'OTHER'
ob={}
for k_,(q,_) in of.items(): ob.setdefault(q,set()).add(k_)
def nm(y): return sorted(ob.get(y,()))or sorted(sym.get(y,()))or sorted('local:'+z for z in loc.get(y,()))
ok=bad=0; badl=[]
with open(out,'w') as g:
    g.write('address\tours\tstatus\tkind\tpdb\tdebug_address\tweight\tsecond\tfunctions\tvalue\n')
    for x,c in sorted(vote.items()):
        (y,w),*r=c.most_common(2); n=nm(y); s,st=data[x]
        if not n: continue
        if st.startswith('agree_pdb'):
            if s in n or any(z.startswith('local:') and z[6:].split('::')[-1] in s for z in n): ok+=1
            else: bad+=1; badl.append((hex(x),s,n[0],w))
        kind='want' if x in want else st
        g.write('%08x\t%s\t%s\t%s\t%s\t%08x\t%d\t%d\t%s\t%s\n'%(x,s,st,kind,'|'.join(n)[:300],y,w,r[0][1] if r else 0,' '.join('%08x'%q for q in sorted(fn[(x,y)])[:6]),''))
print('functions compared',nf,'proven names: right',ok,'other',bad,'made-up names asked',len(want),'with votes',sum(1 for x in vote if x in want))
for z in badl[:25]: print(*z)
