"""lk.py ROWS : wanted lines, stage text, and flags"""
import sys
from rel import *
T=collections.defaultdict(list)
for x,a,o,w in pickle.load(open('todo.pkl','rb')): T[a].append((x,o,w))
L=sys.argv[1:]; dem.load([o for a in L for _,o,_ in T[a]]+[w for a in L for _,_,w in T[a]])
import re
for a in L:
    p='w/C_ONE_02/'+src(a); t=text(p); h=text(W+src(a)); print('#####',a,src(a)[21:],'STAGE=HEAD' if t==h else '',ent[a].get('CompilerFlags'))
    for x,o,w in T[a]: print('  %s %s\n   now  %s\n   want %s'%('OWN' if x==a else 'call',x,dem.dem(o),dem.dem(w)))
    t=re.sub(r'(?m)^//(?! Leaf).*\n','',t.replace('\r','')); t=re.sub(r'(?m)[ \t]+//.*$','',t); print(re.sub(r'\n\n+','\n',t).strip())
