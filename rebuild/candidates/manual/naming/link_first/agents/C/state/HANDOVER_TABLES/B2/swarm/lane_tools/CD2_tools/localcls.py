"""localcls.py KIT|DIR...: every class or struct with a body in a row source for which a header of wt_gen has a class of that name (HEAD's own text included), and comments that say HOLD"""
import os,re,sys,glob
S='SCRATCH/'; L=S+'lanes/CD2/'; H={}
for r,d,fs in os.walk(S+'lanes/CD2/tree/rebuild/include'):
    for f in fs:
        for m in re.finditer(r'^\s*(?:class|struct)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{',open(os.path.join(r,f),errors='replace').read(),re.M): H.setdefault(m[1],set()).add(f)
for k in sys.argv[1:]:
    n=0
    for p in sorted(glob.glob((k if os.path.isdir(k) else L+'in/'+k+'/src')+'/*.cpp')):
        t=open(p,errors='replace').read(); c=re.sub(r'//[^\n]*','',t); n+=1
        for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{()]*)?\{',c):
            if m[2] in H: print(os.path.basename(p)[:8],m[1],m[2],'<-',' '.join(sorted(H[m[2]],key=lambda f:(f!=m[2]+'.h',f))[:4]))
        for l in t.split('\n'):
            if re.search(r'\bHOLD\b|on hold',l): print(os.path.basename(p)[:8],'TEXT',l.strip()[:160])
    print('==',k,n,'sources read')
