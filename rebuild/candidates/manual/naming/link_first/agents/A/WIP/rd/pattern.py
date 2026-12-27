# (a) constructor directly followed by its own ??_G (the /Gy order)?  (b) which non-template functions stand alone between two on-demand ones, by kind
import re,collections
N={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if re.match('^00c[0-9a-f]{5}$',p[0]) and 0xc08000<=int(p[0],16)<0xc66000 and len(p)>1 and p[1]: N[int(p[0],16)]=p[1]
A=sorted(N)
def kind(n):
    if n.startswith('??_G') or n.startswith('??_E') or 'eletingDestructor' in n or '_deleting_' in n or 'VecDel' in n: return 'G'
    return 'T' if '?$' in n.split('@@')[0] else 'o'
K=[kind(N[a]) for a in A]
def cls(n):
    m=re.match(r'\?\?(?:0|1|_G|_E)(.*?)@@',n); return m and m.group(1)
c=collections.Counter()
for i,a in enumerate(A):
    if N[a].startswith('??_G') and i:
        q=N[A[i-1]]; c['ctor' if q.startswith('??0') and cls(q)==cls(N[a]) else 'own dtor' if q.startswith('??1') and cls(q)==cls(N[a]) else 'on demand' if K[i-1]!='o' else 'other ordinary-looking']+=1
print('what stands directly before a ??_G:',dict(c))
R=[];i=0
while i<len(A):
    if K[i]=='o':
        j=i
        while j<len(A) and K[j]=='o': j+=1
        if i and j<len(A): R.append((i,j))
        i=j
    else: i+=1
h=collections.Counter(min(j-i,12) for i,j in R); print('lengths of runs of non-template functions between on-demand ones:',sorted(h.items()))
short=[A[k] for i,j in R if j-i<=2 for k in range(i,j)]; d=collections.Counter('ctor/dtor' if N[a][:3] in('??0','??1') else 'other' for a in short); print('in runs of 1 or 2:',dict(d))
for a in short:
    if N[a][:3] not in('??0','??1'): i=A.index(a); print('  %08x to %08x %s'%(a,A[i+1],N[a][:100]))
print('== constructor directly before its own ??_G')
I={a:i for i,a in enumerate(A)}
for i,a in enumerate(A):
    if N[a].startswith('??_G') and i and N[A[i-1]].startswith('??0') and cls(N[A[i-1]])==cls(N[a]): print('  %08x %s | before it %s'%(A[i-1],N[a][3:60],''.join(K[max(0,i-9):i-1])))
print('== classes with constructor and ??_G: is the ??_G the next function?')
ct=collections.defaultdict(list); g={}
for a in A:
    m=cls(N[a])
    if N[a].startswith('??0'): ct[m].append(a)
    if N[a].startswith('??_G'): g[m]=a
for lo,hi,nm in((0xc08000,0xc3c000,'libpk 00c08-00c3b'),(0xc3c000,0xc44000,'CODA 00c3c-00c43'),(0xc44000,0xc4c000,'00c44-00c4b'),(0xc4c000,0xc66000,'00c4c-00c65')):
    n=[(c[0],g[m]) for m,c in ct.items() if m in g and lo<=c[0]<hi]
    print(' ',nm,'classes',len(n),'next',sum(1 for x,y in n if A[I[x]+1]==y),'apart',sum(1 for x,y in n if A[I[x]+1]!=y))
