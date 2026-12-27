"""ed.py: ed(header, (old, new)...): exact replacements in o2/inc/engine/HEADER, taken from HEAD first when it is not there yet"""
import os,shutil
D=os.environ['L']+'/v12/xcure/inc/engine/'; H=os.environ['W']+'/rebuild/include/engine/'
def ed(f,*p):
    if not os.path.exists(D+f): shutil.copy(H+f,D+f)
    t=open(D+f,newline='').read()
    for a,b in p:
        assert t.count(a)==1,(f,a[:80],t.count(a)); t=t.replace(a,b)
    open(D+f,'w',newline='').write(t)
