"""pairless.py INPUT : rows of the input that respell nothing (no KIT.tsv owner_rows, no HAND.tsv line with old != new) and stand neither in MODEL.tsv / model.tsv: the build would leave them out. Last line PAIRLESS n."""
import sys,os
I=sys.argv[1].rstrip('/')+'/'; rd=lambda f:[l.rstrip('\r').split('\t') for l in open(I+f,encoding='latin1').read().split('\n') if l] if os.path.exists(I+f) else []
own=set()
for q in rd('KIT.tsv')[1:]:
    if len(q)>6: own|={x.strip() for x in q[6].replace(' ',',').split(',') if x.strip()}
own|={q[0] for q in rd('HAND.tsv') if len(q)>2 and q[1]!=q[2]}
mod={q[0] for f in('MODEL.tsv','model.tsv') for q in rd(f)}
b=[r for r in open(I+'rows.txt').read().split() if r not in own|mod]
print(' '.join(b)); print('PAIRLESS',len(b))
