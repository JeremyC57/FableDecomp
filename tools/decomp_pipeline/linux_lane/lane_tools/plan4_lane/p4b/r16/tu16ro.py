# tu14.py ADDRFILE : each address -> FableWin object by bracketing agree_pdb anchors (nf426 tu.py method), and that module's
# counted-pointer procs (CIVCountedPointer / CCountedPointer / CIntelligentPointer) with their ordinals
import json, collections, sys, bisect, re
R='/home/user/FableDecomp'
r=json.load(open('/tmp/claude-0/s/998039617953/scratchpad/p4b/r14/rec.json'))
fw=collections.defaultdict(set); mods=collections.defaultdict(list)
for l in open(R+'/ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    if l.startswith('#'): continue
    f=l.rstrip('\n').split('\t')
    if len(f)<7: continue
    mods[f[0]].append((int(f[1]),f[5],f[6]))
    if f[6]: fw[f[6]].add(f[0])
anch={}
for k,e in r.items():
    if e['status']=='agree_pdb' and e['pdb_spelling'] and len(fw.get(e['pdb_spelling'],()))==1:
        anch[int(k,16)]=next(iter(fw[e['pdb_spelling']]))
ks=sorted(anch)
pat=re.compile(sys.argv[2] if len(sys.argv)>2 else r'(CIVCountedPointer|CCountedPointer|CIntelligentPointer)<')
for a in [l.split()[0] for l in open(sys.argv[1]) if l.strip()]:
    x=int(a,16); i=bisect.bisect_left(ks,x)
    lo=ks[i-1] if i>0 else None; hi=ks[i] if i<len(ks) and ks[i]!=x else (ks[i+1] if i+1<len(ks) else None)
    olo=anch.get(lo); ohi=anch.get(hi)
    tu=olo if olo==ohi else '?'
    procs=[n for _,n,_ in sorted(mods.get(tu,[])) if pat.search(n)] if tu!='?' else []
    print('%s\t%s\t%s|%s\t%s' % (a, tu.split('\\')[-1] if tu!='?' else '?', (olo or '-').split('\\')[-1], (ohi or '-').split('\\')[-1], ' ; '.join(procs)))
