"""link.py: for every draft that another draft includes ("../src/compiled/...") a link src/compiled/<path> -> the draft"""
import os,re
U=os.environ['L']+'/v12/xcure/src/'
for f in os.listdir(U):
    if not f.endswith('.cpp'): continue
    for x in re.findall(r'(?m)^\s*#include "\.\./src/compiled/([^"]+_([0-9a-f]{8})\.cpp)"',open(U+f,encoding='latin-1').read()):
        d=U+x[1]+'.cpp'; p=U+'compiled/'+x[0]
        if os.path.exists(d) and not os.path.exists(p): os.makedirs(os.path.dirname(p),exist_ok=True); os.symlink(d,p)
