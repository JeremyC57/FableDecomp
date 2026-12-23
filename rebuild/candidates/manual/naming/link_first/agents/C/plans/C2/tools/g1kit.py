# write the kits of G1: one KIT.tsv per bundle of level scripts, 30..80 rows
import re,collections
from common import *
os.makedirs(ME+'/kits/G1',exist_ok=True);src=src_index()
T='??1CEntityScriptBase@@UAE@XZ';by=collections.defaultdict(list)
for d in inp():
    m=re.match(r'\?\?1([^@]+)@([^@]+)@NScript@@UAE@XZ$',d['used'])
    if d['addr']!='00f35b40' or not m:continue
    for r in d['rows'].split():by[m.group(2)].append((r,m.group(1),m.group(2),d['used']))
b=[];cur=[]
for s in sorted(by,key=lambda s:min(x[0] for x in by[s])):
    if cur and len(cur)+len(by[s])>80:b.append(cur);cur=[]
    cur+=by[s]
b.append(cur);o=open(ME+'/kits/G1/INDEX.tsv','w');o.write('kit\trows\tentries\tscripts\n')
for i,k in enumerate(b,1):
    n='G1_%02d'%i;rows=sorted({x[0] for x in k})
    with open(ME+'/kits/G1/%s.tsv'%n,'w') as f:
        f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
        f.write('\t'.join(['00f35b40','G1','implicit_destructor','use','respell_existing_model',T,','.join(rows),''])+'\n')
    with open(ME+'/kits/G1/%s.classes.tsv'%n,'w') as f:
        for x in sorted(k):f.write('\t'.join(x[:3])+'\n')
    with open(ME+'/kits/G1/%s.hand.tsv'%n,'w') as f:
        f.write('owner\told\tnew\ttarget\n')
        for x in sorted(k):f.write('\t'.join([x[0],x[3],T,'00f35b40'])+'\n')
    o.write('%s\t%d\t%d\t%s\n'%(n,len(rows),len({x[3] for x in k}),' '.join(sorted({x[2] for x in k}))))
