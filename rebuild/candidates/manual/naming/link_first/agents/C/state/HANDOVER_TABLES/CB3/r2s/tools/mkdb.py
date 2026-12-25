"""mkdb.py TABLES.tsv (address name slots rows): compiles the rows as they stand with the lane's cl, reads their class tables, writes db.pkl, real.pkl, rtti.pkl, truth.pkl and sites.pkl (empty)"""
import os,sys,re,pickle,collections,subprocess
S=os.environ['S']; R=S+'/research/RS2/work/'; LT=os.environ['LT']; O=S+'/lanes/LK2/lp4/obj/'
sys.path[:0]=[os.environ['REALS']+'/lanes/CB4/r',LT+'/link_first/gen']
import vt, lkcommon as L, rtti
ROW={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/lanes/LK2/lp4/rows.tsv')}
TT=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]; rows=sorted({r for t in TT for r in t[3].split(',')})
BA=open(S+'/wt_gen/BASE').read()                          # objects of an older head are not used
if not os.path.exists(O+'BASE') or open(O+'BASE').read()!=BA:
    for f in os.listdir(O): os.remove(O+f)
    open(O+'BASE','w').write(BA)
for r in rows:
    o=O+r+'.obj'
    if os.path.exists(o): continue
    e=subprocess.run(['nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py',S+'/wt_gen/rebuild/src/compiled/'+ROW[r][1],o]+ROW[r][3].split(),capture_output=True,text=True)
    if not os.path.exists(o): print(r,'does not compile',(e.stdout+e.stderr)[-200:])
slf={}; addr=collections.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/self.tsv'):
    a,s=l.rstrip('\n').split('\t'); slf[a]=s; addr[s].add(a)
for l in open(S+'/wt_gen/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    if len(c)>1 and re.fullmatch('0[01][0-9a-f]{6}',c[1]): addr[c[0]].add(c[1])
E=lambda n:n and n.replace('??_E','??_G')
pe=L.PE(os.environ['FABLE_EXE']); nm,_=rtti.tables(pe); byname=collections.defaultdict(set)
for n,a in nm.items(): byname[n].add(a)
for l in open(os.environ['REALS']+'/research/sweep/GROUPS2.tsv'):
    f=l.split('\t')
    if len(f)>9 and f[5][0]=='0': byname[f[6]].add(int(f[5],16))
FW=pickle.load(open(R+'pdbvt.pkl','rb'))[0]['FableWin']; KS={}
for l in open(os.environ['REALS']+'/research/sweep/GROUPS2.tsv'):
    f=l.split('\t')
    if len(f)>9 and f[7].isdigit(): KS[f[5]]=int(f[7])
FS={l.split('\t')[0].lower() for l in open(S+'/wt_gen/rebuild/manifest/functions.tsv',errors='replace')}|set(ROW)|{'00bfea08'}   # function starts: the last word of a table counts only if it is one
T={}
for r in rows:
    if not os.path.exists(O+r+'.obj'): continue
    for name,sl in vt.read(O+r+'.obj'):
        x=T.setdefault(name,{'addr':sorted('%08x'%a for a in (byname.get(name) or vt.bind.get(name) or ())),'emit':{},'verdict':{}}); x['emit'][r]=[None if s=='?' else s for s in sl]
for t,x in T.items():
    x['len']=vt.size(int(x['addr'][0],16)) if len(x['addr'])==1 else 0
    while x['len']>1 and '%08x'%vt.rd(int(x['addr'][0],16)+4*(x['len']-1)) not in FS: x['len']-=1          # no function starts there: a word of the next data
    x['retail']=['%08x'%vt.rd(int(x['addr'][0],16)+4*k) for k in range(x['len'])] if len(x['addr'])==1 else None
    for o,sl in x['emit'].items():
        w=x['retail']; ok=w and len(w)==len(sl) and all((s=='__purecall' and a=='00bfea08') or a in addr.get(E(s),()) or a in addr.get(s,()) for s,a in zip(sl,w) if s)
        x['verdict'][o]=('right' if ok else 'wrong length' if w and len(w)!=len(sl) else 'wrong' if w else 'right','')
pickle.dump({'tables':T,'self':slf,'addr':dict(addr)},open(R+'db.pkl','wb'))
fw=pickle.load(open(R+'pdbvt.pkl','rb'))[0]['FableWin']; short=collections.defaultdict(list)
sh=lambda t:re.sub(r'\?A0x[0-9a-f]{8}@','',t).split('@')[0]+'|'+(t.split('@6B')+[''])[1].split('@')[0]
for k in fw: short[sh(k)].append(k)
real={}
for t in T: c=[t] if t in fw else short.get(sh(t),[]); real[t]=(c[0] if len(c)==1 else None,None,len(c)==1)
pickle.dump(real,open(R+'real.pkl','wb')); pickle.dump({'%08x'%a:n for n,a in nm.items()},open(R+'rtti.pkl','wb')); pickle.dump({},open(R+'sites.pkl','wb'))
c=collections.Counter(v[0] for x in T.values() for v in x['verdict'].values()); print(len(rows),'rows',len(T),'tables',c,'without a table of FableWin:',[t for t in T if not real[t][0]][:12])
