# mkin4.py KIT ROWFILE: KIT.tsv, HAND.tsv, MODEL.tsv and the edit patch of the one-line edit for these rows, from C2's kits/G1 and C1's SCRIPTDTOR.patch
import sys,os,csv,glob,re; sys.path.insert(0,os.environ['L']+'/tools'); from rows import PL
K,F=sys.argv[1:3]; rows=open(F).read().split(); R=set(rows); D=os.environ['L']+'/in/'+K; os.makedirs(D,exist_ok=True)
own={}; H=None
for p in sorted(glob.glob(PL+'/C2/kits/G1/G1_*.tsv')):
    if re.search(r'(hand|classes)\.tsv$',p): continue
    for r in csv.DictReader(open(p),delimiter='\t',quoting=3):
        k=(r['address'],r['target_spelling']); own.setdefault(k,(r,[]))[1].extend(x for x in r['owner_rows'].split(',') if x in R)
with open(D+'/KIT.tsv','w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for (a,t),(r,o) in sorted(own.items()):
        if o: f.write('\t'.join((a,'SCRIPTDTOR',r['kind'],r['side'],r['route'],t,','.join(sorted(set(o))),r['flags'] or ''))+'\n')
n=0
with open(D+'/HAND.tsv','w') as f:
    f.write('owner\told\tnew\ttarget\n')
    for p in sorted(glob.glob(PL+'/C2/kits/G1/G1_*.hand.tsv')):
        for l in open(p).read().splitlines()[1:]:
            if l.split('\t')[0] in R: f.write(l+'\n'); n+=1
open(D+'/MODEL.tsv','w').write('row\n'+''.join(a+'\n' for a in rows))
t=open(PL+'/C1/patches/SCRIPTDTOR.patch',encoding='latin-1',newline='').read(); b=re.split(r'(?m)^(?=--- a/)',t)
c=[x for x in b if (m:=re.match(r'--- a/\S*?([0-9a-f]{8})\.cpp',x)) and m.group(1) in R]
open(D+'/edit.patch','w',encoding='latin-1',newline='').write(''.join(c)); print(K,len(rows),'rows',n,'hand lines',len(c),'patches')
