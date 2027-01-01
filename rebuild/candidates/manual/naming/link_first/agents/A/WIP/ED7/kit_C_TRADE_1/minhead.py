"""minhead.py : takes away every line of the unit's head that changes nothing"""
import time,re; from ev import *
import sys
t=open(KD+(sys.argv[2] if len(sys.argv)>2 else 'base.cpp'),encoding='latin1').read(); i=t.index('// 005a04f7'); H,BODY=t[:i],t[i:]
L_=[l for l in H.split('\n')]; units=[]; j=0
while j<len(L_):                         # a unit = one define or include, or one #ifdef .. #endif block, or a whole specialisation
    l=L_[j]
    if re.match(r'#if',l):
        d=0; k=j
        while True:
            d+=bool(re.match(r'#if',L_[k]))-bool(re.match(r'#endif',L_[k])); k+=1
            if d==0: break
    elif l.startswith('namespace std {') or l.startswith('template'):
        k=j
        while not L_[k].startswith('}'): k+=1
        k+=1
    else: k=j+1
    units.append('\n'.join(L_[j:k])); j=k
units=[u for u in units if u.strip() and not u.startswith('// ')]; base=ev('\n'.join(units)+'\n'+BODY); print('units',len(units),'base faults',base,flush=True)
B0=set(base); n=0
def ok(u):
    global n; n+=1; r=ev('\n'.join(u)+'\n'+BODY); return set(r)<=B0
def reduce(u,lo,hi):                     # tries to drop u[lo:hi]; returns the units kept in that range
    if ok(u[:lo]+u[hi:]): return []
    if hi-lo==1: return u[lo:hi]
    m=(lo+hi)//2; right=reduce(u,m,hi); u2=u[:m]+right+u[hi:]; left=reduce(u2,lo,m); return left+right
k=min(int(sys.argv[1]),len(units)) if len(sys.argv)>1 else len(units); keep=units
while k>0:                               # from the end, in blocks of 8
    lo=max(0,k-8); r=reduce(keep,lo,k); keep=keep[:lo]+r+keep[k:]; k=lo; print(time.strftime('%T'),'at',lo,'kept',len(keep),'compiles',n,flush=True); open(KD+'min/kept.cpp','w',encoding='latin1').write('\n'.join(keep)+'\n'+BODY)
print('final',ev('\n'.join(keep)+'\n'+BODY,'final'),len(keep))
