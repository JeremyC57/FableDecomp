#!/usr/bin/env python3
# mk_landed.py <outprefix> <addr>... : recheck payload + oracle for LANDED rows from HEAD files (no git), as mk_recheck_payload.py does.
import re,json,sys
out=sys.argv[1]; addrs=[a.lower() for a in sys.argv[2:]]
R='/home/user/FableDecomp/'
bc=open(R+'rebuild/build_candidates.ps1',encoding='utf-8').read()
ent={}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}",bc,re.S):
    b=m.group(1); a=re.search(r"Address = '([0-9a-fA-F]{8})'",b)
    if not a: continue
    if a.group(1).lower() in addrs: ent[a.group(1).lower()]=dict(re.findall(r"(\w+) = '([^']*)'",b))
cat={}
for l in open(R+'rebuild/oracles/auto-re-candidates.tsv'):
    s=l.split('\t',1)
    if s[0].lower() in addrs: cat[s[0].lower()]=l if l.endswith('\n') else l+'\n'
base={'/O2','/Oy','/W3'}; rows=[]; miss=[]
for a in addrs:
    d=ent.get(a)
    if not d or a not in cat: miss.append(a); continue
    s=open(R+'rebuild/src/compiled/'+d['Source'],encoding='utf-8',errors='surrogateescape').read()
    leaf=[l[9:] for l in s.split('\n') if l.startswith('// Leaf: ')]
    r={"address":a,"module":d.get('Module','m'),"name":cat[a].split('\t')[1],"source_cpp":s,"test_cpp":open(R+'rebuild/tests/'+d['TestSource'],encoding='utf-8',errors='surrogateescape').read(),"pass_pattern":d.get('PassPattern',a+'_TEST PASS'),"leaf":leaf[0].strip() if leaf else ""}
    fl=[t for t in d.get('CompilerFlags','').split() if t not in base]
    if fl: r["flags"]=fl
    rows.append(r)
json.dump({"result":{"authored":rows}},open(out+'_payload.json','w'))
open(out+'_oracle.tsv','w').write('address\tname\tlength\tbytes\n'+''.join(cat[r['address']] for r in rows))
print('rows',len(rows),'missing',miss)
