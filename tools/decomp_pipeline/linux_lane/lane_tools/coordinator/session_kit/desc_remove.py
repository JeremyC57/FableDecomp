# usage (repo root): python3 desc_remove.py addr1 addr2 ...  -- removes the descriptive_names line of each address (lower-case 8-hex)
# whose row now carries a PDB name; each address must have exactly one line. Run as a run_template.sh hook, after the land step.
import sys
p='rebuild/oracles/descriptive_names.tsv'; ls=open(p).read().split('\n')
for a in sys.argv[1:]:
    a=a.lower().removeprefix('0x'); k=[l for l in ls if l.startswith(a+'\t')]; assert len(k)==1,(a,k); ls.remove(k[0])
open(p,'w').write('\n'.join(ls)); print('desc removed',len(sys.argv)-1)
