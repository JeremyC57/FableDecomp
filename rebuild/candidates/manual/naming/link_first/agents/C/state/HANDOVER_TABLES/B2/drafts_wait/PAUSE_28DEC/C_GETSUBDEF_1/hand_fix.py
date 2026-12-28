# the hash of the anonymous namespace depends on the folder of the trial; one name has several homes in the tables: the vtable the row stores decides
p='$S/lanes/CB3/in/C_GETSUBDEF_1/HAND.tsv'; o=[]
for l in open(p).read().split('\n'):
    q=l.split('\t')
    if '?A0x' in l: continue
    if len(q)==4 and '|' in q[3]: q[3]='01238c6c' if 'VCThing@@' in q[2] else '0123e7d8'
    o.append('\t'.join(q))
open(p,'w').write('\n'.join(o))
