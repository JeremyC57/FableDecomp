"""cat.py: catalog (build_candidates.ps1) -> tmp/cat.json : address -> Source, CompilerFlags, Compiler, Module; include rows are resolved (`#include "../x.cpp"`)"""
import re,json,os
S=os.environ['S'];W=S+'/wt_research';D=S+'/research/C6'
ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in kv: ent[kv['Address'].lower()]={k:kv.get(k,'') for k in('Source','CompilerFlags','Compiler','Module')}
json.dump(ent,open(D+'/tmp/cat.json','w')); print(len(ent))
