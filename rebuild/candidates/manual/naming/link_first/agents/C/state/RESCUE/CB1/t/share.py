"""share.py KIT[:FOLDER]...: what every pair of kits shares: rows (own + unwind), staged/patched files, headers, names defined (new own names) by one and called by the other, own names twice. Reads k/KIT.patch, k/KIT/HAND.tsv, k/KIT/model.tsv"""
import os,re,sys,itertools
L=os.environ['L']; I={}
for K in sys.argv[1:]:
    p=open(L+'/k/%s.patch'%K,errors='replace').read(); fs=set(re.findall(r'^\+\+\+ b?/?(\S+)',p,re.M))|set(re.findall(r'^--- a?/?(\S+)',p,re.M)); fs={re.sub(r'^.*?(rebuild/)',r'\1',f) for f in fs if 'rebuild/' in f}
    rows={m[1] for f in fs if (m:=re.search(r'_([0-9a-f]{8})\.cpp$',f)) and '/src/' in f}; m=L+'/k/%s/model.tsv'%K
    if os.path.exists(m): rows|={l.split('\t')[0] for l in open(m) if l[:2]=='01'}
    old={};new={}
    for l in open(L+'/k/%s/HAND.tsv'%K):
        q=l.rstrip('\n').split('\t')
        if len(q)<4 or not re.match(r'[0-9a-f]{8}$',q[3]): continue
        if q[1]!=q[2]: old.setdefault(q[3],set()).add(q[1]); 
        new.setdefault(q[3],set()).add(q[2])
    I[K]=(rows,{f for f in fs if '/include/' in f},fs,old,new)
for a,b in itertools.combinations(I,2):
    A,B=I[a],I[b]; bad=[]
    for x in sorted(set(A[4])&set(B[4])):
        if A[4][x]!=B[4][x]: bad.append((x,sorted(A[4][x]),sorted(B[4][x])))
    def ren(P,Q): return sorted(x for x in P[3] if x in P[0] and x in Q[4])   # homes that P renames and Q calls
    print('%s | %s: rows %s; headers %s; files %d; homes renamed by the first and named by the second %s; the other way %s; names that differ %s'%(a,b,sorted(A[0]&B[0]) or 0,sorted(x[16:] for x in A[1]&B[1]) or 0,len(A[2]&B[2]),ren(A,B) or 0,ren(B,A) or 0,[x[0] for x in bad] or 0))
