from diag import *
E=lambda n:n and n.replace('??_E','??_G')
def ncls(n):
    m=re.match(r'\?\?_[GE](.*?)@@U|\?\w+@(.*?)@@[A-Z]',n or '')
    if not m: return None
    z=(m.group(1) or m.group(2)); return z.split('@')[0]
c=collections.Counter(); ct_=collections.defaultdict(set); names=collections.defaultdict(collections.Counter); tot=0
for t,x in T.items():
    sl=tr[t]['slots']
    for o,em in x['emit'].items():
        if x['verdict'][o][0]=='right': continue
        D=st[o]
        for k,(a,l,p,s) in enumerate(sl):
            if k>=len(em): break
            if E(em[k])==E(p or l): continue
            tot+=1
            C=ncls(p or l); q=next((z for z in D if z.split('::')[-1]==C),None)
            site='class absent: '+str(C) if not q else 'row-local '+C if D[q]['file']=='<stdin>' else os.path.basename(D[q]['file'])+':'+str(D[q]['line'])+' '+C
            if E(em[k])==E(l): site='row name only (use = landed, PDB says other)'
            c[site]+=1; ct_[site].add(t); names[site][(em[k],p or l)]+=1
print(tot)
for k,v in c.most_common(70): print(v,len(ct_[k]),k, names[k].most_common(1))
