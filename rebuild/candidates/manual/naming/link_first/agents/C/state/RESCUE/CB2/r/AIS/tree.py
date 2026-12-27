# tree.py [CLASS..] : AI state groups by base (RTTI): ctor row, Alloc row, slot-0 row, dtor flag, header; '*' = row already in C_AISTATE_1..4. Run in a tree.
import re,glob,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'
B={}
for l in open('ghidra_out/rtti_bases.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and 'CAIStateGroup' in q[1]: B[q[1]]=q[3].split('@')[0]
D={}
for c,b in B.items(): D.setdefault(b,[]).append(c)
files=[os.path.basename(p) for p in glob.glob('rebuild/src/compiled/*/*/*.cpp')]
LA={l.split('\t')[1]:l.rstrip('\n').split('\t') for l in open(L+'r/AIS/LIST_A.tsv')}
have={l.strip() for k in '1234' for l in open(L+'r/C_AISTATE_%s/in.txt'%k)}
V={}
for l in open(L+'tt/rttivt.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[2]=='0': V.setdefault(q[0],[]).append((q[1],q[3]))
def info(c):
    k=c.replace('_',''); al=[f[-12:-4] for f in files if f.startswith(k+'_Alloc_')]; s=lambda a:a+('*' if a in have else '')
    f=LA.get(c); return 'ctor %s %s alloc %s slot0 %s hdr %s'%(s(f[0]) if f else '-',(f[3][:8]+'/'+f[4][:8]) if f else '',','.join(map(s,al)) or '-',' '.join(t+':'+s(a) for t,a in V.get(c,[])) or '-','yes' if os.path.exists('rebuild/include/engine/%s.h'%c) else 'NO')
def show(c,n=0):
    print('  '*n+c[14:] if c.startswith('CAIStateGroup_') else '  '*n+c,'|',info(c))
    for d in sorted(D.get(c,[])): show(d,n+1)
for c in sys.argv[1:] or ['CAIStateGroupBase']: show(c)
