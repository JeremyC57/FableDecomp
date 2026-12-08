# rsedit.py <rundir> <addr> <new symbol> <vft> <slot> <old decl line (exact, stripped)> <new decl line> [old=new extra line replacements...]
# copies orig/<a>.cpp -> rows/<a>.cpp with the declaration replaced (exactly one match), the // Leaf: line set, and a respell note.
import sys,os,re,subprocess
R,a,new,vft,slot,od,nd=sys.argv[1:8]; extra=sys.argv[8:]
t=open(f'{R}/orig/{a}.cpp').read(); L=t.split('\n')
idx=[i for i,l in enumerate(L) if l.strip()==od]
assert len(idx)==1,(a,'decl matches',len(idx)); i=idx[0]
ind=L[i][:len(L[i])-len(L[i].lstrip())]
L[i]=ind+nd
t='\n'.join(L)
for x in extra:
    o,n=x.split('=>',1); assert t.count(o)>=1,(a,'extra not found',o); t=t.replace(o,n)
m=re.search(r'^// Leaf: (\S+)$',t,re.M)
old=open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv').read()
old=([l.split('\t')[1] for l in old.split('\n') if l.startswith(a+'\t')] or [__import__('json').load(open(R+'/head/payload.json'))and [e['leaf'] for e in __import__('json').load(open(R+'/head/payload.json'))['result']['authored'] if e['address']==a][0]])[0]
pdb=subprocess.run([os.environ['A']+'/tools/pdbq.sh',new],capture_output=True,text=True).stdout.strip().rsplit(':',1)[1].strip()
note=(f'// Leaf: {new}\n// Respell (agent BEH11, NAME_FIXES_QUEUE PRIORITY beh8): was {old}; the PDB spelling ({pdb.replace(" "," + ")}) at retail vftable '
      f'0x{vft.upper()} slot {slot} = 0x{a.upper()}.\n//   Declaration only (virtual / access / types as the PDB); the local model already has its vptr, so no member moves.')
if m: t=t.replace(m.group(0),note,1)
else:
    k=t.index('\n')+1; t=t[:k]+note+'\n'+t[k:]
open(f'{R}/rows/{a}.cpp','w').write(t); print(a,'ok',pdb)
