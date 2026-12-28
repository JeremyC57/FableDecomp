import os,subprocess
L='$S/lanes/CD2/'; t=open(L+'lt/v/005bf414.cpp').read()
VEC=t.replace('''    CCategory* CategoriesFirst;                                // +0x20
    CCategory* CategoriesLast;                                 // +0x24
    CCategory* CategoriesEnd;                                  // +0x28
''','    std::vector<CCategory> Categories;\n').replace('CategoriesFirst, CategoriesLast','Categories.begin(), Categories.end()')
def b(s,**k): return s
X=VEC.index('    long ident ='); H=VEC[:X]
P=H.replace('std::vector<CCategory> Categories;','std::vector<CCategory> Categories;\npublic: %s\nprivate:')
def e(b): return H+b+'\n}\n'
def h(m,b): return P.replace('%s',m)+b+'\n}\n'
F='std::find_if(%s, %s, NInventory::CIsInventoryCategory(%s))'
BE=('Categories.begin()','Categories.end()'); GI='item->GetInventoryCategory()'
U='->UpdateItemStatsForThing(thing);'; IT='std::vector<CCategory>::iterator it='
D=lambda c:'if(%s){}else{}'%c
import itertools
A='FABLE_RETAIL_ASSERT(%s);'
H=H.replace('#include "engine/CVectorMap.h"','#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "engine/CVectorMap.h"\n#include "fable_assert.h"'); P=P.replace('#include "engine/CVectorMap.h"','#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "engine/CVectorMap.h"\n#include "fable_assert.h"')
f=F%(BE+(GI,))
V={
'a_item':e(A%'item!=0'+IT+f+';it'+U),
'a_it':e(IT+f+';'+A%'it!=Categories.end()'+'it'+U),
'a_both':e(A%'item!=0'+IT+f+';'+A%'it!=Categories.end()'+'it'+U),
'a_it_empty':e(IT+f+';'+D('it!=Categories.end()')+'it'+U),
'void':e(IT+f+';(void)(it!=Categories.end());it'+U),
'tern':e(IT+f+';it!=Categories.end()?(void)0:(void)0;it'+U),
'assume':e(IT+f+';__assume(it!=Categories.end());it'+U),
'cref':e('const std::vector<CCategory>& c=Categories; std::find_if((CCategory*)c.begin(),(CCategory*)c.end(),NInventory::CIsInventoryCategory(%s))'%GI+U),
'blockid':e('{'+IT+f+';CCategory& cat=*it; cat.UpdateItemStatsForThing(thing);}'),
}
PK='template<class T> FABLE_FORCEINLINE bool PeekTC(T** out){ if(HasTC(0x1A)){ *out=GetTC<T>(0x1A); return true;} return false; }\n    unsigned long HasTC'
def pk(b): return H[:H.index('    CTCInventoryItem* item = 0;')].replace('unsigned long HasTC',PK)+'CTCInventoryItem* item=0;\nCThing& t=const_cast<CThing&>(thing);\n'+b+'}\n'
Q='if(!(%s)) { if(0) GFAssertFailed("a","",__FILE__,__LINE__); }'
Q2='if(!(%s)) ;'
Z='(void)(%s);'
for n,q in(('q',Q),('q2',Q2),('z',Z)):
  V[n+'_peek']=pk(q%'t.PeekTC(&item)'+IT+f+';it'+U)
  V[n+'_both']=pk(q%'t.PeekTC(&item)'+IT+f+';'+q%'it!=Categories.end()'+'it'+U)
  V[n+'_end']=pk('t.PeekTC(&item);'+IT+f+';'+q%'it!=Categories.end()'+'it'+U)
for k,s in V.items():
    f=L+'lt/w/r_%s.cpp'%k; o=L+'lt/tr/r_%s.obj'%k; open(f,'w').write(s)
    r=subprocess.run(['bash',L+'lt/cc.sh',f,o,*os.environ.get('FL','/O2 /Oy').split()],capture_output=True,text=True)
    print(k,'SAME TEXT' if k!='base' and s==t else '', (subprocess.run(['python3',L+'lt/w/cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0].split()[1:3] if os.path.exists(o) else r.stdout[-300:]),flush=True)
    if os.path.exists(o): os.remove(o)
