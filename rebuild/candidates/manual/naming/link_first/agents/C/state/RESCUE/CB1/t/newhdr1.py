# newhdr1.py KIT TRIALFOLDER LST: newhdr.py (CB2) for my lane: rows of the kit (TRIALFOLDER/src/ROW.cpp, else HEAD) that define a class of their own for which the kit brings the first engine/ or libpk/ header
import os,re,sys,glob,subprocess
L=os.environ['L'];W=os.environ['W'];K,D,LST=sys.argv[1:4]; strip=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
new={}
for f in open(L+'/k/%s/newhdr.txt'%K).read().split()[1:]:
    for m in re.finditer(r'(?m)^\s*(?:class|struct)\s+(?:FABLE_\w+\s+|__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{',strip(open(D+'/inc/'+f,errors='replace').read())): new.setdefault(m[1],f)
print(K,'classes of the new headers:',len(new)); n=0
rows=set(open(LST).read().split())
for a in sorted(rows):
    p=D+'/src/%s.cpp'%a; ed=os.path.exists(p)
    if not ed: g=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); p=g[0] if g else None
    if not p: print(a,'no source'); continue
    t=strip(open(p,encoding='latin1').read())
    for m in re.finditer(r'(?m)^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(?:FABLE_\w+\s+|__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{',t):
        if m[1] in new: n+=1; print('NEW HEADER',a,'edited' if ed else 'unedited',m[1],new[m[1]])
print('NEW HEADER lines',n)
