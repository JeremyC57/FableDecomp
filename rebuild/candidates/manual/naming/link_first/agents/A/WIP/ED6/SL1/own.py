"""own.py : units whose object has no symbol with a landed name of the unit's own address"""
import sys,os; sys.argv=['x']; sys.path.insert(0,'w/UN'); from syms_ import table; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import BY
n=m=0; seen={}; o=open('w/SL1/own.tsv','w')
for l in open('w/M/units.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)<3 or f[1]!='have': continue
    n+=1
    try: D,U=table(f[2])
    except Exception as e: o.write('%s\terr\t%s\n'%(f[0],str(e)[:80])); continue
    N=BY.get(f[0],())
    if not any(x in D for x in N): m+=1; o.write('%s\tno\t%s\t%s\n'%(f[0],' '.join(sorted(N))[:200],' '.join(sorted(x for x in D if x[:1] in '?_@' and not x.startswith(('??_C','__real'))))[:400]))
print(n,m,file=o); o.close()
