import sys,os,re,difflib
K=os.environ['L']+'/kit_C_TRADE_1/'; sys.path.insert(0,K)
from ev import ev
f=open(K+'min/final.cpp',encoding='latin1').read(); c=open(K+'min/clean.cpp',encoding='latin1').read()
B=lambda t:(t.index('namespace {\nCCharString'),t.index('}',t.index('namespace {\nCCharString')))
a,b=B(f); x,y=B(c)
t=f[:a]+c[x:y]+f[b:]; open(K+'min/all14.cpp','w',encoding='latin1').write(t); print('final+14',ev(t,'all14a'),flush=True)
s=open(K+'st/rebuild/src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp',encoding='latin1').read()
n=re.sub(r'(?m)^//.*\n','',s); print('unit without comments',ev(n,'u2'),flush=True)
g=lambda t:[re.sub(r'\s*//.*','',l).rstrip() for l in t.split('\n') if re.sub(r'\s*//.*','',l).strip()]
for l in difflib.unified_diff(g(t),g(s),lineterm='',n=0): print(l[:160])
