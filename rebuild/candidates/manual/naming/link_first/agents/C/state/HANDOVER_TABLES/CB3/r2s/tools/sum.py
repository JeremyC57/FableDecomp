import pickle,glob,os,collections,re,sys
R=os.environ['S']+'/research/RS2/work/'; w=collections.Counter(); ex=collections.defaultdict(list); h=collections.defaultdict(set)
for p in sorted(glob.glob(R+'fix2/*.pkl')):
    z=pickle.load(open(p,'rb')); k='OK' if z['ok'] else re.sub(r"_\w{8}@@|\?\?_7.*",'T',z['why'])[:120]; w[k]+=1; ex[k].append(os.path.basename(p)[:8])
    for a,b in (z.get('hadd') or {}).items(): h[a]|=b
print(sum(w.values())); [print(n,k,ex[k][:4]) for k,n in w.most_common(int(sys.argv[1]))]
print(len(h),{k:sorted(x[2] for x in v) for k,v in h.items()})
if len(sys.argv)>2: 
    o=pickle.load(open(R+'hadd.pkl','rb')) if os.path.exists(R+'hadd.pkl') else {}
    for k,v in h.items(): o[k]=set(o.get(k,()))|v
    pickle.dump(o,open(R+'hadd.pkl','wb'))
