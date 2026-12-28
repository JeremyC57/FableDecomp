from meas import *
a,b,c='CLEVELSCRIPTBASE','CDEFSTRINGTABLE','DEF_CLASS_BASE'
V=[('three out',make(off=(a,b,c)),F),('b c out',make(off=(b,c)),F),('a b',make(off=(a,b)),F)]
import re
t=make(off=(b,c))
for h in re.findall(r'(?m)^#include "([^"]+)"$',T): V.append(('-'+h,t.replace('#include "%s"\n'%h,'',1),F))
meas(V)
