# anonleaf.py PATCH HASH : a context line "// Leaf: ..?A0x<other>@.." of a row that keeps its name takes Fable.exe's hash (EXTRA_RULES: never a tree-specific hash)
import re,sys
p,h=sys.argv[1:]; o=[]; n=0; bad=0
for l in open(p,errors='surrogateescape'):
    if re.match(r'[ +]// Leaf: ',l) and '?A0x' in l:
        w=re.sub(r'\?A0x[0-9a-f]{8}','?A0x'+h,l)
        if w!=l:
            n+=1
            if l[0]==' ': o+=['-'+l[1:],'+'+w[1:]]; continue
            l=w
    o.append(l)
open(p,'w',errors='surrogateescape').writelines(o); print('ANONLEAF',n)
