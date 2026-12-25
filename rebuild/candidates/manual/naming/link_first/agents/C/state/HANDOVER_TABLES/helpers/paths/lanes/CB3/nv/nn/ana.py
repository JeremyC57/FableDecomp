# ana.py NONAME.txt OUT.tsv: NONAME lines with the cure (a bodyless ~X(); in the row, or in a header it includes) and the holder of the row
import os,re,sys,glob,collections,functools
L=os.environ['L'];S=os.environ['S'];os.chdir(os.environ['W']); idx={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
nc=lambda t:re.sub(r'/\*.*?\*/','',re.sub(r'//[^\n]*','',t),flags=re.S)
@functools.lru_cache(None)
def rd(p): return nc(open(p,errors='replace').read())
@functools.lru_cache(None)
def incs(p):
    o=[]
    for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"',rd(p),re.M):
        q=os.path.normpath('rebuild/src/'+m[1][7:]) if m[1].startswith('../src/') else 'rebuild/include/'+m[1]
        if os.path.exists(q): o.append(q)
    return o
def closure(p):
    seen=[];st=[p]
    while st:
        x=st.pop()
        if x in seen: continue
        seen.append(x); st+=incs(x)
    return seen
open_=collections.defaultdict(set)
for f in glob.glob(S+'/codex_review/kits/*/rows.txt')+glob.glob(S+'/lanes/CB*/in/*/rows.txt'):
    k=f.split('/')[-2]
    if os.path.exists(f'rebuild/candidates/manual/naming/link_first/agents/C/kits/{k}/LANDED'): continue
    for r in open(f).read().split(): open_[r].add(k)
import subprocess
rows=sorted({l.split('\t')[0] for l in open(sys.argv[1]) if '\tNONAME\t' in l}); H={}
for q in range(0,len(rows),12):
    t=L+'/nv/nn/_r.txt'; open(t,'w').write('\n'.join(rows[q:q+12])+'\n')
    for l in subprocess.run(['python3',L+'/tools/claimed.py',t],capture_output=True,text=True).stdout.splitlines():
        m=re.match(r'\s+(.*?) (\d+) (.*)$',l)
        if m:
            for r in re.findall(r'\b0[0-9a-f]{7}\b',m[3]): H[r]=m[1]
O=['row\tcalls\tname in the copy\tdefined in the object\tcopy\tcure\tplace\tholder\topen kit']; n=collections.Counter(); K=collections.defaultdict(set)
for l in open(sys.argv[1]):
    c=l.rstrip('\n').split('\t')
    if len(c)<7 or c[1]!='NONAME': continue
    r=c[0]; nm=c[3][5:]; call=c[4][16:]; m=re.match(r'\?\?1(?:\?\$)?(\w+)@',nm); cure='other';pl=''
    if m:
        cure='no bodyless ~%s(); found'%m[1]
        for p in closure(idx[r]):
            if re.search(r'~\s*'+m[1]+r'\s*\(\s*(void)?\s*\)\s*;',rd(p)): cure='drop ~%s();'%m[1]; pl='row' if p==idx[r] else p.replace('rebuild/',''); break
    O.append('\t'.join((r,call,nm,c[5],c[6],cure,pl,H.get(r,'?'),' '.join(sorted(open_.get(r,()))))))
    g=(call[:60],('drop, in the row' if pl=='row' else 'drop, in a header' if pl else 'not the plain cure')); n[g]+=1; K[g].add(r)
open(sys.argv[2],'w').write('\n'.join(O)+'\n')
for g,v in n.most_common(): print(v,len(K[g]),*g,sep='\t')
print('lines',sum(n.values()),'rows',len(rows),'holders',collections.Counter(H.get(r,'?') for r in rows).most_common())
