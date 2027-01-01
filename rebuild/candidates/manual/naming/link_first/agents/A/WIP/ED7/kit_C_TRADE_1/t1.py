from ev import *
c=open(KD+'min/clean.cpp',encoding='latin1').read(); f=open(KD+'min/final.cpp',encoding='latin1').read(); b=open(KD+'base.cpp',encoding='latin1').read(); u=open(KD+'st/rebuild/src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp',encoding='utf8').read()
i=u.index('namespace {\nCCharString'); SD=u[i:u.index('\n}\n',i)+3]
def ds(s): a=s.index('namespace { extern CCharString'); return s[:a]+SD+s[s.index('\n',a)+1:]
for n,x in () and(('clean',c),('clean+str',ds(c)),('final+str',ds(f)),('base+str',ds(b)),('final+str last',None)):
    if x: print(n,ev(x,'q'),flush=True)
open(KD+'min/str0.cpp','w',encoding='latin1').write(ds(b))
