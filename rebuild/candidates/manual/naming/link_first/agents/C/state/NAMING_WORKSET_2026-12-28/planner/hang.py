from engine import *
for a in ARGV[1:]:
    t0=time.time();x=Q.rd(ORD+'ready/'+SXF[a]).replace('\r\n','\n');print(a,msg(a,x,flags(a)),round(time.time()-t0,1))
