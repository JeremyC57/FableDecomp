e=open('engine.py').read()
i=e.index('def lack(x):');j=e.index('LEAF=re.compile',i)
e=e[:i]+'''def lack(x):
    """#include lines that find nothing: cl waits without end for them"""
    o=[]
    for h in re.findall(r'^[ \\t]*#[ \\t]*include[ \\t]+"([^"]+)"',x,re.M):
        if h in _ok:continue
        p=INC+h if '..' not in h else Q.WT+h[3:] if h.startswith('../src/compiled/') else None
        if p and os.path.exists(p):_ok.add(h)
        elif not (h.startswith('../src/compiled/') and os.path.exists(BD+h[3:])):o.append(h)
    return o
'''+e[j:]
open('engine.py','w').write(e)
