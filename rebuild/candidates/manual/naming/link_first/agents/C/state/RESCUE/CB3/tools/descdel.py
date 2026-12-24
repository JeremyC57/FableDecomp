# descdel.py KIT "basis": in/KIT/DESCRIPTIVE.tsv with a delete line for every descriptive line of a row that HAND.tsv renames to a PDB name
import os,sys
K,B=sys.argv[1:3];L=os.environ['L'];I=f'{L}/in/{K}';N={c[0]:c[1:3] for c in (l.rstrip('\n').split('\t') for l in open(I+'/HAND.tsv')) if len(c)>3 and c[0]==c[3]}
o=[]
for l in open(os.environ['W']+'/rebuild/oracles/descriptive_names.tsv'):
    c=l.rstrip('\n').split('\t')
    if c[0] in N: o.append((c[0],N[c[0]][1],c[1]))
print(K,len(o),o)
if o: open(I+'/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join(f'delete\t{a}\t{w}\t{B}\twas:{w}\n' for a,n,w in sorted(o)))
