from tiers import *
for x in T:
    if x['tier']=='final' : continue
    print(x['t'],x['tier'],'dt',x['dt'],' '.join(a+k for a,k in callers(x['dt'])),'||',' ; '.join(s+'@'+w for s,w in BC.get(x['dt'],[]))[:420])
