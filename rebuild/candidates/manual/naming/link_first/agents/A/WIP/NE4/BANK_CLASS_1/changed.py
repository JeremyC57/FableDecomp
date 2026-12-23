"""changed.py : changed.tsv, rows_all.txt and ADDR.leaf from the trees $L/a2T (before) and $L/bcT (after edit.py)"""
import os,re,glob,subprocess
L=os.environ['L']; E=os.environ['KEEP']+'/BANK_CLASS_1/'; A=L+'/a2T/'; B=L+'/bcT/'; out=[]; old=dict(l.rstrip('\n').split('\t') for l in open(E+'oldself.tsv')); leaf=lambda t:(re.search(r'^// Leaf: (\S+)',t,re.M) or [0,None])[1]
for f in glob.glob(B+'rebuild/src/compiled/*/*/*.cpp'):
    g=f.replace(B,A); n=open(f,errors='replace').read(); o=open(g,errors='replace').read()
    if n!=o: a=f[-12:-4]; out.append((a,old.get(a) or leaf(o),leaf(n)))
open(E+'changed.tsv','w').write(''.join('%s\t%s\t%s\n'%x for x in sorted(out))); open(E+'rows_all.txt','w').write(''.join(x[0]+'\n' for x in sorted(out)))
for a,o,n in out:
    if a.startswith('00') and o!=n: open(L+'/bc/'+a+'.leaf','w').write(o+' '+n+'\n')
print(len(out),sum(x[1]!=x[2] for x in out),[x for x in out if None in x])
