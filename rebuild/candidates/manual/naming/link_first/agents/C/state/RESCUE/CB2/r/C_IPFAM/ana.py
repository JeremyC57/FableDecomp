import os,re,struct,collections,subprocess
P='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPFAM/'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def off(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs: return rp+v-va-0x400000
rd=lambda v: struct.unpack_from('<I',d,off(v))[0]
def ty(t):
    col=rd(t-4); td=rd(col+12); q=off(td+8); return d[q:d.index(b'\0',q)].decode()
ln={}
for l in open(P+'are.tsv'):
    q=l.split('\t')
    try: ln[int(q[0],16)]=int(q[2])
    except: pass
ls={}
for l in open(P+'ls.txt'):
    m=re.search(r'_(\w{8})\.cpp$',l.strip())
    if m: ls[m[1]]=l.strip()
T={}; rows=collections.defaultdict(list)
for l in open(P+'shared.tsv'):
    q=l.rstrip('\n').split('\t')
    if 'Pointer' in q[0]:
        for t in q[1].split(','): T[int(t,16)]=ty(int(t,16))
        for r in q[2].split(','): rows[r].append(q[0][4:-6])
for t in sorted(T): print('%08x'%t,T[t])
out=open(P+'rows.tsv','w')
for r in sorted(rows):
    a=int(r,16); b=d[off(a):off(a)+ln.get(a,0)]; u=collections.Counter()
    for i in range(len(b)-3):
        v=struct.unpack_from('<I',b,i)[0]
        if v in T or 0x122d000<=v<0x1320000 and v%4==0:
            try:
                x=ty(v)
                if 'CIntelligentPointer' in x: u[x[4:]]+=1
            except Exception: pass
    s=subprocess.check_output(['git','show','origin/FullDecomp-C:'+ls[r]]).decode('utf-8','replace') if r in ls else ''
    open(P+'head/'+r+'.cpp','w').write(s)
    dec=[x.strip()[:90] for x in s.split('\n') if re.search(r'(class|struct)\s+(CIntelligentPointer\w*|CCreaturePointer)\b',x)]
    out.write('\t'.join([r,','.join(rows[r]),str(ln.get(a)),'|'.join('%s x%d'%z for z in u.items()),'|'.join(dec),str('engine/CIntelligentPointer.h' in s),str(len(s.split('\n')))])+'\n')
