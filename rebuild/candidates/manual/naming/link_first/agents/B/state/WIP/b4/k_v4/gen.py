"""gen.py : the twelve _M_allocate_and_copy homes on the shared STLport vector: prelude of the caller (operator=, B_VECCLEAR_3), body in class instead of the declaration"""
import re,glob
B='/opt/fable_lane/p9_b4/'
P='00454586:00454467 0045bbc5:0045baaa 00460bec:00460aca 00460e66:00460d75 00460fc6:00460eb5 00461136:00461017 0047204b:00471cc5 004e3047:004e2f56 004e6088:004e5f70 004e70cf:004e6f74 004e7279:004e711e 004e741d:004e72c8'
EXTRA={}
for x in P.split():
    a,c=x.split(':'); s=open(B+'k10/src/%s.cpp'%c).read().replace('\r',''); L=s.split('\n')
    pre=[l for l in L if not l.startswith('//') and not l.startswith('template') and l.strip()]
    pre=[l.replace('FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL','FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22') for l in pre if 'VECTOR_CLEAR_DECL' not in l and 'COPY_SIZE_FORCEINLINE' not in l and 'DESTROY_DISPATCH' not in l and 'DESTROY_AUX' not in l and '"y", off' not in l]
    k=next(n for n,l in enumerate(pre) if 'ORIGINAL_SCOPE_PASS22' in l); pre.insert(k+1,'#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27')
    i=next(l for l in L if l.startswith('template')); t=re.match(r'template std::vector<(.*)>& std::vector<(.*)>::operator=',i)[1].strip()
    v='std::vector<%s%s>'%(t,' ' if t.endswith('>') else '')
    inst='template %s* %s::_M_allocate_and_copy<const %s*>(unsigned int, const %s*, const %s*);'%(t,v,t,t,t)
    leaf=next(l.split('\t')[1] for l in open('/opt/fable_lane/codex_review/kits/B_VECCLEAR_3/TABLE_CHANGES.tsv') if l.startswith('add\t??$_M_allocate_and_copy') and l.split('\t')[2]==a)
    h=open(glob.glob(B+'w2/rebuild/src/compiled/00/*/*_%s.cpp'%a)[0]).read().replace('\r','')
    ret=re.search(r'^// Retail: (.*(?:\n//  .*)*)',h,re.M)[0]
    C=['// %s::_M_allocate_and_copy(size_type n, const %s* first, const %s* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block'%(v,t,t),'// Leaf: '+leaf,ret,
       '// Identity (proven): its one caller is the operator= of the same vector, 0x%s, which binds this name.'%c.upper(),'// Callees: malloc 0x00BFEA0E (not called for n == 0)'+('; std::_Construct<CRGBColour, CRGBColour> 0x0045BB8F, out of line.' if a=='0045bbc5' else '; the copy constructor of the element, 0x00471F60, out of line.' if a=='0047204b' else '.'),
       '// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of %s; it had a vector of its own.'%re.findall(r'#include "(engine/[^"]+)"',s)[-1]]
    open(B+'k_v4/src/%s.cpp'%a,'w').write('\n'.join(C+pre+[inst])+'\n')
