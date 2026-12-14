# mkpay.py <groupdir> : groupdir/units.tsv (addr<TAB>unit_dir abs) + groupdir/head/payload.json -> groupdir/new/payload.json, oracle.tsv
# Reads Codex text only. source = <unit>/<addr>.cpp, test = <unit>/<addr>_test.cpp (optional override: groupdir/ovr/<addr>.cpp, <addr>_test.cpp)
import sys,json,os,re,shutil
G=sys.argv[1]; hp=json.load(open(G+'/head/payload.json')); by={e['address']:e for e in hp['result']['authored']}
os.makedirs(G+'/new',exist_ok=True); out=[]
BASE=["/O2","/Oy","/W3"]
def rd(p): return open(p,encoding='utf-8',errors='strict').read()
for l in open(G+'/units.tsv').read().splitlines():
    if not l.strip() or l.startswith('#'): continue
    a,u=l.split('\t')[:2]; e=dict(by[a])
    s=G+f'/ovr/{a}.cpp'; s=s if os.path.exists(s) else f'{u}/{a}.cpp'
    t=G+f'/ovr/{a}_test.cpp'; t=t if os.path.exists(t) else f'{u}/{a}_test.cpp'
    src=rd(s); e['source_cpp']=src
    if os.path.exists(t) and not os.path.exists(G+f'/keeptest/{a}'):
        e['test_cpp']=rd(t)
        if e['pass_pattern'] not in e['test_cpp']:
            for cand in (f'{a}_TEST PASS', f'PASS_{a}', f'OK_{a}'):
                if cand in e['test_cpp']: e['pass_pattern']=cand; break
    m=re.search(r'^//\s*Leaf:\s*(\S+)',src,re.M)
    if m: e['leaf']=m.group(1)
    f=re.search(r'^//\s*Flags:\s*(.*)$',src,re.M)
    if f:
        fl=f.group(1).split(); extra=[x for x in fl if x not in BASE]
        if fl and any(re.match(r"/O[12sxtdgib]", x) for x in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
        if extra: e['flags']=extra
        else: e.pop('flags',None)
    out.append(e)
json.dump({'result':{'authored':out}},open(G+'/new/payload.json','w'))
shutil.copy(G+'/head/oracle.tsv',G+'/new/oracle.tsv'); print(len(out),'rows in new payload')
