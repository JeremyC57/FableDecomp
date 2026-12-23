"""overlap.py : name edits of C6 against the EDITS.tsv of C2..C5, C7 (same row + retail address, or same row + old name). -> tmp/overlap.tsv ; prints counts"""
import sys,os,re,collections,glob
S=os.environ['S'];ME=S+'/research/C6'
ad=lambda s:(re.search(r'(00[0-9a-fA-F]{6})',s) or [0,''])[1].lower()
O=collections.defaultdict(list);R=collections.defaultdict(set)
for d in('C2','C3','C4','C5','C7'):
    f=S+'/research/%s/EDITS.tsv'%d
    if not os.path.exists(f): continue
    for l in open(f).read().splitlines()[1:]:
        q=l.split('\t')
        if len(q)<6: continue
        row=re.findall(r'(00[0-9a-fA-F]{6})',q[2]); row=row[-1].lower() if row else q[2]
        R[row].add(d); O[(row,q[5].lower().replace('0x','').zfill(8))].append((d,q[0],q[3],q[4])); O[(row,q[3])].append((d,q[0],q[3],q[4]))
g=open(ME+'/tmp/overlap.tsv','w');C=collections.Counter();rows=collections.Counter()
for l in open(ME+'/EDITS.tsv').read().splitlines()[1:]:
    q=l.split('\t'); row=re.findall(r'(00[0-9a-fA-F]{6})',q[2])[-1]
    if q[0].startswith('N:'):
        h=O.get((row,q[5][2:].lower()),[])+O.get((row,q[3]),[])
        k='none' if not h else 'same new name' if any(x[3]==q[4] for x in h) else 'different new name'
        C[k]+=1
        if h: g.write('\t'.join([row,q[5],q[3],q[4],k,h[0][0],h[0][1],h[0][3]])+'\n')
    elif row in R: rows[(q[1],' '.join(sorted(R[row])))]+=1
print(C,rows)
