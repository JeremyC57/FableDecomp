import os,re,subprocess,sys,hashlib,collections,csv
S=os.environ['S']; T={}
for l in open('rebuild/candidates/manual/naming/link_first/agents/C/state/OPEN_TABLES_NO_DRAFT.tsv'):
    q=l.rstrip('\n').split('\t'); T.setdefault((q[0],q[1]),set()).update(re.findall(r'\b[0-9a-f]{8}\b',q[3]))
rows=collections.defaultdict(set)
for k,v in T.items():
    for a in v: rows[a].add(k)
head={}
for l in subprocess.run(['git','ls-tree','-r','HEAD','rebuild/src/compiled'],capture_output=True,text=True).stdout.splitlines():
    m=re.search(r'_([0-9a-f]{8})\.cpp$',l)
    if m and m[1] in rows: head[m[1]]=(l.split()[2],l.split('\t')[1])
D=collections.defaultdict(lambda: collections.defaultdict(list))
for lane in ('ED1','ED2','ED3','ED4','NE4','GEN6'):
    for d,ds,fs in os.walk(S+'/lanes/'+lane):
        for f in fs:
            m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
            if m and m[1] in rows and 'test' not in f:
                b=open(os.path.join(d,f),'rb').read()
                for x in (b,b.replace(b'\r\n',b'\n')): 
                    h=hashlib.sha1(b'blob %d\0'%len(x)+x).hexdigest(); D[m[1]][h].append(os.path.relpath(os.path.join(d,f),S+'/lanes'))
print('open tables',len(T),'rows',len(rows),'rows with a file in a lane',len(D))
allh=sorted({h for a in D for h in D[a]})
r=subprocess.run(['git','cat-file','--batch-check'],input='\n'.join(allh),capture_output=True,text=True).stdout.splitlines(); known={l.split()[0] for l in r if 'missing' not in l}
out=[(a,h,p) for a in D for h,p in D[a].items() if h not in known]
seen=set()
for a,h,p in sorted(out,key=lambda x:(x[2][0],x[0])):
    if (a,p[0]) in seen: continue
    seen.add((a,p[0])); print(a,p[0][:110],[k[1][:60] for k in rows[a]][:2])
