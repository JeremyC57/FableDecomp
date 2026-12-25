# nonamefix.py KIT: takes the NONAME lines out of the README whose callee gets exactly that name from the kit itself (RENAMED.tsv / HAND.tsv self lines); without lines left the section says so
import sys,re,os
S='/tmp/claude-0/s/912842151751/scratchpad'; K=sys.argv[1]; p=f'{S}/codex_review/kits/{K}/README.md'; t=open(p).read()
N={(q[0],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(f'{S}/lanes/CB3/in/{K}/HAND.tsv')) if len(q)>3 and q[0]==q[3]}
m=re.search(r'## Used copies that call a name without a home.*?(?=\n## )',t,re.S); s=m[0]; L=[l for l in s.split('\n') if l.startswith('| 0x')]; keep=[]
for l in L:
    c=[x.strip() for x in l.strip('|').split(' | ')]; a=re.match(r'0x([0-9A-F]{8})',c[3])[1].lower(); n=c[2].strip('`')
    if (a,n) not in N: keep.append(l)
print(K,len(L),'lines',len(keep),'left')
if not keep: new=f'## Used copies that call a name without a home (NONAME, `usedcopies.py`)\nNone left. The tool compares with the names at HEAD and prints {len(L)} lines; in all of them the called function gets exactly this name in this kit.\n'
else:
    rows={l.split('|')[1].strip() for l in keep}; new=re.sub(r'^\d+ in \d+ rows',f'{len(keep)} in {len(rows)} rows',s,flags=re.M); new='\n'.join(l for l in new.split('\n') if not l.startswith('| 0x') or l in keep)
open(p,'w').write(t.replace(s,new))
