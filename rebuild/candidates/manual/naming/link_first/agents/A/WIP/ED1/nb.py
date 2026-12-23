"""nb.py N ADDR... : N landed neighbours before and after each address: self (or Leaf) name, and the FableWin object + index and Ego_r object + index of that name"""
import sys,re,glob,csv,collections
n=int(sys.argv[1]); SS={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SS[q[0]]=q[1]
src={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp') if re.search('_[0-9a-f]{8}.cpp$',f)}
ob={}
for tag,p in (('FW','ghidra_out/fablewin_obj_functions.tsv'),('ER','ghidra_out/egor_obj_functions.tsv')):
    d=collections.defaultdict(list)
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6 and q[6]: d[q[6]].append(q[0].split('\\')[-1]+':'+q[1])
    ob[tag]=d
K=sorted(src)
import bisect
for a in sys.argv[2:]:
    i=bisect.bisect_left(K,a); print('##',a)
    for k in K[max(0,i-n):i+n+1]:
        s=SS.get(k)
        if not s:
            m=re.search(r'// Leaf: (\S+)',open(src[k],errors='replace').read()); s='(leaf) '+(m[1] if m else '?')
        key=s.replace('(leaf) ','')
        print(' *' if k==a else '  ',k,s[:120],'|',src[k].split('/')[-1][:-13][:50],'| FW',ob['FW'].get(key,[])[:2],'ER',ob['ER'].get(key,[])[:2])
