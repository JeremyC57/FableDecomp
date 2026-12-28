"""specck.py KIT: class and function of every line of k/KIT.spec.tsv must have balanced < >; else desc3.py cut the comment line inside a template and the catalog and the labels get a broken class"""
import os,sys
b=0
for l in open(os.environ['L']+'/k/%s.spec.tsv'%sys.argv[1],encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    for x in q[1:3]:
        y=x.replace('->','').replace('operator<<','').replace('operator<=','').replace('operator<','').replace('operator>>','').replace('operator>=','').replace('operator>','')
        if y.count('<')!=y.count('>'): b+=1; print('SPEC',q[0],x[:120])
print('specck %d cut'%b); sys.exit(b>0)
