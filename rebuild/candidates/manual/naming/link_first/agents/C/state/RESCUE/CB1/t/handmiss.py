"""handmiss.py KIT FOLDER: undefined/defined names that differ between obj_old and obj of each edited row and have no HAND line of that row."""
import os,sys,struct
L=os.environ['L']; K,F=sys.argv[1:3]
def names(p):
    b=open(p,'rb').read(); n,=struct.unpack_from('<I',b,12); t,=struct.unpack_from('<I',b,8); st=t+18*n; r={}; i=0
    while i<n:
        q=b[t+18*i:t+18*i+18]; m=q[:8]
        if m[:4]==b'\0\0\0\0': o=struct.unpack('<I',m[4:])[0]; s=b[st+o:b.index(b'\0',st+o)].decode('latin-1')
        else: s=m.rstrip(b'\0').decode('latin-1')
        r[s]=struct.unpack_from('<h',q,12)[0]; i+=1+q[17]
    return {k:v for k,v in r.items() if k[:1] in '?_' and not k.startswith('__eh') and not k.startswith('__unwind') and not k.startswith('__real') and not k.startswith('__catch')}
H={}
for l in open(L+'/k/%s/HAND.tsv'%K):
    q=l.rstrip('\n').split('\t'); H.setdefault(q[0],set()).add(q[1])

import json,glob,re,collections
P=json.load(open(max(glob.glob(L+'/out/*/_work/head_pairs.json')+[L+'/pm/head_pairs.json'],key=os.path.getmtime)))['pairs']
kits=(open(L+'/k/%s/base.lst'%K).read().split() if os.path.exists(L+'/k/%s/base.lst'%K) else [])+[K]
AD=collections.defaultdict(set); base={}
for a,v in P.items():
    if a.endswith('#self'):
        if isinstance(v,str): AD[v].add(a[:-5])
    elif '#' not in a:
        for s,x in map(tuple,v): AD[s].add(x)
for k in kits:
    for l in open(L+'/k/%s/HAND.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[3]): AD[q[2]].add(q[3])
n=m=0; wr='write' in sys.argv; add=[]
for a in open(L+'/v12/%s/all.lst'%F).read().split():
    try: o,w=names(L+'/v12/%s/obj_old/%s.obj'%(F,a)),names(L+'/v12/%s/obj/%s.obj'%(F,a))
    except OSError as e: print('NOOBJ',a); continue
    b=dict((s,x) for s,x in map(tuple,P.get(a,[]))); 
    for k in kits[:-1]:
        for l in open(L+'/k/%s/HAND.tsv'%k):
            q=l.rstrip('\n').split('\t')
            if q[0]==a and q[1] in b: b[q[2]]=b.pop(q[1])
    for g in o:
        if g in w or g in H.get(a,()) or g not in b: continue
        z=[u for u in w if u not in o and b[g] in AD.get(u,())]
        n+=1; print('MISSING' if z else 'gone',a,g[:100],b[g],[x[:100] for x in z])
        if len(z)==1: m+=1; add.append('\t'.join((a,g,z[0],b[g])))
print(K,'gone bound names without a line',n,'with a new name at the same address',m)
if wr and add:
    p=L+'/k/%s/HAND.tsv'%K; t=open(p).read().rstrip('\n')+'\n'+'\n'.join(add)+'\n'; open(p,'w').write(t); print('written',len(add))
