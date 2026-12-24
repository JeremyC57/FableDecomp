# symt.py OBJ ROW SUBSTR: retail address behind each relocation of the row's own function whose symbol contains SUBSTR
import sys; from neqx import *
o,a,q=sys.argv[1:4]; S,Y=read(o); lf=selfs().get(a)
c=[y for y in Y if y[2]>0 and y[3] in(2,3) and S[y[2]][0].startswith('.text') and y[0][:1] in '?_@' ]; e=[y for y in c if y[0]==lf] or c[:1]
for y in (e if len(sys.argv)<5 else c):
    for k,sn,ty in S[y[2]][2]:
        if q in sn and k>=y[1]:
            v=dw(int(a,16)+k-y[1]); v=(v+int(a,16)+k-y[1]+4)&0xffffffff if ty==20 else v; print(a,y[0][:50],'+%x'%(k-y[1]),sn[:100],'%08x'%v)
