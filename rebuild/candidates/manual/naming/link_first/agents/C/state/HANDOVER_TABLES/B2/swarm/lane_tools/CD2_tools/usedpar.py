# usedpar.py KIT: paragraph under the table of differing copies: which are used in their object and by what; the rest is unused
import subprocess,sys,os,re,ast,collections
K=sys.argv[1]; D=os.environ['KITS']+'/'+K+'/README.md'; out=subprocess.run(['python3',os.environ['L']+'/tools/usedcp.py',K],capture_output=True,text=True).stdout
G=collections.defaultdict(list); tot=0; rec=[]
for l in out.splitlines():
    r,n,rest=l.split(' ',1)[0],l.split(' ',1)[1].rsplit(' <- ',1)[0],ast.literal_eval(l.rsplit(' <- ',1)[1]); rec.append((r,n,rest))
bad={(r,n) for r,n,x in rec}; used=set(); ch=True
# used = a section that is no differing/unused copy refers to it: class table, own function, or a copy that is used itself. Copies that nothing refers to are no users.
SF={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}
for r,n,x in rec:
    tot+=1
    if x: G[n].append((r,x))
t=open(D).read(); t=re.sub(r'\nReferred to in their object.*?(?=\n\n## |\n## )','',t,flags=re.S)
p='\nReferred to in their object, so open work (%d of %d copies):\n'%(sum(map(len,G.values())),tot)+''.join('- `%s` in %s, by %s\n'%(n,' '.join('0x'+r.upper() for r,x in v),', '.join('`%s`'%y for y in sorted({y for r,x in v for y in x}))) for n,v in sorted(G.items()))+'\nNothing in their object refers to the other %d.'%(tot-sum(map(len,G.values())))
i=t.index('## Copies that differ'); j=t.find('\n## ',i+5); t=t[:j].rstrip()+'\n'+p+'\n'+t[j:]; open(D,'w').write(t); print(p)
