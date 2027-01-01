import sys,os,csv,collections; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import sem,show; from show import *; from sem import tok
import re
RR=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['state'] not in('equal','gone')]
DR=re.compile(r'^(j\w+ ?$|mov r, \[r\]$|(test|cmp|add|sub|xor|or|and|mov|cdq|sbb) (r8?|S), (r8?|S)$|cdq|mov \[r\], r$|lea r, S|lea sp|ret|shl r|sar r|(mov|test|cmp|inc|dec|add|sub|lea|fld|fstp)\w* \w?S\b[^{?]*$|mov (r8?), \w?S$|inc r$|dec r$|push (0|1)$)')
def f(L):
    c=collections.Counter()
    for _,t in L:
        if not DR.match(t): c[t]+=1
    return c
for r in sorted(RR,key=lambda r:(r['home'],r['row'])):
    n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']
    try: X,Y=side_exe(int(r['home'],16)),side_obj(Ob(L7+'w/used/obj/%s.obj'%r['row']),n); a,b=f(tok(X)),f(tok(Y))
    except Exception as e: print('##',r['home'],r['row'],'ERR',repr(e)[:80]); continue
    g=lambda d:'; '.join((k if v==1 else '%dx %s'%(v,k)) for k,v in d.items())
    print('## %s %s %s %d/%d lines %s\n   R: %s\n   C: %s'%(r['home'],r['row'],r['used_now'][:10],len(X),len(Y),r['function_RS4'][:120],g(a-b)[:900],g(b-a)[:900]))
