# kit rows with a new name: landed bindings to them that still spell another name, and whose witness is not in the kit
import sys
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'
new={};rows=set()
for k in sys.argv[1:]:
    rows|=set(open(I+k+'/rows.txt').read().split())
    for l in open(I+k+'/names.txt'):
        if '=' in l and not l.startswith('#'):
            r,n=l.rstrip('\n').split('=',1); new[r]=n
import collections
old=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2 and p[1] in new and p[0]!=new[p[1]]: old[p[2]].add((p[1],p[0]))
n=0
for w in sorted(old):
    m='KIT' if w in rows else 'OPEN'
    for t,s in sorted(old[w]):
        if m=='OPEN' or '-a' in sys.argv: print(m,w,t,s[:150]); n+=1
print(n,'open; no name:',sorted(r for r in rows if r not in new))
