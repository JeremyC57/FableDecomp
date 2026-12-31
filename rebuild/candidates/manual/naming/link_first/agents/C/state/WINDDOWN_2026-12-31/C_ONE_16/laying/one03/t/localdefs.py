"""localdefs.py FOLDER...: every class / struct / union / enum that a draft row source defines itself (comments and strings cut); SHARED: engine/<name>.h exists (kt head tree or the draft's inc)"""
import os,re,sys,glob
L=os.environ['L']; H=glob.glob(L+'/v12/one03/kt/head_*')[0]+'/rebuild/include/'
for F in sys.argv[1:]:
    n=0
    for p in sorted(glob.glob(L+'/v12/%s/src/*.cpp'%F)):
        t=open(p,encoding='latin-1').read(); t=re.sub(r'/\*.*?\*/',lambda m:'\n'*m[0].count('\n'),re.sub(r'"(\\.|[^"\\\n])*"','""',re.sub(r'//[^\n]*','',t)),flags=re.S)
        for m in re.finditer(r'\b(class|struct|union|enum)\s+(?:__declspec\([^)]*\)\s*)?([\w:]+)\s*(?:<[^;{}()]*>\s*)?(?::[^;{}()]*)?\{',t):
            c=m[2].split('::')[-1]; hs=[h for h in (glob.glob(H+'engine/%s.h'%c)+glob.glob(H+'engine/*_%s.h'%c)+glob.glob(L+'/v12/%s/inc/engine/%s.h'%(F,c)))]; n+=1
            print(F,os.path.basename(p)[:8],t[:m.start()].count('\n')+1,m[1],m[2],'SHARED '+os.path.basename(hs[0]) if hs else 'no header')
    print('#',F,n,'definitions')
