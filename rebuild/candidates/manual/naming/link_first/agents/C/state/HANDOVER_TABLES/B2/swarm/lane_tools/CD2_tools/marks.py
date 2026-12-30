"""marks.py LANE: switches of the lane's rows (through included rows) whose own branch in a header brings __declspec(noinline) / __forceinline / FABLE_FORCEINLINE; keyword macros resolved one step"""
import re,sys,glob,os
L='SCRATCH/lanes/CD2/'; D=L+sys.argv[1]+'/'; T=D+'t/rebuild/'
KW=re.compile(r'__declspec\s*\(\s*noinline|__forceinline|FABLE_FORCEINLINE|FABLE_NOINLINE'); B={}   # macro -> [(file,line,text)]
files=[f for f in glob.glob(T+'include/**/*.h',recursive=True)]
km=set()
for f in files:
    for l in open(f,errors='replace'):
        m=re.match(r'\s*#\s*define\s+(\w+)\s+(.*)',l)
        if m and KW.search(m[2].split('//')[0]): km.add(m[1])
km-={'FABLE_FORCEINLINE','FABLE_NOINLINE'}; K2=re.compile(KW.pattern+(('|\\b(?:'+'|'.join(km)+')\\b') if km else ''))
for f in files:
    st=[]
    for i,l in enumerate(open(f,errors='replace'),1):
        c=l.split('//')[0]; m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',c)
        if m:
            k,x=m[1],m[2]
            if k in('if','ifdef','ifndef'): neg=set(re.findall(r'!\s*defined\s*\(?\s*(\w+)',x)); st.append(set(re.findall(r'FABLE_\w+',x))-neg if k!='ifndef' else {'!'+y for y in re.findall(r'FABLE_\w+',x)})
            elif k=='elif' and st: st[-1]=set(re.findall(r'FABLE_\w+',x))
            elif k=='else' and st: st[-1]={('!'+y if y[0]!='!' else y[1:]) for y in st[-1]}
            elif k=='endif' and st: st.pop()
            continue
        if K2.search(c) and st:
            for y in st[-1]:
                if y[0]!='!' : B.setdefault(y,[]).append((os.path.basename(f),i,l.strip()[:110]))
def defs(p,seen):
    if p in seen: return []
    seen.add(p); t=open(p,errors='replace').read(); r=re.findall(r'^\s*#\s*define\s+(FABLE_\w+)',t,re.M)
    for m in re.finditer(r'^#include "\.\./(src/compiled/[^"]+)"',t,re.M): r+=defs(T+m[1],seen)
    return r
n=0
for r in open(D+'rows.txt').read().split():
    p=D+f'src/{r}.cpp'
    t=open(p).read(); own=len(re.findall(KW,re.sub(r'//.*','',t)))
    if own: print(r,'own keyword in the source',own)
    for m in sorted(set(defs(p,set()))):
        if m in B: n+=1; print(r,m,'budget line' if m in re.sub(r'(?m)^(?!// Inline-budget).*$','',t) else 'NO LINE',*['%s:%d %s'%x for x in B[m][:3]],sep=' | ')
print(sys.argv[1],'marks',n,'macros known',len(B),'control VECTOR_OVERFLOW_OUTOFLINE known','FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE' in B)
