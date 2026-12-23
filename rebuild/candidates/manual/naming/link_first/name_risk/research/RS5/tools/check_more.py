"""check_more.py: 20-case checks for the rules check20.py leaves out, and the balance assert with a deliberate mistake"""
import sys; sys.argv=['x']
from db import *
import random,struct,pickle,tabs,subprocess
from copies import pe
E,fb,CD,SC,VS,RN=pickle.load(open(ME+'/work/edits.pkl','rb')); random.seed(9)
A={(int(k,16) if isinstance(k,str) else k):v for k,v in tabs.A.items()}
import bisect
from shared_auto import starts,xr
def imms(a):
    i=bisect.bisect_right(starts,int(a,16)); n=min(0x80,(starts[i]-int(a,16)) if i<len(starts) else 0x80)
    r=pe.read(int(a,16),n); return [struct.unpack_from('<I',r,i)[0] for i in range(len(r)-3)]
def show(r,c,f,w):
    c=sorted(set(c)); s=random.sample(c,min(20,len(c))); bad=[x for x in s if not f(*x)]
    print('%s: %d of %d held; wrong accepted %d; all %d of %d'%(r,len(s)-len(bad),len(s),sum(f(*w(x)) for x in s),sum(f(*x) for x in c),len(c)),bad[:6])
ed=[(e[0],e[5],e[4]) for e in E if e[4] and e[5]]
c=[(a,re.match(r'\?\?1\w*?_([0-9a-f]{8})@@',n).group(1)) for g,a,n in ed if re.match(r'\?\?1\w*?_([0-9a-f]{8})@@',n) and re.match(r'\?\?1\w*?_01',n)]
def intab(a,t):      # the destructor stores the table, or a function that stands in the table calls it (the store is inlined down to the base)
    if int(t,16) in imms(a): return True
    d=pe.read(int(t,16),0x40); return any('%08x'%f in selfn and a in callee('%08x'%f)[:1] for f in struct.unpack('<16I',d))
D_=[x for x in c if not any(e[5]==x[0] and 'typed lists' in e[0] for e in E)]
def callee(a):       # a deleting destructor: the first call of the function
    r=pe.read(int(a,16),0x30); o=[]
    for i in range(len(r)-5):
        if r[i]==0xe8:
            t=int(a,16)+i+5+struct.unpack_from('<i',r,i+1)[0]
            if '%08x'%(t&0xffffffff) in selfn: o.append('%08x'%t)
    return o
show('destructor named after its table address',D_,intab,lambda x:(x[0],'%08x'%(int(x[1],16)-0x400)))
c=[(a,re.match(r'\?\?_G(.*?)@@UAE',n).group(1)) for g,a,n in ed if re.match(r'\?\?_G(.*?)@@[UM]AE',n)]
words={}
def slot(a,X):       # the address stands in a table whose RTTI is X, or of a class below it without its own destructor
    va=struct.pack('<I',int(a,16))
    for t in TAB.get(a,()):
        for y in A.get(t,[]):
            if y=='??_7'+X+'@@6B@' or y.startswith('??_7'+X+'@@'): return True
    return False
TAB=collections.defaultdict(set)
import array
tb=sorted(A)
for i,t in enumerate(tb):
    end=min(tb[i+1] if i+1<len(tb) else t+0x100,t+0x200)
    d=pe.read(t,end-t)
    for k in range(0,len(d)-3,4): TAB['%08x'%struct.unpack_from('<I',d,k)[0]].add(t)
show('deleting destructor: a table of that RTTI class holds the address',c,slot,lambda x:(x[0],'CWrong'))
c=[(a,a) for g,a,n in ed if n.startswith('?ScalarDeletingDestructor_')]
def isdd(a,b):
    r=pe.read(int(b,16),0x60); return r[:2]==b'\x56\x8b' and b'\xf6\x44\x24\x08\x01' in r
show('ScalarDeletingDestructor: code tests the delete flag',c,isdd,lambda x:(x[0],'%08x'%(int(x[1],16)+16)))
b=[a for a,_ in c if any('CV' not in y and y for t in TAB.get(a,()) for y in A.get(t,[]))]
print('of these in a table that has an RTTI name:',len(b),b[:6],[A[t] for a in b[:3] for t in TAB[a]][:3])
t=open('final.py').read()
bad=t.replace("# each input entry","for e in E: e[8]=[x for x in e[8] if x!='S51']\n# each input entry",1).replace("open(ME+'/'+p,'w'","open('/dev/null','w'")
r=subprocess.run(['python3','-c',bad],capture_output=True,text=True); print('one entry dropped -> assert fires:','AssertionError' in r.stderr)
print('--- table-named destructors not shown by that route')
for a,t in sorted(set(D_)):
    if not intab(a,t): print(a,t,[(e[0],e[3][:40],e[4][:60],e[6][:170]) for e in E if e[5]==a][:2])
