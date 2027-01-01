"""readd.py : min/all14.cpp lacks one line of min/clean.cpp that 005af64e needs; tries each dropped line alone"""
import sys,os,re
K=os.environ['L']+'/kit_C_TRADE_1/'; sys.path.insert(0,K)
from ev import ev
t=open(K+'min/all14.cpp',encoding='latin1').read(); c=open(K+'min/clean.cpp',encoding='latin1').read()
hc=c[:c.index('// 005a04f7')].split('\n'); ht=t[:t.index('// 005a04f7')].split('\n'); body=t[t.index('// 005a04f7'):]; have=set(ht)
drop=[l for l in hc if l.strip() and l not in have and not l.startswith('//') and re.match(r'#(define|include|pragma)|using|typedef|extern|class|struct',l)]; print(len(drop),'dropped lines',flush=True)
for l in drop:
    # goes in before the next line that both have
    i=hc.index(l); n=next(x for x in hc[i:] if x in have and x.strip()); k=ht.index(n); r=ev('\n'.join(ht[:k]+[l]+ht[k:])+'\n'+body,'ra')
    if not r: print('RIGHT with',l,flush=True)
print('done')
