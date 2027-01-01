"""model3.py : lines of the kit inputs of C_ONE_LEFT3 that mkkit.py does not know (repeatable): the compiler flags of two rows, the reasons of MODEL_TESTS"""
import os
S=os.environ['S']; X=S+'/lanes/ED2/kit_C_ONE_LEFT3/extra/'
p=X+'CATALOG_EDITS.tsv'; t=open(p).read() if os.path.exists(p) else 'address\tfield\told\tnew\n'
for a in ('00c3d090','00c3da00'):
    l='%s\tCompilerFlags\t%s\t/O2 /Oy /W3 /EHsc\n'%(a,'-'); t=t if l in t else t.rstrip('\n')+'\n'+l
open(p,'w').write(t); print('model3 ok')
U='the row includes a file of CodaContext.cpp, which is one unit now'
F_='01215080 0121508b 01215096 012150a1'.split(); C_='00c33100 00c3cea0 00c3d970'.split()
# the rows that joined after the trial of step 6b and after the first build: what their edit is, and why HEAD's test stays
E={'01215000':'only a comment moves: the #include of the parent stands alone on its line','0088a410':'FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: unused helper copies go','0088a440':'FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: unused helper copies go','0088a700':'FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: unused helper copies go'}
E.update({a:'the Leaf line has the name of the function in place of a compiler number' for a in F_}); E.update({a:U for a in C_})
p=S+'/lanes/ED2/kit_C_ONE_LEFT3/MODEL.tsv'; L=open(p).read().splitlines(); L=[x.replace('\tthe shared class in place of the local one;','\tonly a comment changes;') if x.startswith('0045702e') else x for x in L]; n=0
for i,l in enumerate(L):
    a=l.split('\t')[0]
    if a in E: L[i]='%s\t%s; no name of the row changes'%(a,E[a]); n+=1
assert n==11,n; open(p,'w').write('\n'.join(L)+'\n')
E={'01215000':'only a comment of the row moves; the object is that of the parent 0x00C3DB80, whose new test runs on it','0088a700':'own function unchanged, unused helper copies go'}
E.update({a:'only the Leaf line of the row changes; the object is that of the parent 0x00C3DFD0, whose new test runs on it' for a in F_}); E.update({a:'own function unchanged; '+U for a in C_})
p=X+'MODEL_TESTS.tsv'; L=open(p).read().splitlines(); n=0
for i,l in enumerate(L):
    a=l.split('\t')[0]
    if a in E: L[i]='%s\tHEAD\t%s'%(a,E[a]); n+=1
print('MODEL_TESTS reworded',n); open(p,'w').write('\n'.join(L)+'\n'); print('model3 rows ok')
