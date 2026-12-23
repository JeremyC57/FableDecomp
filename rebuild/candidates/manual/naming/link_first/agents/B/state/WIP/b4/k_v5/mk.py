"""CATALOG_EDITS, MANIFEST_RELABEL, LABELS, DESCRIPTIVE of B_VECGROW_1 from the sources' first lines"""
import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'; cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('}',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace')}
F={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(B+'k10/flags.tsv')}; ce=[];mr=[];la=[]
for a in sorted(open(B+'k_v5/ROWS28').read().split()):
    L=open(B+'k10/src/%s.cpp'%a).read().split('\n'); t=L[0]; ev=next(x for x in L if x.startswith('// Identity'))[21:].strip()
    if '::_M_' in t: m=re.match(r'// (std::vector<.*>)::(_M_\w+)\(',t); mod,n=m[1],m[2]
    else: m=re.match(r'// std::(\w+)\(',t); mod,n='std',m[1]
    if fld(a,'Module')!=mod: ce.append((a,'Module',fld(a,'Module'),mod))
    of=fld(a,'CompilerFlags'); nf=F[a]
    if (of if of!='-' else '/O2 /Oy /W3')!=nf: ce.append((a,'CompilerFlags',of,nf))
    if (man[a][1],man[a][2])!=(n,mod): mr.append((a,mod,n,man[a][1],man[a][2])); la.append((a,mod+'::'+n,ev))
def w(f,h,X): open(B+'k_v5/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in X)); print(f,len(X))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la)
ds=[]
R=set(open(B+'k_v5/ROWS28').read().split())
for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if q[0] in R: ds.append(('delete',q[0],q[1],'retired','the STLport name takes its place; was:'+q[1]))
w('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote',ds)
