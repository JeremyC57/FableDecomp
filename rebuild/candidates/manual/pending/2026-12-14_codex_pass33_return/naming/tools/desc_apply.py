# desc_apply.py <descriptive_names.tsv> <group DESCRIPTIVE.tsv (action address symbol basis note)> : prints the result
import sys
L=open(sys.argv[1]).read().splitlines(); ch=[l.split('\t') for l in open(sys.argv[2]).read().splitlines()[1:] if l.strip()]
rm=set((c[1],c[2]) for c in ch if c[0]=='remove')
out=[l for i,l in enumerate(L) if i==0 or tuple(l.split('\t')[:2]) not in rm]
out+=['\t'.join(c[1:5]) for c in ch if c[0]=='add']
print('\n'.join(out))
