"""verd.py : how far the reading is: every pair of SIEVE_ALL with the emulator's word; HAND.tsv (home, row or *, class, note) has the last word"""
import csv,collections,os,sys
J=os.environ['KEEP']+'/used/'; R=list(csv.DictReader(open('w/J/SIEVE_ALL.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); E={}
for f in('w/J/EMU_A.0','w/J/EMU_A.1'):
    for l in open(f,encoding='latin1'):
        q=l.rstrip('\n').split('\t'); E[q[0],q[2]]=q
H={}
if os.path.exists(J+'HAND.tsv'):
    for l in open(J+'HAND.tsv',encoding='latin1'):
        q=l.rstrip('\n').split('\t'); H[q[0],q[1]]=(q[2],q[3])
c=collections.Counter(); todo={}
for r in R:
    k=(r['home'],r['group']); h=H.get((r['home'],r['row'])) or H.get((r['home'],'*')); e=E.get(k); w='hand '+h[0] if h else e[3] if e else 'not run'; c[w]+=1
    if not h and w!='same+': todo.setdefault(k,(r,e))
print(sum(c.values()),dict(c),'different copies to read',len(todo))
if len(sys.argv)>1:
    for (h,g),(r,e) in sorted(todo.items()): print(h,r['row'],e[3] if e else '-',*( (e[4],e[5],e[7][:170],e[8][:260]) if e else ()),'|',r['function'][:60],sep='  ')
