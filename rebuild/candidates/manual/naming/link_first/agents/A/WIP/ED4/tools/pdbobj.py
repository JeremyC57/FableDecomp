"""pdbobj.py GROUP : for my open RS5 rows of a group: is the new name in FableWin / Ego_r / Ego_d (object), and the row's nearest landed neighbours' objects"""
import os,re,sys,subprocess,glob,bisect,collections
P=collections.defaultdict(list)
for n,p in (('FW','ghidra_out/fablewin_obj_functions.tsv'),('ER','ghidra_out/egor_obj_functions.tsv')):
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6: P[q[6]].append(n+':'+q[0].split('\\')[-1])
out=subprocess.run([sys.executable,os.environ['L']+'/tools/grp.py',sys.argv[1]],capture_output=True,text=True).stdout
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}; ks=sorted(k for k in SS if re.fullmatch('[0-9a-f]{8}',k))
import csv
full={}
for r in csv.DictReader(open(os.environ['S']+'/research/RS5/EDITS.tsv'),delimiter='\t',quoting=3): full.setdefault(r['file_or_row'][-12:-4],r['new'])
for l in out.splitlines():
    a=l.split('\t')[0]; n=full.get(a,''); i=bisect.bisect_left(ks,a); o=[]
    for j in list(range(i-1,i-12,-1))+list(range(i+1,i+12)):
        if 0<=j<len(ks):
            x=P.get(SS[ks[j]],[]); 
            if 0<len(x)<=2: o.append(x[0])
    print(a,n[:70],'|',P.get(n,['-'])[:4],'| near',collections.Counter(o).most_common(2))
