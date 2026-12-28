from cin2 import *
import itertools
def P(n): 
    s='CIsThingAlive'
    for i in range(n-1): s='CPredicate_And<%s, CIsThingAlive>'%s
    return s
def XI(n): return 'template %s::CPredicate_And(const %s&, const CIsThingAlive&);\n'%(P(n),P(n-1))
def KI(n): return 'template CPredicateBase* %s::Clone() const;\n'%P(n)
def v(refs='DB',xs=(),ks=(),ct=1,cl=0,da=1,top=0,spec=()):
    t=cd('first' if refs.find('D')<refs.find('C') else 'last',ct=ct,cl=cl,da=da,walker=1)
    # drop references that are not asked for
    ls=t.split('\n'); R_=[l for l in ls if 'GetCinemaManAllocator()' in l][0],[l for l in ls if 'GetBanditWalkerAllocator()' in l][0],[l for l in ls if 'GetDragonGateAllocator()' in l][0]
    for l in R_: ls.remove(l)
    i=[k for k,l in enumerate(ls) if l.startswith('CinemaAllocator Get')]; assert not i
    i=[k for k,l in enumerate(ls) if l.startswith('typedef CCountedPointer') and 'CinemaAllocator' in l][0]+1
    M={'C':R_[0],'B':R_[1],'D':R_[2]}; ls[i:i]=[M[c] for c in refs]; t='\n'.join(ls)
    s=''.join('template <> inline %s::CPredicate_And(const %s& first, const CIsThingAlive& second) : Predicate1(first), Predicate2(second) { }\n'%(P(n),P(n-1)) for n in spec)
    if s: t=one(t,'#define FABLE_RETAIL_PHASE1_ARCHER_PASS26\n','namespace NScript {\n'+s+'}\n#define FABLE_RETAIL_PHASE1_ARCHER_PASS26\n')
    e=''.join(XI(n) for n in xs)+''.join(KI(n) for n in ks)
    return t+('\nnamespace NScript {\n'+e+'}\n' if e else '')
if __name__=='__main__':
    V={}
    for r in('DB','BD'):
        V[r+'_noct']=v(r,ct=0); V[r+'_x4']=v(r,xs=(4,)); V[r+'_x456']=v(r,xs=(4,5,6)); V[r+'_x6']=v(r,xs=(6,)); V[r+'_ct']=v(r)
    for r in('DBC','BDC','CDB'):
        V[r+'_noct']=v(r,ct=0); V[r+'_s4']=v(r,ct=0,spec=(4,)); V[r+'_s5']=v(r,ct=0,spec=(5,)); V[r+'_s6']=v(r,ct=0,spec=(6,)); V[r+'_s456']=v(r,ct=0,spec=(4,5,6))
    crep([(n,t,F0) for n,t in V.items()])
