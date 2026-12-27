"""patchcmp.py OLD.patch NEW.patch: file parts that are new, gone or changed (index lines ignored)"""
import re,sys
def rd(p):
    d={}
    for x in re.split(r'(?m)^(?=diff --git )',open(p,newline='',errors='replace').read()):
        if x: h=x.split('\n')[0].split(' b/')[-1].strip(); d[h]=re.sub(r'(?m)^(index .*|@@.*?@@.*)$','',x)
    return d
o,n=map(rd,sys.argv[1:3]); print('old',len(o),'new',len(n))
for h in sorted(set(o)|set(n)):
    if o.get(h)!=n.get(h): print('NEW' if h not in o else 'GONE' if h not in n else 'CHANGED',h.replace('rebuild/',''), '' if h not in o or h not in n else '%d -> %d lines'%(o[h].count('\n'),n[h].count('\n')))
