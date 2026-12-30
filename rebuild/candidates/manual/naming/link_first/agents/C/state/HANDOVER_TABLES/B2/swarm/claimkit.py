# claimkit.py KIT: rows of the built kit (else of the input) whose LAST line in COORDINATION_CLAIMS.tsv of the checkout is not "C claimed" (after the coordinator's claimchk.py, on today's file). CLAIMS KIT n
import sys,os,re,glob
S='SCRATCH'; K=sys.argv[1]; last={}
import subprocess
for l in subprocess.run(['git','-C','/home/user/FableDecomp','show','origin/FullDecomp-C:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'],capture_output=True).stdout.decode('utf-8','replace').split('\n'):
    p=l.rstrip('\n').split('\t')
    if len(p)<5: continue
    for a in re.findall(r'(?:0x)?\b([0-9a-f]{8})\b|0x([0-9a-f]{8})',p[2].lower()): last[a[0] or a[1]]=(p[1],p[4],p[0],(p[5] if len(p)>5 else '')[:90])
b=S+'/codex_review/kits/%s/ROWS.txt'%K; fs=[b] if os.path.exists(b) else []; fs+=glob.glob(S+'/lanes/*/in/%s/rows.txt'%K)+glob.glob(S+'/swarm/names1*/in/%s/rows.txt'%K)
rows=sorted({r for f in fs for r in re.findall(r'\b[0-9a-f]{8}\b',open(f).read().lower())}); n=0
for a in rows:
    if last.get(a,('',''))[:2]!=('C','claimed'): n+=1; print(a,*last.get(a,('none',)))
print('CLAIMS %s rows %d not claimed %d'%(K,len(rows),n))
