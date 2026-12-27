import csv,os,re,glob,collections
S=os.environ['S'];K=os.environ['KEEP'];R=S+'/research/RS6/groups/'
mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED4.txt') if l.strip()}
done=set(open(os.environ['L']+'/tools/NEVER.txt').read().split())
for f in glob.glob(K+'/*/rows.txt')+glob.glob(K+'/SIG_*/group.txt'): done|=set(open(f).read().split())
c=collections.Counter()
for g in ('G008','G009','G010','G011','G012','G013','G014','G015','G016'):
    p=open(R+g+'/rows.patch',errors='replace').read(); parts={re.search(r'_([0-9a-f]{8})\.cpp',x)[1]:x for x in re.split(r'(?m)^(?=--- a/)',p) if re.search(r'_([0-9a-f]{8})\.cpp',x)}
    H=collections.defaultdict(list)
    for r in csv.DictReader(open(R+g+'/HAND.tsv'),delimiter='\t',quoting=3): H[r['owner']].append(r)
    for a in sorted(set(parts)|set(H)):
        if a not in mine or a in done: continue
        own=[h['new'] for h in H[a] if h['target']==a]; x=parts.get(a,''); shell='forceinline' in ''.join(l for l in x.split('\n') if l.startswith('+')).lower()
        c[g,bool(own),shell]+=1
        print(g,a,'OWN' if own else '-','SHELL' if shell else '','n%d'%len(H[a]),'+%d'%sum(l.startswith('+') for l in x.split('\n')),(own or [''])[0][:110])
for k in sorted(c): print('#',k,c[k])
