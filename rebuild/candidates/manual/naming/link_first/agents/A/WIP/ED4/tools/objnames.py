"""objnames.py OUT : object-level list of addresses with two or more names. Reads the census entry (address + sha1 of its source at HEAD) of every landed row:
one line per use: target, name, using row, own (y when the name is the row's own). Rows without an entry are listed in OUT.missing"""
import os,sys,subprocess,re,collections
W=os.environ['W']; C=os.environ['L']+'/censusroot/census/cache/'; C2=os.environ.get('CENSUS_CACHE','')+'/'
import hashlib
def blobs(ids):
    P=subprocess.Popen(['git','cat-file','--batch'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,cwd=W)
    import threading; threading.Thread(target=lambda:(P.stdin.write(('\n'.join(ids)+'\n').encode()),P.stdin.close())).start()
    for i in ids:
        h=P.stdout.readline().split(); d=P.stdout.read(int(h[2])); P.stdout.read(1); yield i,hashlib.sha1(d).hexdigest()
T=subprocess.run(['git','ls-tree','-r','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout
M=[m for m in (re.match(r'\S+ blob (\w+)\t.*_([0-9a-f]{8})\.cpp$',l) for l in T.split('\n')) if m]; H=dict(blobs([m[1] for m in M]))
N=collections.defaultdict(lambda:collections.defaultdict(list)); miss=[]; n=0
for m in M:
    p=None
    for c in (C,C2):
        q=c+m[2]+'.'+H[m[1]]+'.tsv'
        if os.path.exists(q): p=q; break
    if not p: miss.append(m[2]); continue
    n+=1; L=open(p,errors='replace').read().split('\n'); h=L[0].split('\t')
    if len(h)>4 and h[4]: N[m[2]][h[4]].append(m[2]+':own')
    for x in L[1:]:
        x=x.split('\t')
        if len(x)>1 and re.match(r'^[0-9a-f]{8}$',x[1]): N[x[1]][x[0]].append(m[2])
o=open(sys.argv[1],'w'); k=0
for t in sorted(N):
    D={s:u for s,u in N[t].items() if not s.startswith(('??_C@','$L','__real@'))}
    if len(D)<2: continue
    k+=1
    for s,u in sorted(D.items(),key=lambda z:(not any(':own' in v for v in z[1]),-len(z[1]))): o.write('\t'.join((t,s,str(len(u)),'own' if any(':own' in v for v in u) else '',' '.join(v[:8] for v in u)))+'\n')
open(sys.argv[1]+'.missing','w').write('\n'.join(miss)+'\n'); print('rows read',n,'without entry',len(miss),'addresses with two or more names',k)
