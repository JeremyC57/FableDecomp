import os,sys,re
sys.argv=['x']; D=os.environ['L']+'/v12/tb/'
src=open(D+'info.py').read(); exec(src[:src.index("INC=H+")])
t=open(D+'who.txt').read().splitlines()
for i in range(0,len(t),3):
    va,nm=t[i].split()[:2]; nm=nm.split('|')[-1]; r=[x for x in t[i+2].split(':',1)[1].split()[1:] if len(x)==8]
    out=[]
    for a in r[:4]:
        o=O+a+'.h.obj'
        if os.path.exists(o): out.append(a+':'+str([v for n,v in tabs(o) if n.split('@@')[0] in t[i]][:2]))
    if r: print(va,nm,'exe',nslots(int(va,16)),' '.join(out))
