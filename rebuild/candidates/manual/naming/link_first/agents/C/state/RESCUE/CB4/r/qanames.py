# qanames.py KIT QAFILE...: Leaf lines and names.txt from q.sh output lines (last SAME line of each row wins)
import sys,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]; I=L+f'in/{K}/'
H={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace')}
O={}
for f in sys.argv[2:]:
    for l in open(L+'r/'+f):
        m=re.match(r'([0-9a-f]{8}) SAME (\[.*)',l)
        if m: O[m[1]]=re.findall(r"'([^']+)'",m[2])
rows=open(I+'rows.txt').read().split(); N=dict(l.strip().split('=',1) for l in open(I+'names.txt') if '=' in l)
for r in rows:
    n=O.get(r)
    if not n: print(r,'no line'); continue
    if len(n)>1 and r not in N: print(r,'NAMES',[x[:110] for x in n]); continue
    n=N.get(r) if len(n)>1 else n[0]
    p=I+f'src/{r}.cpp'; t=open(p,errors='surrogateescape',newline='').read()
    if re.search(r'^// *Leaf: *\S+.*$',t,re.M): t2=re.sub(r'^// *Leaf: *\S+.*$',lambda m:'// Leaf: '+n,t,count=1,flags=re.M)
    else: a=t.split('\n',1); t2=a[0]+'\n// Leaf: '+n+'\n'+a[1] if a[0].startswith('//') else '// Leaf: '+n+'\n'+t
    if t2!=t: open(p,'w',errors='surrogateescape',newline='').write(t2)
    if n!=H.get(r): N[r]=n
    else: N.pop(r,None); print(r,'same as HEAD')
open(I+'names.txt','w').write(''.join(f'{a}={b}\n' for a,b in sorted(N.items())))
print(len(N),'names')
