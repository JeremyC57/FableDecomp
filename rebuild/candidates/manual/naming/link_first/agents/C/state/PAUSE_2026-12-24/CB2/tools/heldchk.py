"""heldchk.py KIT_OR_PATCH...: files that a kit (FILES.tsv) or patch shares with a kit held at A or here ($L/held.txt: KIT<tab>FILES.tsv), and rows named in both"""
import sys,os,re
L=os.environ['L']; H={}
for l in open(L+'/held.txt'):
    k,f=l.rstrip('\n').split('\t'); H[k]={x.split('\t')[0] for x in open(f) if '\t' in x and not x.startswith(('path','staged_path'))}
rec=lambda p: p.startswith('rebuild/oracles') or 'build_candidates' in p or p.startswith('ghidra_out')
for a in sys.argv[1:]:
    p=a if os.path.exists(a) else os.environ['KITS']+'/%s/FILES.tsv'%a; t=open(p).read()
    F=set(re.findall(r'(?m)^diff --git a/(\S+)',t)) or {x.split('\t')[0] for x in t.split('\n') if '\t' in x and not x.startswith(('path','staged_path'))}
    hit=[(k,f) for k in H for f in sorted(F&H[k]) if k!=a]
    print(os.path.basename(a),len(F),'files; shared:',[(k,f) for k,f in hit if not rec(f)] or 'none','; record files:',sorted({k for k,f in hit if rec(f)}))
