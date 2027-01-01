"""g.py < lines "G<n> tab class tab note" : hand verdicts for whole groups of w/J/fam.txt (all copies of the group) into HAND.tsv"""
import sys,os,re
J=os.environ['S']+'/keep/ED6/J/used/'; G={}; cur=None
for l in open('w/J/fam.txt',encoding='latin1'):
    m=re.match(r'==== (G\d+)  \d+ copies  (\w+) (\w+)',l)
    if m: cur=m[1]; G[cur]=[(m[2],m[3])]
    elif l.startswith('  others: '): G[cur]+=[tuple(x.split(':')) for x in l.split()[1:]]
# a copy stands for all rows with the same code: take the whole group of the sieve
import csv; R=list(csv.DictReader(open('w/J/SIEVE_ALL.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); gr={(r['home'],r['row']):r['group'] for r in R}; mem={}
for r in R: mem.setdefault((r['home'],r['group']),[]).append(r['row'])
n=0
with open(J+'HAND.tsv','a',encoding='latin1') as F:
    for l in sys.stdin:
        q=l.rstrip('\n').split('\t')
        if len(q)<3: continue
        for h,a in G[q[0]]:
            for b in mem[h,gr[h,a]]: F.write('\t'.join((h,b,q[1],q[2]))+'\n'); n+=1
print(n,'lines')
