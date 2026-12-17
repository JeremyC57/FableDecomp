import sys
def ed(fn, pairs):
    s=open(fn).read()
    for a,b in pairs:
        assert s.count(a)==1,(fn,a,s.count(a)); s=s.replace(a,b)
    open(fn,'w').write(s)
