"""modcheck.py ROWFILE RENFILE : catalog Module of each row when it holds an address or a placeholder (the tracker calls such a row catalog_standin once its name is a PDB name)"""
import re,sys
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); M={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in k: M[k['Address'].lower()]=k.get('Module','?')
ren=dict(l.strip().split('=',1) for l in open(sys.argv[2]) if '=' in l)
for a in open(sys.argv[1]).read().split():
    m=M.get(a,'?')
    if re.search(r'00[0-9a-f]{6}|^_|^\?|Unknown|Multi|Override',m): print(a,m,ren.get(a,'(name kept)')[:110])
