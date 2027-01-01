"""number of calls per callee, Fable.exe v copy, for the stlport-like pairs: shows a missing allocate/free/construct"""
import sys,os,csv,collections,re; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
RR=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['state'] not in('equal','gone')]
def c(L): return collections.Counter(re.sub(r'\{NOWHERE\}','!!',t)[:70] for p,m,t in L if m=='call' or (m=='jmp' and '@' in t))
for r in sorted(RR,key=lambda r:(r['home'],r['row'])):
    n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']; a,b=c(side_exe(int(r['home'],16))),c(side_obj(Ob(L7+'w/used/obj/%s.obj'%r['row']),n))
    if a!=b: print(r['home'],r['row'],r['function_RS4'][:60],'\n    R',dict(a-b),'\n    C',dict(b-a))
