"""copy.py ADDR|SYMBOLPART .. : all rows known so far that carry a WRONG used copy of this home (live from the count), and the cures written down by other agents"""
import sys,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/tmp1/'
for q in sys.argv[1:]:
    d={}
    for o in glob.glob(S+'cps/sl_random/sl/*.out')+glob.glob(S+'cps/sl/*.out'):
        for l in open(o):
            p=l.rstrip('\n').split('\t')
            if len(p)>5 and p[4].startswith('USED') and (q==p[1] or q in p[6]): d.setdefault((p[1],p[2],p[6]),[]).append(p[0])
    for k,v in sorted(d.items(),key=lambda x:-len(x[1]))[:15]: print(len(v),'rows',k[0],k[1],'bytes',k[2][:200],' '.join(sorted(v)[:12]))
    for f in ('CURES.tsv','HEADERS.tsv'):
        if os.path.exists(S+'cp/out/'+f):
            for l in open(S+'cp/out/'+f):
                if q in l: print(f,l.rstrip()[:700])
