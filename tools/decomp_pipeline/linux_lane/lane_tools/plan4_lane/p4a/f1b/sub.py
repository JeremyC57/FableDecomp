import sys
def sub(fn, old, new, cnt=1):
    s=open(fn).read(); assert s.count(old)==cnt, (fn, old[:80], s.count(old)); open(fn,'w').write(s.replace(old,new))
