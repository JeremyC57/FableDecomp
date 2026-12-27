"""tabsof.py LISTFILE: faulty tables (AF.tsv) that rows of the list hold, and which"""
import os,sys
L=os.environ['L']; R=set(open(sys.argv[1]).read().split())
for l in open(L+'/v12/pk/AF.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class' or len(q)<10: continue
    h=set(q[9].split(','))|set(q[6].replace(' ',',').split(','))
    w=h&R
    if w: print(q[2],q[0],q[1],q[3][:40],'slots',q[4],q[5],'in kit:',' '.join(sorted(w)),'out:',len([x for x in q[9].split(',') if x and x not in R]))
