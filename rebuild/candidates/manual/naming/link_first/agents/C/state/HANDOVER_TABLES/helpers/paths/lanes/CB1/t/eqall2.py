# eqall.py ROW... (tree $W): compiles each row to L/v12/cx, finds its own function by Leaf (full, part, or the HEAD self), compares bytes and every bound reference with Fable.exe; prints only what is not equal, then a count
from lib import *
from neqx import read
import cmpx
from concurrent.futures import ThreadPoolExecutor
t,u=bind(); SS={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'): q=l.split('\t'); SS.setdefault(q[0],q[1])
def go(a):
    o=L+'/v12/cx/%s.obj'%a; tx=open(src(a),encoding='latin1').read(); m=re.search(r'^//\s*Leaf:\s*(\S+)',tx,re.M); lf=m[1] if m else SS.get(a,'?')
    r=cc(src(a),o,flags(a))
    if r[0]: return a,'COMPILE',r[1][-300:]
    S,Y=read(o); c=[y for y in Y if y[2]>0 and y[3] in(2,3) and S[y[2]][0].startswith('.text') and not y[0].startswith(('.text','$'))]
    e=[y for y in c if y[0]==lf] or [y for y in c if y[0]==SS.get(a)] or [y for y in c if y[0].startswith(lf)] or [y for y in c if re.match(r'\?%s@'%re.escape(lf),y[0])]
    if not e: return a,'NOLEAF',lf
    y=e[0]; x=cmpx.cmpr(a,o,y[0]); bad=[]
    for k,sn,ty in S[y[2]][2]:
        k-=y[1]
        if k<0: continue
        v=dw(int(a,16)+k); v=(v+int(a,16)+k+4)&0xffffffff if ty==20 else v
        if sn in t and '%08x'%v not in t[sn] and not sn.startswith(('??_C','$')): bad.append('%08x %s'%(v,sn[:90]))
    return a,('EQ' if x[0]=='EQUAL' and not bad else 'NE'),x,bad,y[0][:80]
n=0
with ThreadPoolExecutor(int(os.environ.get("EQJ","2"))) as ex:
    for r in ex.map(go,sys.argv[1:]):
        if r[1]=='EQ': n+=1
        else: print(*r)
print('equal',n,'of',len(sys.argv)-1)
