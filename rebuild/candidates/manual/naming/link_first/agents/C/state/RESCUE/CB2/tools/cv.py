"""cv.py KIT [-v] : rows whose reader text gains a cast view: an added line with ((X*)obj)->X::Member( or *(X*)&obj; compares the count with the removed lines"""
import sys,re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; K=sys.argv[1]; R=L+K+'/'
P=open(R+'patch',errors='replace').read(); own=set(x[:8] for x in os.listdir(R+'patches')) if os.path.isdir(R+'patches') else set(); out=set(open(R+'out.txt').read().split()) if os.path.exists(R+'out.txt') else set()
V=re.compile(r'\(\((?:const )?[\w:<>, ]+ ?[*&]\)|\*\((?:const )?[\w:<>, ]+ ?\*\)'); n=0
for b in re.split(r'(?m)^(?=diff --git )',P)[1:]:
    a=re.search(r'_([0-9a-f]{8})\.cpp',b).group(1)
    if a in own:
        b=open(R+'patches/'+a+'.patch',errors='replace').read()
    if a in out: continue
    s=lambda c:[l for l in b.split('\n') if l[:1]==c and l[:3]!=c*3 and not l[1:].lstrip().startswith('//')]
    A=[l for l in s('+') if V.search(l)]; D=[l for l in s('-') if V.search(l)]
    na=sum(len(V.findall(l)) for l in A); nd=sum(len(V.findall(l)) for l in D)
    if na>nd: n+=1; print(a,'casts',nd,'->',na); '-v' in sys.argv and print('\n'.join('    '+l[:170] for l in A[:4]))
print('CV',K,'rows that gain casts',n)
