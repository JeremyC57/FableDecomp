import os,re; T=os.environ['T']+'/'; from trial import run
t=open(T+'g4.cpp').read(); inc=re.findall(r'#include "engine/[^\n]*\n',t); i0=t.index(inc[0]); b=t
for x in inc: b=b.replace(x,'',1)
for n,x in enumerate(inc):
    r=[y for y in inc if y!=x]
    for w,p in (('top',r[:1]+[x]+r[1:] if n else None),('end',r+[x])):
        if p and p!=inc: run('rot_%d%s'%(n,w),b[:i0]+''.join(p)+b[i0:]); [os.path.exists(T+'rot_%d%s'%(n,w)+e) and os.remove(T+'rot_%d%s'%(n,w)+e) for e in('.obj',)]
