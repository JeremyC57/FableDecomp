"""ifs.py FILE LINE : the #if stack around a line"""
import sys,re
s=[]
for i,l in enumerate(open(sys.argv[1],errors='replace'),1):
    if i==int(sys.argv[2]): break
    m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
    if not m: continue
    if m[1].startswith('if'): s.append(m[1]+m[2][:110])
    elif m[1]=='endif': s.pop()
    else: s[-1]+=' /'+m[1]+m[2][:80]
print('\n'.join(s))
