"""mk.py : cand.txt.ok of THIN_3 from th1b.log and th2.log (OK pairs; a flag difference becomes a CATALOG_EDITS line)"""
import os,re,subprocess
K=os.environ['KEEP']; L=os.environ['L']; names={}; ok={}; fl={}
for f in ('DEL_1/cand.txt','DEL_2/cand.txt'):
    for l in open(K+'/'+f): q=l.split(); names[q[0]]=q[1]
for f in ('th1b.log','th2.log'):
    for l in open(L+'/'+f):
        m=re.match(r'(\w{8}) (\w{8}) OK (\d+)(?: FLAGS row (.*?) parent (.*?))? \?',l)
        if not m: continue
        a,p,_,r,q=m.groups()
        if a in ok and not (a in fl and not r): continue
        if r and '/GS' in q: continue
        ok[a]=p; fl.pop(a,None)
        if r: fl[a]=(r,q)
open(K+'/THIN_3/cand.txt.ok','w').write(''.join('%s %s %s\n'%(a,names[a],ok[a]) for a in sorted(ok))); open(K+'/THIN_3/rows.txt','w').write('\n'.join(sorted(ok))+'\n')
import csv
raw={}
open(K+'/THIN_3/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('%s\tCompilerFlags\t-\t%s\n'%(a,q) for a,(r,q) in sorted(fl.items()))); print(len(ok),fl)
