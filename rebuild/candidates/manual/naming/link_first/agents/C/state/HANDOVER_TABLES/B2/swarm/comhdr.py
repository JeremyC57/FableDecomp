"""comhdr.py [KIT ..] : files that two kits in flight have in common (column 1 of FILES.tsv of our built kits, hdr/ rows.txt of our inputs, the coordinator's stored kits that have not landed). Arguments: names to look at (default all of FLIGHT.txt). C, 30 Dec 16:34."""
import sys,os,subprocess,itertools
S='SCRATCH/'; R='/home/user/FableDecomp'; P='rebuild/candidates/manual/naming/link_first/agents/C/kits/'
IN={'C_NMIX_24':'lanes/CD2/in/C_NMIX_24','C_ONE_10':'swarm/names1d/in/C_ONE_10','C_NTEXT_1':'lanes/CD2/in/C_NTEXT_1','C_ONE_08':'swarm/names1c/in/C_ONE_08'}
def files(k):
    f=S+'codex_review/kits/%s/FILES.tsv'%k
    if os.path.exists(f): return {l.split('\t')[0] for l in open(f) if l.startswith('rebuild/')}
    if k in IN and os.path.isdir(S+IN[k]+'/hdr'): return {'rebuild/include/%s/%s'%('stlport' if h.startswith('fable_') else 'engine',h) for h in os.listdir(S+IN[k]+'/hdr')}|{'ROW '+a for a in open(S+IN[k]+'/rows.txt').read().split()}
    r=subprocess.run(['git','-C',R,'show','origin/FullDecomp-C:'+P+k+'/FILES.tsv'],capture_output=True); return {l.split('\t')[0] for l in r.stdout.decode('latin1').split('\n') if l.startswith('rebuild/')}
import re
rw=lambda F:F|{'ROW '+m[1] for x in F for m in [re.search(r'/src/compiled/.*_([0-9a-f]{8})\.cpp$',x)] if m}
F={k:rw(files(k)) for k in sys.argv[1:] or open(S+'swarm/FLIGHT.txt').read().split()}; n=0
for a,b in itertools.combinations(F,2):
    c=sorted(F[a]&F[b]); n+=len(c)
    if c: print(a,b,' '.join(x.replace('rebuild/include/','') for x in c))
print({k:len(v) for k,v in F.items()}); print('COMHDR',n)
