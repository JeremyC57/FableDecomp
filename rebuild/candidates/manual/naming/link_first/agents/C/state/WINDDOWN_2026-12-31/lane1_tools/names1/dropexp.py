"""dropexp.py KIT [write]: lines of names1/in/KIT/EXPECTED_ADD.tsv for handler addresses that the table proposal bound (parent's __ehhandler$ line with a target) and the lane kit binds no more
(unwadd.py/ehconf.py made it a map-only line, target '-'): the tables get nothing there, so no move. Runs at the end of mkkit.sh."""
import os,sys
N='/tmp/claude-0/s/912842151751/scratchpad/swarm/names1/'; L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/'; K=sys.argv[1]
rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,encoding='latin1')] if os.path.exists(p) else []
I=N+'in/%s/'%K; J=L+'k/%s/'%K; F=I+'EXPECTED_ADD.tsv'
was={q[3] for q in rd(I+'HAND.tsv') if len(q)>3 and q[1].startswith('__ehhandler$') and q[3]!='-'}|{q[0] for q in rd(I+'KIT.tsv') if len(q)>5 and q[5].startswith('__ehhandler$')}
now={q[3] for q in rd(J+'HAND.tsv') if len(q)>3 and q[3]!='-'}|{q[0] for q in rd(J+'KIT.tsv') if len(q)>5}
go=was-now; t=open(F,encoding='latin1').read().splitlines(True) if os.path.exists(F) else []; out=[l for l in t if l.split('\t')[0] in go]
print('EXPECTED_ADD lines without a table line now:',len(out),*[l.split('\t')[0] for l in out])
if len(sys.argv)>2 and out: open(F,'w',encoding='latin1').write(''.join(l for l in t if l not in out)); print('taken out, left',len(t)-len(out))
