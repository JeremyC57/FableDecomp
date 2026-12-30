"""hdrobj.py ROWS NEWINC : landed rows compiled with HEAD's headers and with the kit's header tree; both objects compared (sections, relocations, symbols)"""
import sys
from base import *
import prove
rows=open(sys.argv[1]).read().split(); J={a:W+prove.src(a) for a in rows}; new=os.path.abspath(sys.argv[2])
A=prove.compile_all(J,[W+'rebuild/include'],'ha'); print('head done',flush=True); B_=prove.compile_all(J,[new],'hb'); c=collections.Counter()
for a in rows:
    x,y=A[a],B_[a]; r='no object: '+(x['err'] or y['err'])[:160] if x['secs'] is None or y['secs'] is None else 'same' if x['secs']==y['secs'] else 'DIFFERENT'
    c[r[:9]]+=1
    if r!='same': print(a,r)
print('HDROBJ',len(rows),dict(c))
