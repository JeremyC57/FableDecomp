"""flagcheck.py K.. : rows of prepared kits whose source `// Flags:` line (what try_hw compiles with) is not the catalog's CompilerFlags"""
import re,glob,os,sys
B='LANEROOT/p9_b7/'; ps=open(os.environ['W']+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in k: C[k['Address'].lower()]=k.get('CompilerFlags','')
for k in sys.argv[1:]:
    fl=dict(l.split('\t')[:2] for l in open(B+k+'/flags.tsv').read().split('\n') if l) if os.path.exists(B+k+'/flags.tsv') else {}
    for p in sorted(glob.glob(B+k+'/p/????????.cpp')):
        a=os.path.basename(p)[:8]; m=re.search(r'^// Flags:\s*(.*)$',open(p,errors='replace').read(),re.M); s=(m[1] if m else '').strip(); c=fl.get(a,C.get(a,'?'))
        base={'/O2','/Oy','/W3','/nologo','/c'}
        if set(c.split())-base!=set(s.split())-base: print(k,a,'catalog',repr(c),'source',repr(s))
