t=open('gen7.py').read()
a="                t=addfwd(t,fwd([_u.get(R_,'') for _,_,R_,_ in ms],t))\n";assert a in t
t=t.replace(a,"                FD=fwd([_u.get(R_,'') for _,_,R_,_ in ms],t)\n")
b="['#include \"%s\"'%z for z in inc]+L[k:])";assert b in t
t=t.replace(b,"['#include \"%s\"'%z for z in inc]+FD+L[k:])");open('gen7.py','w').write(t)
