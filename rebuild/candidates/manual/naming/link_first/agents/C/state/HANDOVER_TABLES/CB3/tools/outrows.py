"""outrows.py KIT: rows outside the kit that still hold a faulty copy of one of the kit's tables (GROUPS2.tsv), as README lines."""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; L=S+'lanes/CB3/'
R=set(open(L+f'in/{K}/rows.txt').read().split()); j=S+f'codex_review/kits/{K}/rows.txt'
if os.path.exists(j): R|=set(open(j).read().split())
T={}
for l in open(S+'research/sweep/GROUPS2.tsv'):
    c=l.rstrip('\n').split('\t')
    if len(c)>9: 
        a=T.setdefault(c[5],[c[6],set()]) if False else T.setdefault(c[5],[c[6],set()]); a[1]|=set(c[9].split(',')) if len(c)>9 else set()
n=0; o=set(); out=[]
for t,(nm,rows) in sorted(T.items()):
    if rows&R and rows-R:
        q=sorted(rows-R); o|=set(q); n+=1; out.append(f"0x{t.upper()} `{'::'.join(reversed(nm[4:].split('@@')[0].split('@')))}`: "+' '.join('0x'+x.upper() for x in q))
print(n,'tables',len(o),'rows'); print(' '.join(sorted(o))); print('\n'.join(out))
