"""spec.py KIT : catalog names of the kit's homes, as desc.py + author.py of lane 1 write them at the build -> in/KIT/{CATALOG_EDITS,ORACLE_EDITS,MANIFEST_RELABEL,LABELS}.tsv, in/KIT/spec.tsv.
Reads in/KIT/KIT.tsv (self lines), ADDR.tsv and the tables of the head. Needed for the pre-check too: without them a home whose catalog name is a stand-in ends in catalog_standin (open)."""
import os,sys,re,csv,subprocess
from base import *
K=sys.argv[1]; I=HERE+'in/%s/'%K
A={}
for l in open(HERE+'ADDR.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>9 and q[9]==K: A[q[0]]=q
SF={}
for l in open(I+'KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>5 and q[2]=='self': SF[q[0]]=q[5]
# homes that are no row of the kit but whose catalog name is a stand-in (EXPECTED_ADD said catalog_standin): the name of ADDR.tsv; list in in/KIT/catalog_only.txt
if os.path.exists(I+'catalog_only.txt'):
    for a in open(I+'catalog_only.txt').read().split(): assert a in A,a; SF.setdefault(a,A[a][2])
n=sorted({s for s in SF.values() if s[:1]=='?'}); o=subprocess.run(['/usr/bin/llvm-undname','--no-calling-convention','--no-return-type','--no-access-specifier','--no-member-type']+n,capture_output=True,text=True).stdout.split('\n'); DM={}
for i,x in enumerate(o[:-1]):
    if x in SF.values(): DM[x]=o[i+1]
def cut(d):
    d=d.strip(); k=0; e=len(d)                                   # drop the argument list: the last ( at depth 0 of <>
    i=len(d)-1; depth=0
    d=re.sub(r'(\)) ?const$',r'\1',d)
    if d.endswith(')'):
        i=len(d)-1; b=0
        while i>=0:
            if d[i]==')': b+=1
            elif d[i]=='(':
                b-=1
                if b==0: break
            i-=1
        d=d[:i]
    ps=[]; b=0; j=0
    x=re.sub(r'\b(struct|class|enum|union) ','',d)
    op=re.search(r'operator[^\w]+$',x); lim=op.start() if op else len(x)
    while j<lim:
        c=x[j]
        if c=='<': b+=1
        elif c=='>': b-=1
        elif c==':' and b==0 and x[j:j+2]=='::': ps.append(j); j+=1
        j+=1
    return (x[:ps[-1]],x[ps[-1]+2:]) if ps else ('',x)
out=[]
for a,s in sorted(SF.items()):
    x=re.fullmatch(r'_([A-Za-z]\w*)@\d+',s)               # a C function with the __stdcall mark: a free function
    if x: out.append('\t'.join((a,'_global',x[1],(A[a][3] if a in A else '-').replace('\t',' ')+'; the compiled name of the row is '+s))); continue
    if s in DM: DM[s]=DM[s].replace("`anonymous namespace'::",'')   # a free function of an unnamed namespace: Module _global
    if s=='' or s not in DM: print('BY HAND',a,s); continue
    c,f=cut(DM[s]); f2=re.sub(r'(?<=\w)<.*>$','',f) if not f.startswith('operator') else f
    if f.startswith('`default ctor'): f2='default_constructor_closure'
    out.append('\t'.join((a,c or '_global',f2,(A[a][3] if a in A else '-').replace('\t',' ')+'; the compiled name of the row is '+s)))

open(I+'spec.tsv','w').write('\n'.join(out)+'\n')
rdl=lambda f:open(W+f,encoding='utf-8',errors='replace').read().split('\n')
auto={l.split('\t')[0]:l.split('\t')[1] for l in rdl('rebuild/oracles/auto-re-candidates.tsv') if '\t' in l}; man={l.split('\t')[0]:l.split('\t')[1:3] for l in rdl('rebuild/manifest/functions.tsv') if '\t' in l}
c=['address\tfield\told\tnew']; o=c[:]; m=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; lb=['address\tname\tevidence']
for l in out:
    a,mod,nm,ev=l.split('\t')[:4]
    if a not in ent: continue
    if ent[a]['Module']!=mod: c.append('%s\tModule\t%s\t%s'%(a,ent[a]['Module'],mod))
    full=mod+'::'+nm if mod!='_global' else nm
    if a in auto and auto[a]!=full: o.append('%s\tname\t%s\t%s'%(a,auto[a],full))
    if a in man and man[a]!=[nm,mod]: m.append('\t'.join((a,mod,nm,man[a][0],man[a][1])))
    lb.append('\t'.join((a,full,ev)))
for f,x in (('CATALOG_EDITS',c),('ORACLE_EDITS',o),('MANIFEST_RELABEL',m),('LABELS',lb)): open(I+f+'.tsv','w').write('\n'.join(x)+'\n'); print(f,len(x)-1)
