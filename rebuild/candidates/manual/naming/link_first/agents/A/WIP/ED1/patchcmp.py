import sys,re
def h(f):
    d={}; k=None
    for l in open(f,errors='surrogateescape'):
        if l.startswith(('--- ','+++ ')) and '/' in l: k=l.split('/',1)[1].strip(); d.setdefault(k,[]); continue
        if l.startswith(('diff','index','@@','\\')): continue
        if l[0] in '+-' and k: d[k].append(l)
    return d
a,b=h(sys.argv[1]),h(sys.argv[2]); print(len(a),len(b),[k for k in set(a)|set(b) if a.get(k)!=b.get(k)][:5])
