# homes.py ADDR...: self symbol, proposal, and every binding line of each address at HEAD (git show, so an edited tree does not matter)
import subprocess,sys,os
W=os.environ['W']; g=lambda p:subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True,text=True).stdout.splitlines()
s={l.split('\t')[0]:l.split('\t')[1] for l in g('rebuild/oracles/self_symbols.tsv') if '\t' in l}
B={}
for l in g('rebuild/oracles/reloc_bindings.tsv'):
    q=l.split('\t')
    if len(q)>2: B.setdefault(q[1],[]).append((q[0],q[2]))
P={}
import glob
for f in glob.glob('/opt/fable_lane/sr/SR*/PROPOSALS.tsv'):
    for l in open(f): q=l.split('\t'); P[q[0]]=(q[1],q[2])
for a in sys.argv[1:]:
    print(a,'SELF',s.get(a,'-')[:170]); print('   PROP',*[x[:170] for x in P.get(a,('-',))], 'SAME' if a in P and P[a][1]==s.get(a) else '')
    for x,w in B.get(a,[]): print('   BIND',w,'=' if a in P and x==P[a][1] else 'X',x[:170])
