"""cfill.py : addresses in w2's catalog whose landed source has no entry in census/cache"""
import os,re,hashlib
B='/opt/fable_lane/p9_b4/'; C=set(os.listdir(B+'census/cache')); o=[]
ps=open(B+'w2/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b)); a=kv.get('Address','').lower(); s=kv.get('Source')
    if not s: continue
    p=B+'w2/rebuild/src/compiled/'+s.replace('\\','/')
    if not os.path.exists(p): continue
    h=hashlib.sha1(open(p,'rb').read()).hexdigest()
    if f'{a}.{h}.tsv' not in C: o.append(a)
open(B+'census/addrs.txt','w').write('\n'.join(o)+'\n'); print(len(o))
