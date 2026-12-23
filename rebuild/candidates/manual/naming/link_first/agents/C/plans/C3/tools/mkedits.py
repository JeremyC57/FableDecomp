"""mkedits.py: tmp/edits.tsv (row, entry, dir, X, N) of every row not held by a claim and not in a B plan line; held ones to tmp/held.tsv. Claims read now."""
import sys,os,json,collections
sys.dont_write_bytecode=True; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H+'/c4',H]
from data import *
F=json.load(open(T+'/tmp/facts3.json')); cl=claims(); bp=bplan()
R=[l.rstrip('\n').split('\t') for l in open(T+'/tmp/decide.tsv')][1:]; PU=[l.rstrip('\n').split('\t') for l in open(T+'/tmp/puse.tsv')]
out=[];hd=[]
def put(a,i,d,x,n):
    h=held(cl,a) or ('B plan '+','.join(sorted(bp[a])) if a in bp else '')
    (hd if h else out).append((a,str(i),d,x,n)+((h,) if h else ()))
for r in R:
    i=int(r[0])
    if r[1]=='self': put(r[2],i,'self',r[3],r[5])
    else:
        for c in F[i]['callers']: put(c['a'],i,'use',r[4],r[5])
for r in PU:
    if (r[6],r[0],'use',r[3],r[5]) not in out: put(r[6],r[0],'puse',r[3],r[5])
# X stands but uses listed: nothing to edit in the caller
out.sort(key=lambda r:(r[0],{'self':0}.get(r[2],1)))
open(T+'/tmp/edits.tsv','w').write('row\ti\tdir\tX\tN\n'+''.join('\t'.join(r)+'\n' for r in out)); open(T+'/tmp/held.tsv','w').write(''.join('\t'.join(r)+'\n' for r in hd))
names={r[3] for r in out}|{r[4] for r in out}; json.dump(demangle(names),open(T+'/tmp/dem.json','w'))
print(len(out),'edits in',len({r[0] for r in out}),'rows; held',len(hd),'in',len({r[0] for r in hd}))
