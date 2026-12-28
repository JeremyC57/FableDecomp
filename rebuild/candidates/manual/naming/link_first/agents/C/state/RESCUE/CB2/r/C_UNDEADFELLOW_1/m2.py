from meas import *
d='namespace NScript { class CPersonalScript_EmptyScript; }'
V=[('base',make(),F),('AN out',make(an=0),F),('ctor out',make(ct=0),F),('ctor out, no sep',make(ct=0,sep=''),F),('sep none (normal reset)',make(sep=P(D(''))),F),('sep no depth1',make(sep=d+'\n'+P(D(''))),F),('sep depth0 kept',make(sep=P(D(0))+d+'\n'+P(D(''))),F),('sep depth2',make(sep=SEP(d,2)),F),
('ret1 out',make(r=(0,1,1)),F),('ret2 out',make(r=(1,0,1)),F),('ret3 plain',make(r=(1,1,0)),F),('ret3 gone',make(r3=0),F),('ret1+2 out',make(r=(0,0,1)),F),('all ret out',make(r=(0,0,0),r3=0),F),
('no optimize g',make(g=0),F),('no /d2vol8',make(),F[:4]),('d2vol6',make(),F[:4]+['/d2vol6']),('plain O2',make(g=0),F[:3])]
import re
for s in re.findall(r'(?m)^#define FABLE_RETAIL_(\S+)$',T): V.append(('-'+s,make(off=(s,)),F))
meas(V)
