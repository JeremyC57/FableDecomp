"""renames.py KDIR [--write GROUP] : (env3) callee names that differ between the HEAD object (w2/headobj) and the trial object (w2/try) at the same leaf offset, with the census target; lists what KIT.tsv lacks,
and with --write appends those lines (family GROUP)"""
import sys,os,glob,subprocess,re
K=sys.argv[1]; W=os.environ['W']; B='/opt/fable_lane/p9_b6'; LTD=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0,LTD+'/coordinator'); sys.path.insert(0,LTD+'/naming_batch'); from objeq_rename import coff; import census_pairs as CP
os.chdir(W); A=[os.path.basename(f)[:-4] for f in sorted(glob.glob(B+'/'+K+'/src/*.cpp'))]
ent=CP.catalog('.'); P,m=CP.pairs('.',B+'/census/cache',ent=ent)
def leafrel(o,leaf):
    secs,syms=coff(o)
    for s in syms.values():
        if s['name']==leaf and s['sec']>0: return secs,syms,s
    return None
H=[l.split('\t') for l in open(B+'/'+K+'/KIT.tsv').read().splitlines()]; have={(q[0],a) for q in H[1:] for a in q[6].split(',')}; add={}
def dis(o,leaf):
    x=subprocess.run(['objdump','-d','-r','-M','intel',o],capture_output=True,text=True).stdout.split('\n'); on=0; r=[]; base=0
    for l in x:
        g=re.match(r'([0-9a-f]+) <(.*)>:',l)
        if g and not g.group(2).startswith('$'): on=(g.group(2)==leaf); base=int(g.group(1),16)
        g=re.match(r'\s+([0-9a-f]+): (\S+)\s+(\S+)',l)
        if on and g: r.append((int(g.group(1),16)-base,re.sub(r'[+-]0x[0-9a-f]+$','',g.group(3))))
    return r
for a in A:
    hs=P.get(a+'#self'); f=open(B+'/'+K+'/src/%s.cpp'%a).read(); ns=re.search(r'^// Leaf: (\S+)',f,re.M).group(1)
    if a in m: print(a,'NO CENSUS ENTRY'); continue
    sl=subprocess.run(['objdump','-t',B+'/w2/try/%s/%s.obj'%(a,a)],capture_output=True,text=True).stdout.splitlines(); sl=[l.split()[-1] for l in sl if re.search(r'\(ty\s+20\)',l) and not re.search(r'\(sec\s+0\)',l)]
    if ns not in sl:
        NH=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
        c=[x for x in sl if x.startswith(ns) or NH(x)==NH(ns)]; c=[hs] if hs in c else c
        if len(set(c))!=1: print(a,'LEAF?',ns[:80],len(set(c))); continue
        ns=c[0]
    hl=subprocess.run(['objdump','-t',B+'/w2/headobj/%s/%s.obj'%(a,a)],capture_output=True,text=True).stdout.split(); NH=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
    hs0=hs; hs=([x for x in hl if x==hs] or [x for x in hl if NH(x)==NH(hs)] or [hs])[0]
    h=dis(B+'/w2/headobj/%s/%s.obj'%(a,a),hs); n=dis(B+'/w2/try/%s/%s.obj'%(a,a),ns)
    if [x for x,_ in h]!=[x for x,_ in n]: print(a,'OFFSETS DIFFER',len(h),len(n),hs[:60],ns[:60]); continue
    t={NH(s_):t_ for s_,t_ in P.get(a,[])}
    if NH(hs)!=NH(ns) and (a,a) not in have: print('SELF',a,hs[:100],'->',ns[:160]); add.setdefault((a,ns,'self'),[]).append(a)
    for (_,x),(_,y) in sorted(set(zip(h,n))):
        if NH(x)!=NH(y) and not x.startswith(('$','.')) and NH(x) in t and (t[NH(x)],a) not in have: print('CALL',a,t[NH(x)],x[:90],'->',y[:140]); add.setdefault((t[NH(x)],y,'binder'),[]).append(a)
        elif NH(x)!=NH(y) and NH(x) not in t and not x.startswith(('$','.','??_C')): print('NO TARGET',a,x[:90],'->',y[:120])
if '--write' in sys.argv:
    L=['\t'.join(q) for q in H]
    for (t,n,k),o in sorted(add.items()): L.append('\t'.join([t,'B6',k,k,'hand_port',n,','.join(dict.fromkeys(o)),'']))
    open(B+'/'+K+'/KIT.tsv','w').write('\n'.join(L)+'\n'); print(len(L)-1,'lines')
