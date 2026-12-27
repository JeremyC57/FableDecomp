"""addnames.py KIT ADDR=NAME.. : adds new names of rows to r/KIT/new_names.tsv and HAND0.tsv (old self name from wt_cb2_g), in.txt from e/"""
import sys,os,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/'+sys.argv[1]+'/'
sf={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
N=[l for l in open(R+'new_names.tsv').read().split('\n') if l]; H=[l for l in open(R+'HAND0.tsv').read().split('\n') if l]
for x in sys.argv[2:]:
    a,n=x.split('=',1); N=[l for l in N if not l.startswith(a+'\t')]+[a+'\t'+n]; H=[l for l in H if not l.startswith(a+'\t')]+['\t'.join((a,sf.get(a,''),n,a))]; print(a,sf.get(a),'->',n)
open(R+'new_names.tsv','w').write('\n'.join(N)+'\n'); open(R+'HAND0.tsv','w').write('\n'.join(H)+'\n')
open(R+'in.txt','w').write('\n'.join(sorted(os.path.basename(f)[:8] for f in glob.glob(R+'e/*.cpp')))+'\n')
