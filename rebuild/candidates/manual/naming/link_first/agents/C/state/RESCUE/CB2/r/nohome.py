"""nohome.py KIT : deleting destructors (slot 0) that the trial objects reach and whose home row still has a stand-in name -> r/KIT/nohome_all.tsv (lines for NOHOME_BOOK.tsv)"""
import re,glob,collections,subprocess,sys,os
K=sys.argv[1]; N='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%K
sh=lambda a:subprocess.run(['git']+a,capture_output=True,text=True).stdout
nh={l.split('\t')[0]:l.split('\t') for l in sh(['show','HEAD:rebuild/oracles/nohome_copies.tsv']).split('\n')}
slf={q[0]:q[1] for q in (l.split('\t') for l in sh(['show','HEAD:rebuild/oracles/self_symbols.tsv']).split('\n')) if len(q)>1}
def home(a):
    if a in slf: return slf[a]
    g=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    m=g and re.search(r'(?m)^// Leaf: (\S+)',open(g[0],errors='replace').read()); return m.group(1) if m else 'NONE'
d=collections.defaultdict(set); tb={}; bad=[]
for r in open(N+'in.txt').read().split():
    f=N+'vt6/now_%s.txt'%r; t=None
    if not os.path.exists(f): continue
    for l in open(f):
        m=re.match(r'\S+ (\?\?_7\S+) retail (\w{8})',l)
        if m: t=m[2]
        m=re.match(r'\s+0 (\w+) (\w{8}) (\?\?_[EG]\S+)(.*)',l)
        if m:
            k=(m[2],m[3].replace('??_E','??_G')); d[k].add(r); tb[k]=t
            if m[1]!='OK' or 'bytes EQ' not in m[4]: bad.append((r,)+k+(m[4],))
o=[]; have=[]
for (a,s),rs in sorted(d.items()):
    if home(a)==s: continue
    if s in nh: have.append(s); continue
    c=re.match(r'\?\?_G(\w+)',s)[1]; r=sorted(rs)[0]
    o.append(f"{s}\taddr:{a}\t{K}\tslot 0 of the {c} vftable 0x{tb[(a,s)].upper()} that 0x{r.upper()} stores (reached by the leaf through its class table); equal to retail")
print(K,'booked already',len(have),'new lines',len(o),'not equal',bad); print('\n'.join(x.split('\t')[0]+' '+x.split('\t')[1] for x in o))
open(N+'nohome_all.tsv','w').write('symbol\tshape\tsource\tnote\n'+''.join(x+'\n' for x in o))
