# edhits.py ROWSFILE [TREE]: rows of a kit on the lists of A's editors ED1..ED4: claim lines that name an editor, C's last claim line, and WIP files that name the row
import sys,subprocess,re,collections
T=sys.argv[2] if len(sys.argv)>2 else 'origin/FullDecomp-C'; W='rebuild/candidates/manual/naming/link_first/agents/A/WIP'
rows=[l[:8].lower() for l in open(sys.argv[1]) if re.match('[0-9a-f]{8}',l)]
g=lambda *a:subprocess.run(['git',*a],capture_output=True).stdout.decode('latin1')
cl=collections.defaultdict(list)
for l in g('show',T+':rebuild/candidates/manual/COORDINATION_CLAIMS.tsv').split('\n'):
    p=l.split('\t')
    if len(p)<5: continue
    for a in p[2].replace(' ','').lower().split(','):
        if a in rows: cl[a].append((p[0],p[1],p[4],p[5] if len(p)>5 else ''))
wip=collections.defaultdict(set)
for l in g('grep','-iE','|'.join(rows),T,'--',*[W+'/ED%d'%i for i in range(1,5)]).split('\n'):
    m=re.match(r'[^:]+:'+re.escape(W)+r'/([^:]+):(.*)',l)
    if m:
        for a in re.findall('[0-9a-f]{8}',(m[2]).lower()):
            if a in rows and m[1].endswith(('.tsv','.txt','.patch')): wip[a].add(m[1])
for f in g('ls-tree','-r','--name-only',T,W).split('\n'):
    for a in rows:
        if a in f and re.search('/ED[1-4]/',f): wip[a].add(f[len(W)+1:])
n=0
for a in rows:
    e=[c for c in cl[a] if re.search(r'\bED[1-4]\b',c[3]) and c[1]=='A']; last=cl[a][-1] if cl[a] else None
    if e or wip[a]:
        n+=1; c=[x for x in cl[a] if x[1]=='C']
        print(a,'| editor:',','.join(sorted({re.search(r'ED[1-4]',x[3])[0] for x in e})) or '-','| C:',(c[-1][2]+' '+c[-1][3][:90]) if c else 'none','| WIP:',' '.join(sorted(wip[a]))[:300] or '-')
print('rows',len(rows),'hits',n)
