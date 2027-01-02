"""why.py : the landed rows whose text after the preprocessor does not change with a class planted in the four changed headers : is any #include chain from the row's files to the header free of conditions?
An include counts as conditional when it stands in an #if / #ifdef / #ifndef block other than the include guard of its file. Prints the counts and the conditions in front of them."""
import os,re,collections; W=os.path.normpath(os.environ['W'])+'/rebuild/'; K=os.environ['L']+'/kit_C_NAMES2_1/'; M={}
def inc(p):
    if p in M: return M[p]
    M[p]=[]; d=os.path.dirname(p); st=[]; L=open(p,errors='replace').read().replace('\\\n',' ').split('\n')
    for i,l in enumerate(L):
        m=re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif|include)\b\s*(.*)',l)
        if not m: continue
        k,x=m[1],m[2].split('//')[0].strip()
        if k in('if','ifdef','ifndef'):
            g=k=='ifndef' and not st and re.match(r'\s*#\s*define\s+%s\b'%re.escape(x),L[i+1] if i+1<len(L) else ''); st.append(None if g else k+' '+x)
        elif k in('elif','else'): st[-1:]=[(st[-1] or '')+' / '+k+' '+x] if st else []
        elif k=='endif': st and st.pop()
        else:
            q=re.match(r'[<"]([^">]+)',x); c=' && '.join(s for s in st if s)
            if q:
                for f in (d+'/'+q[1],W+'include/'+q[1],W+'src/'+q[1],W+'tests/'+q[1]):
                    if os.path.isfile(f): M[p].append((os.path.normpath(f),c)); break
    return M[p]
T={os.path.normpath(W+'include/'+x) for x in('engine/CGraphicFrame.h','engine/CGraphicInfoFrame.h','engine/C2DVector.h','libpk/CRegionVisitors.h')}
def free(p,seen):   # an unconditional chain?
    if p in T: return True
    if p in seen: return False
    seen.add(p); return any(not c and free(f,seen) for f,c in inc(p))
CAT=open(W+'build_candidates.ps1',errors='replace').read(); F={}

for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}",CAT,re.S):
    d=dict(re.findall(r"(\w+) = '([^']*)'",m[1]))
    if 'Address' in d: F[d['Address'].lower()]=[os.path.normpath(W+x+d.get(y,'-')) for x,y in(('src/compiled/','Source'),('tests/','TestSource'))]
ctl={l.split('\t')[0] for l in open(K+'equiv_ctl.tsv') if re.match(r'[0-9a-f]{8}\t',l)}; R=open(K+'reach_rows.txt').read().split(); n=[a for a in R if a not in ctl]; fr=[a for a in n if any(os.path.isfile(p) and free(p,set()) for p in F.get(a,[]))]
print(len(R),'rows reach the header;',len(ctl),'change with the planted class;',len(n),'do not; of these',len(fr),'have a chain of includes without a condition',fr[:12]); print('of the rows that change,',sum(any(os.path.isfile(p) and free(p,set()) for p in F.get(a,[])) for a in ctl),'have such a chain'); print('rows without files read:',sum(a not in F for a in R))
C=collections.Counter()
for d,_,fs in os.walk(W+'include'):
    for f in fs:
        for g,c in inc(os.path.normpath(os.path.join(d,f))):
            if g in T: print('  %-45s %-28s %s'%(os.path.relpath(os.path.join(d,f),W+'include'),os.path.basename(g),c or 'no condition'))
