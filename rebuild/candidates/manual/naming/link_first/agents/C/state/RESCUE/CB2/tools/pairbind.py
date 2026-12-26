"""pairbind.py KIT.. : a symbol that a kit's files newly call must not already be bound to another address in the landed rebuild/oracles/reloc_bindings.tsv."""
import sys,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'
t=subprocess.run(['git','-C',S+'wt_cb2_g','show','origin/FullDecomp-C:rebuild/oracles/reloc_bindings.tsv'],capture_output=True).stdout.decode()
B=collections.defaultdict(set)
for l in t.splitlines():
    p=l.split('\t')
    if len(p)>2 and p[0].startswith('?'): B[p[0]].add(p[1])
for k in sys.argv[1:]:
    n=0
    try: rows=open(L+'r/%s/pairs.tsv'%k).read().splitlines()
    except OSError: print(k,'no pairs.tsv'); continue
    for l in rows:
        p=l.split('\t')
        if len(p)>3 and p[2] in B and p[3] not in B[p[2]]: print('PAIRBIND STOP',k,p[0],p[2][:90],p[3],'landed',*sorted(B[p[2]])); n+=1
    print(k,len(rows),'pairs,',n,'stops')
