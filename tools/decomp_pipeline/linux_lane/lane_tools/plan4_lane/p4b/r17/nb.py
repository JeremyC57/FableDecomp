import re, collections, bisect, sys
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[int(kv['Address'],16)]=kv['Source']
fw=collections.defaultdict(set)
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)>=7 and f[6]: fw[f[6]].add(f[0].split('\\')[-1])
ks=sorted(ent)
def leaf(a):
    try: m=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[a],encoding='utf-8',errors='replace').read(),re.M); return m.group(1) if m else '-'
    except Exception: return '-'
for a in [int(x,16) for x in sys.argv[1:]]:
    i=bisect.bisect_left(ks,a); out=[]
    for k in ks[max(0,i-12):i+13]:
        lf=leaf(k); md=fw.get(lf)
        out.append('%s%x %s %s'%('*' if k==a else ' ',k,lf[:70],(','.join(sorted(md)) if md and len(md)<=3 else ('many' if md else ''))))
    print('\n'.join(out)); print()
