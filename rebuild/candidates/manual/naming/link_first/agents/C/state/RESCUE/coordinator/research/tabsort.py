import re,difflib,sys
from collections import Counter
S='/tmp/claude-0/s/912842151751/scratchpad'; K=S+'/codex_review/kits/%s/stage/'%sys.argv[1]
pdb=[open('ghidra_out/%s_obj_functions.tsv'%x,errors='replace').read() for x in ('egor','fablewin')]
kinds=Counter(); odd={}; names=Counter(); nf=[]
for l in open(S+'/research/ks.txt'):
    f=l.strip(); a=open(f,encoding='latin1').read().splitlines(); b=open(K+f,encoding='latin1').read().splitlines(); cls=None
    for g in difflib.unified_diff(a,b,n=200,lineterm=''):
        if g[:3] in('---','+++') or g[:2]=='@@': continue
        s=g[1:].split('//')[0].strip(); m=re.match(r'(?:class|struct) (\w+)',s)
        if m and ('{' in s or ':' in s) and g[0]!='-': cls=m.group(1)
        if g[0]==' ': continue
        if g[0]=='-' and re.fullmatch(r'virtual ~\w+\(\);',s): kinds['-dtor']+=1
        elif g[0]=='+' and re.fullmatch(r'(public|private|protected):',s): kinds['+'+s]+=1
        elif g[0]=='+' and s.startswith('virtual ') and s.endswith(';') and '~' not in s:
            kinds['+virtual']+=1; nm=re.search(r'(\w+)\s*\(',s).group(1); names[(cls,s)]+=1
            if not any('?%s@%s@'%(nm,cls) in p for p in pdb): nf.append((f[-12:-4],cls,s))
        else: odd.setdefault(f[-12:-4],[]).append(g)
print(kinds,'files with other lines',len(odd)); print('not in PDB',len(nf)); [print('  ',x) for x in nf[:30]]
for (c,s),n in names.most_common(40): print(n,c,s[:150])
o=open(S+'/research/odd.txt','w')
for k,v in sorted(odd.items()): o.write('== '+k+'\n'+''.join(x[:300]+'\n' for x in v))
