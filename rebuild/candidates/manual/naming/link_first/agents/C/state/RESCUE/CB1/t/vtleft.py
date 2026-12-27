#!/usr/bin/env python3
"""vtleft.py VT_GONE.tsv ROWS OLD NEW: class tables (??_7) that a row's HEAD object defines and its new object does not, without a line (row, table) in VT_GONE.tsv.
ROWS: file of row addresses. OLD / NEW: path patterns with {a} (and {b} {c} = the first two byte pairs). Prints one line per open table; last line `vtleft N`."""
import sys,subprocess,os
g,rows,old,new=sys.argv[1:5]
G={tuple(l.rstrip('\n').split('\t')[:2]) for l in open(g)} if os.path.exists(g) else set()
# single cases that account A agreed to: vtleft_agreed.tsv beside this file (address, table, A's entry); both must be equal; each one is printed
AG={tuple(q[:2]):q[2] for q in (l.rstrip('\n').split('\t') for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'vtleft_agreed.tsv')) if l[:1]!='#') if len(q)==3 and q[2]}
def tabs(p,a):
    f=p.format(a=a,b=a[:2],c=a[2:4])
    if not os.path.exists(f): return None
    r=set()
    for l in subprocess.run(['llvm-objdump','-t',f],capture_output=True,text=True).stdout.splitlines():
        q=l.split()
        if q and q[-1].startswith('??_7') and '(sec  0)' not in l and '(sec 0)' not in l: r.add(q[-1])
    return r
# main, 2026-12-27: a new row (newrows.py: in the kit's NEW_ROWS.tsv and not at HEAD) has no HEAD object, so no table can have left; its new object must be there; each one is printed. A row of that list that HEAD has stops the tool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from newrows import new as newrows
NR=set(newrows(os.path.dirname(os.path.abspath(rows))))
n=0
for a in open(rows).read().split():
    o,w=tabs(old,a),tabs(new,a)
    if a in NR and w is not None:
        if o is not None: print(a,'new row, but a HEAD object is there'); n+=1
        else: print(a,'new row, no HEAD side')
        continue
    if o is None or w is None: print(a,'no object'); n+=1; continue
    for t in sorted(o-w):
        if (a,t) in G: continue
        if (a,t) in AG: print(a,'left without a VT_GONE line, agreed:',t,'|',AG[a,t]); continue
        print(a,'left without a VT_GONE line:',t); n+=1
print('vtleft',n)
