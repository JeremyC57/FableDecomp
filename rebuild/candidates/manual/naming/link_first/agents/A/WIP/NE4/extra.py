"""extra.py KIT KEEPFOLDER : (after vtk.sh; in $W) table names that no binding gives ('no landed binding' in the vt_*.expected files) with their addresses from KEEPFOLDER/tables.tsv:
writes KEEPFOLDER/EXTRA_TABLE.tsv and appends it to the kit's TABLE_CHANGES.tsv. Witness: the kit's row whose self is the class's ??_G or ??1, else the first row that emits the table."""
import os,re,sys,glob
k,f=sys.argv[1:3]; E=os.environ['KEEP']+'/'+f; K=os.environ['KITS']+'/'+k; T=dict(l.rstrip('\n').split('\t') for l in open(E+'/tables.tsv')); need={}
for p in sorted(glob.glob(os.environ['L']+'/vtk/vt_*.expected')):
    for n in re.findall(r'(?m)^(\?\?_7\S+) retail vftable not found: no type descriptor gives it and no landed binding',open(p).read()): need.setdefault(n,[]).append(p[-17:-9])
S={}
for l in open(K+'/SELF_SYMBOLS.tsv'):
    q=l.rstrip('\n').split('\t'); S.setdefault(q[1],q[0])
R=[]
for n,rows in sorted(need.items()):
    if n not in T: print('no address for',n,rows[:4]); continue
    m=n[4:-len('6B@')]; w=S.get('??_G%sUAEPAXI@Z'%m) or S.get('??1%sUAE@XZ'%m); R.append('add\t%s\t%s\t%s\t%s: the class table of the kit\'s class, %s'%(n,T[n],w or rows[0],k,'bound by %s, whose self is in it or of it'%w if w else 'emitted by %s'%rows[0]))
have={tuple(l.split('\t')[:3]) for l in open(K+'/TABLE_CHANGES.tsv')}; new=[r for r in R if tuple(r.split('\t')[:3]) not in have]
open(E+'/EXTRA_TABLE.tsv','a').write(''.join(r+'\n' for r in new)); open(K+'/TABLE_CHANGES.tsv','a').write(''.join(r+'\n' for r in new)); print(len(need),'unbound names,',len(new),'lines added')
