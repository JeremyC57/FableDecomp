"""kitname_copies.py HAND.tsv USEDCOPIES.log...: used differing copies that carry a name the kit gives (A's queue refuses them); wants none"""
import sys
new={}
for l in open(sys.argv[1]).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[1]!=q[2]: new.setdefault(q[2],q[3])
n=0
for f in sys.argv[2:]:
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6 and q[6] in new and 'DIFF' in q[5]: n+=1; print('HIT',q[0],q[1],q[6][:120],q[4][:60])
print('kit names',len(new),'hits',n)
