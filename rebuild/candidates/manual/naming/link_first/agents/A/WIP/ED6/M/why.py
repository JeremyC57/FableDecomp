import sys; src=open('w/M/need2.py').read().split("TH={a:k")[0]; exec(src)
import difflib
for h in ('stlport/fable_containers.h','engine/CArray.h','engine/CodaEnvironment.h','engine/C3DVector.h','stlport/fable_map.h'):
    h='rebuild/include/'+h; a=G('show','4390cc42b0:'+h); b=tx(h).decode('latin1'); N=CN(strip(a))^CN(strip(b)); print('=====',h,len(N),'switches')
    try: x,y=cut(a,N),cut(b,N)
    except (ValueError,AssertionError) as e: print('not read',e); continue
    for l in list(difflib.unified_diff(x,y,n=0,lineterm=''))[2:16]: print('  ',l[:200])
