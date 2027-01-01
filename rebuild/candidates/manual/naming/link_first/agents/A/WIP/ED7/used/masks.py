import sys,os,csv; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
import re
RR=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['state'] in('differs','unknown target','unknown')]
print(len(RR))
def mk(L):
    o=[]
    for k,(p,m,t) in enumerate(L):
        if re.search(r'\+ 0x6c\]',t):
            for q,m2,t2 in L[k+1:k+8]:
                if m2=='and' or (m2=='test' and '0x' in t2): o.append(m2+' '+t2.split(',')[-1].strip()); break
            else: o.append('?')
    return ','.join(o)
for r in RR:
    if 'Thing' not in r['function_RS4'] and 'TC' not in r['function_RS4']: continue
    n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']
    try: a,b=mk(side_exe(int(r['home'],16))),mk(side_obj(Ob(L7+'w/used/obj/%s.obj'%r['row']),n))
    except Exception as e: print(r['home'],r['row'],'ERR',e); continue
    if a or b: print(r['home'],r['row'],r['used_now'],'R',a,'| C',b,'' if a==b else '  <<<',r['function_RS4'][:110])
