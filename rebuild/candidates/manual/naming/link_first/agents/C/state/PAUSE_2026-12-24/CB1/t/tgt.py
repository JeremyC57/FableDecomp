# tgt.py ROW...: objects L/v12/ha/ROW.n.obj (from handauto.py): every reference of the own function whose name is bound, against the address in Fable.exe
from lib import *
from neqx import read
t,u=bind(); n=b=0
for a in sys.argv[1:]:
    o=L+'/v12/ha/%s.n.obj'%a; lf=re.search(r'^// Leaf:\s*(\S+)',open(src(a),errors='replace').read(),re.M)[1]; S,Y=read(o)
    y=([y for y in Y if y[0]==lf and y[2]>0] or [y for y in Y if y[2]>0 and lf in y[0] and S[y[2]][0].startswith('.text')])[0]
    for k,sn,ty in S[y[2]][2]:
        k-=y[1]
        if k<0: continue
        v=dw(int(a,16)+k); v=(v+int(a,16)+k+4)&0xffffffff if ty==20 else v; n+=1
        if sn not in t: print(a,'unbound','%08x'%v,sn[:150])
        elif '%08x'%v not in t[sn]: b+=1; print(a,'BAD','%08x'%v,sn[:150],sorted(t[sn])[:3])
print(n,'references',b,'BAD')
