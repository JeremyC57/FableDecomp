"""mkrows.py: the rows on a shared header -> src/ADDR.cpp with the one new line in front of the include of the class's header"""
import os,re,subprocess
W=os.environ['W']; D=os.environ['L']+'/v12/ui/'; os.makedirs(D+'src',exist_ok=True)
LOC='005424b0 0054f6e0 005483c0 00550010 00550020 0055c510 0055c650 0055c8d0 006301a0 0064cc11 0065431d 00656795'.split()
out=[]
for a in open(D+'rows.lst').read().split():
    if a in LOC: continue
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*%s.cpp'%a],cwd=W,capture_output=True,text=True).stdout.strip(); b=open(W+'/'+f,'rb').read().decode('latin-1'); nl='\r\n' if '\r\n' in b else '\n'
    c=re.search(r'NUISystem(C\w+?)_',f)[1]; h={'CDraggable':'CScrollBar'}.get(c,c); inc='#include "engine/NUISystem_%s.h"'%h; assert b.count(inc)==1,(a,inc)
    b=b.replace(inc,'#define FABLE_RETAIL_%s_OVERRIDES%s%s'%(h.upper(),nl,inc)); open(D+'src/%s.cpp'%a,'wb').write(b.encode('latin-1')); fl=re.search(r'// Flags: *(.*)',b); out.append((a,c,f,fl[1].strip() if fl else ''))
open(D+'rows.tsv','w').write(''.join('\t'.join(x)+'\n' for x in out)); print(len(out),sorted({x[3] for x in out}))
