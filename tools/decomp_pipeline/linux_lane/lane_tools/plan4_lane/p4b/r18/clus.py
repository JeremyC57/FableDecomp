import re, collections, bisect, sys
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[int(kv['Address'],16)]=kv['Source']
fw=collections.defaultdict(set); sdc=collections.defaultdict(list)
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)>=7 and f[6]:
        m=f[0].split('\\')[-1]; fw[f[6]].add(m)
        if 'SetDynamicCast' in f[6]: sdc[m].append((int(f[1]),f[6]))
ks=sorted(ent)
def leaf(a):
    try: m=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[a],encoding='utf-8',errors='replace').read(),re.M); return m.group(1) if m else '-'
    except Exception: return '-'
L=[int(x,16) for x in open(sys.argv[1]).read().split()]
Ls=set(L); done=set(); 
def tn(s):
    m=re.search(r'CDefPointer@\$\$CBV(\w+?)@@@@QAEXABV',s); u=re.search(r'SetDynamicCast@\$\$CBV(\w+?)@@@',s); return (m.group(1) if m else s)+('' if u and u.group(1)=='CDefClassBase' else '<'+(u.group(1) if u else '?')+'>')
for a in L:
    if a in done: continue
    i=ks.index(a); j=i
    while j>0:
        j-=1; md=fw.get(leaf(ks[j]))
        if md and len(md)==1: lm=next(iter(md)); la=ks[j]; break
    k=i; cl=[]
    while k<len(ks)-1:
        if ks[k] in Ls: cl.append(ks[k]); done.add(ks[k])
        k+=1; md=fw.get(leaf(ks[k]))
        if md and len(md)==1: rm=next(iter(md)); ra=ks[k]; break
    names=[tn(n) for _,n in sorted(sdc[lm])]; rn=[tn(n) for _,n in sorted(sdc[rm])] if rm!=lm else []
    print('%x %s | rows %d: %s | %x %s'%(la,lm,len(cl),' '.join('%x'%c for c in cl),ra,rm))
    print('   L names %d: %s'%(len(names),' '.join(names))); print('   R names %d: %s'%(len(rn),' '.join(rn)))
    print('   EXACT' if len(names)+len(rn)==len(cl) else '   count %d+%d vs %d'%(len(names),len(rn),len(cl)))
