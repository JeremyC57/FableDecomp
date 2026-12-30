#!/bin/bash
# eqtree.sh KIT TREE : preprocessed text (with line numbers of the asserts) of every landed row that reads a header of the built kit, TREE's headers against TREE's + the stage's. Last line EQTREE KIT rows N differ M; the differing rows that are rows of the kit are named as such
S0=SCRATCH; K=$1; T=$2; NR=$S0/codex_review/kits/$K; D=$S0/swarm/eqt/$K; mkdir -p $D/S; rm -rf $D/inc; cp -r $T/rebuild/include $D/inc; cp -r $NR/stage/rebuild/include/. $D/inc/
cd $S0/swarm/names1; W=$T/ python3 -B - "$NR/stage/rebuild/include" $D/readers.txt <<'P'
import sys,re,os,glob
H,O=sys.argv[1:]; W=os.environ['W']; I=W+'rebuild/include/'; F={os.path.relpath(p,I) for p in glob.glob(I+'**/*',recursive=True) if os.path.isfile(p)}
inc=re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]',re.M); new={os.path.relpath(p,H) for p in glob.glob(H+'/**/*.h',recursive=True)}; e={}
def rd(p): return open(p,encoding='latin1').read()
def E(p):                                                                     # full path of a file -> full paths it includes
    if p not in e:
        r=[]
        for q in inc.findall(rd(p)):
            for b in (os.path.dirname(p),I): 
                x=os.path.normpath(b+'/'+q)
                if os.path.isfile(x): r.append(x); break
        e[p]=r
    return e[p]
bad={os.path.normpath(I+n) for n in new}; ent=re.findall(r"\[pscustomobject\]@\{(.*?)\n\s*\}",rd(W+'rebuild/build_candidates.ps1'),re.S); out=[]
def hit(p):
    s={p}; t=[p]
    while t:
        for q in E(t.pop()):
            if q in bad: return True
            if q not in s: s.add(q); t.append(q)
    return False
c={}
for b in ent:
    d=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' not in d or 'Source' not in d: continue
    for p in [W+'rebuild/src/compiled/'+d['Source']]+([W+'rebuild/tests/'+d['TestSource']] if d.get('TestSource') else []):
        p=os.path.normpath(p.replace('\\','/'))
        if os.path.isfile(p) and hit(p): out.append(d['Address'].lower()); break
open(O,'w').write('\n'.join(sorted(set(out)))+'\n'); print('readers',len(set(out)),'of',len(new),'headers')
P
cd $T; S=$D/S nice -n 5 taskset -c 0-2 python3 -B tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py rebuild/include $D/inc $D/equiv.tsv $D/readers.txt | tail -2
n=$(wc -l < $D/readers.txt); echo "EQTREE $K rows $n differ $(tail -n +1 $D/equiv.tsv | grep -cP '^[0-9a-f]{8}\t')"; cut -f1 $D/equiv.tsv | grep -xE '[0-9a-f]{8}' | while read a; do grep -qx $a $NR/rows.txt && echo "$a kit row" || echo "$a OUTSIDE"; done | head; rm -rf $D/inc
