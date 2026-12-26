"""mksig.py KEEPFOLDER KIT BYCODELOG : after trial.sh and bycode.py --leaf > LOG: KIT.tsv (self line for every row whose own name changes, binder lines from HAND.tsv), LABELS.tsv, MANIFEST_RELABEL.tsv; prints own names that no PDB name set has"""
import sys,re,os,csv,glob,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
d,kit,log=sys.argv[1]+'/',sys.argv[2],sys.argv[3]
own=dict(re.match(r'OWN NAME (\w+) \S+ -> (\S+)',l).groups() for l in open(log) if l.startswith('OWN NAME'))
for a in own:   # the whole name when the log cut it: the row's Leaf line
    m=re.search(r'// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read())
    if m and m[1].startswith(own[a]): own[a]=m[1]
names=collections.defaultdict(set)
for f in glob.glob('ghidra_out/*pdb_names.tsv')+['ghidra_out/egod_carved_names.tsv']:
    for l in open(f,errors='replace'):
        for t in l.rstrip('\n').split('\t'):
            if t.startswith('?'): names[t].add(os.path.basename(f)[:9])
H=[r for r in csv.DictReader(open(d+'HAND.tsv'),delimiter='\t',quoting=3)]
for r in H:   # the whole name when the log cut it
    if r['owner']==r['target'] and own.get(r['owner']) and r['new'].startswith(own[r['owner']]): own[r['owner']]=r['new']
for a,n in own.items():
    for r in H:
        if r['target']==a and r['new'].startswith(n): own[a]=r['new']
T=collections.OrderedDict()
for r in sorted(H,key=lambda r:r['target']):
    if r['owner']==r['target']: continue
    T.setdefault((r['target'],r['new']),[]).append(r['owner'])
o=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
for (t,n),w in T.items(): o.append('\t'.join((t,'ED4','binder','binder','hand_port',n,','.join(sorted(set(w))),'')))
for a,n in sorted(own.items()): o.append('\t'.join((a,'ED4','self','self','hand_port',n,a,'')))
open(d+kit+'.tsv','w').write('\n'.join(o)+'\n')
def pretty(n):
    k=re.match(r'\?\?_G(\w+)@((?:\w+@)*)@',n)
    if k: q='::'.join([y for y in k[2].split('@') if y][::-1]+[k[1]]); return q,"`scalar deleting destructor'"
    k=re.match(r'\?\?4(\w+)@((?:\w+@)*)@',n)
    if k: q='::'.join([y for y in k[2].split('@') if y][::-1]+[k[1]]); return q,'operator='
    if n.startswith('??$'):
        import subprocess
        u=subprocess.run(['llvm-undname','--no-calling-convention','--no-return-type','--no-access-specifier',n],capture_output=True,text=True).stdout.split('\n')[1]
        u=re.sub(r'\b(class|struct|enum) ','',u); d=0
        for i,c in enumerate(u):
            if c=='<': d+=1
            elif c=='>': d-=1
            elif c=='(' and d==0: u=u[:i]; break
        d=0; cut=-1
        for i,c in enumerate(u):
            if c=='<': d+=1
            elif c=='>': d-=1
            elif d==0 and u[i:i+2]=='::': cut=i
        return (u[:cut] if cut>=0 else ''),u[cut+2 if cut>=0 else 0:]
    m=re.match(r'\?\?([01])(\?\$.+?@@|\w+)@?((?:[\w]+@)*)@',n)
    if m:
        c=m[2]; s=[x for x in m[3].split('@') if x][::-1]; q='::'.join(s+[c]); return q,('~' if m[1]=='1' else '')+c
    m=re.match(r'\?(\w+)@(.*)$',n); x=m[2]
    if x.startswith('?$'):
        k=re.match(r'\?\$(\w+)@(.*?)@@(?=[A-Z@])',x); inner=re.sub(r'^[VU]','',k[2]); inner='::'.join([y for y in inner.split('@') if y][::-1]); return '%s<%s>'%(k[1],inner),m[1]
    s=[]; 
    while not x.startswith('@'):
        k=re.match(r'(\w+)@',x)
        if not k: break
        s.append(k[1]); x=x[k.end():]
    return '::'.join(s[::-1]),m[1]
M={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('rebuild/manifest/functions.tsv',errors='replace')}
lab=['address\tname\tevidence']; rel=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']
for a,n in sorted(own.items()):
    q,f=pretty(n); lab.append('\t'.join((a,(q+'::' if q else '')+f,'PDB name' if n in names else 'SEE README')))
    if n not in names: print('not in a PDB:',a,n)
    r=M.get(a)
    short=lambda s:s.split('::')[-1].lstrip('~')
    if r and (r[1]!=f or short(r[2])!=short(q)) and not (r[1].lstrip('~')==f.lstrip('~') and short(r[2])==short(q)): rel.append('\t'.join((a,q or '_global',f,r[1],r[2])))
open(d+'LABELS.tsv','w').write('\n'.join(lab)+'\n'); open(d+'MANIFEST_RELABEL.tsv','w').write('\n'.join(rel)+'\n')
rows=open(d+'rows.txt').read().split(); act={r['owner'] for r in H}|set(own)
open(d+'MODEL.tsv','w').write('row\twhy\n'+''.join('%s\tdeclarations only\n'%a for a in rows if a not in act)); print(len(rows),'rows',len(own),'own names',len(T),'called names; model only:',[a for a in rows if a not in act])
