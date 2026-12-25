"""pdbset.py KITDIR : new own names of ren.txt: in how many PDB name sets (egor, fablewin, egod); 0 = needs a descriptive line"""
import sys
G='/home/user/FableDecomp/ghidra_out/'; T=[open(G+f,errors='replace').read() for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv')]
D=open('/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/oracles/descriptive_names.tsv',errors='replace').read()
for l in open(sys.argv[1]+'/ren.txt'):
    a,n=l.rstrip('\n').split('=',1); c=[('\t'+n+'\n' in t or '\t'+n+'\t' in t) for t in T]; print(sum(c),''.join('RWD'[i] if x else '-' for i,x in enumerate(c)),a,'desc-line' if n in D else '',n[:230])
