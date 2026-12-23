import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
D='class %s;'
D='class %s;'; P=''
exec(open(B+'k_v3/src1.py').read().split("LEN={")[0].split("# type, clear")[1].split('\n',1)[1])
V=lambda t: 'std::vector<%s%s>'%(t,' ' if t.endswith('>') else '')
R={}
for k,(t,c,s,n,why,_,_f) in E.items():
    if c: R[c]=(V(t),'_M_clear','called only by operator= or _M_insert_overflow of this vector; '+why)
    if s in ('00454467','0045baaa','00461017','00471cc5','004e2f56','004e5f70','004e6f74','004e72c8','004e711e'): R[s]=(V(t),'operator=','STLport 4.6 operator= of this vector; '+why)
R['004e5f51']=('CReplaceableMeshDef','Copy','Ego_r.pdb; slot 19 of the class table 0x012430BC')
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('\n    }',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace')}
ce=[];mr=[];la=[]
for a,(m,n,ev) in sorted(R.items()):
    if fld(a,'Module')!=m: ce.append((a,'Module',fld(a,'Module'),m))
    if (man[a][1],man[a][2])!=(n,m): mr.append((a,m,n,man[a][1],man[a][2]))
    if (man[a][1],man[a][2])!=(n,m): la.append((a,m+'::'+n,ev))
for a in('004e711e',): ce.append((a,'CompilerFlags',fld(a,'CompilerFlags'),'/O2 /Oy /W3'))
def w(f,h,L): open(B+'k_v3/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la)
