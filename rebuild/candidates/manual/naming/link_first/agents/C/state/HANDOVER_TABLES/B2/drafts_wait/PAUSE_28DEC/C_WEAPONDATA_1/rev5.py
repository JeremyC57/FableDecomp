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
H=H.replace('#include "engine/CVectorMap.h"','#include "engine/CVectorMap.h"\n#include "fable_assert.h"'); P=P.replace('#include "engine/CVectorMap.h"','#include "engine/CVectorMap.h"\n#include "fable_assert.h"')
f=F%(BE+(GI,))

VI='std::vector<CCategory>::iterator '
C='NInventory::CIsInventoryCategory'
V={
'end_first':e(VI+'z=Categories.end();'+VI+'b=Categories.begin();'+F%('b','z',GI)+U),
'id_end_first':e('long id=%s;'%GI+VI+'z=Categories.end();'+VI+'b=Categories.begin();'+F%('b','z','id')+U),
'pred_end_first':e(C+' p(%s);'%GI+VI+'z=Categories.end();'+VI+'b=Categories.begin();std::find_if(b,z,p)'+U),
'end_only':e(VI+'z=Categories.end();'+F%('Categories.begin()','z',GI)+U),
'begin_only':e(VI+'b=Categories.begin();'+F%('b','Categories.end()',GI)+U),
'id_begin_only':e('long id=%s;'%GI+VI+'b=Categories.begin();'+F%('b','Categories.end()','id')+U),
'index':e(F%('&Categories[0]','Categories.end()',GI)+U),
'constmember':H.replace('UpdateItemStatsForThing(const CThing& thing);','UpdateItemStatsForThing(const CThing& thing) const;').replace('CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing)','CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing) const')+'const_cast<CCategory*>('+F%(BE+(GI,))+')'+U+'}',
'cat_first':H.replace('    CTCInventoryItem* item = 0;',VI+'it; CTCInventoryItem* item = 0;')+'it='+f+';it'+U+'}',
'id_first':H.replace('    CTCInventoryItem* item = 0;','long id; CTCInventoryItem* item = 0;')+'id='+GI+';'+F%(BE+('id',))+U+'}',
'item_const':H.replace('    CTCInventoryItem* item = 0;','    const CTCInventoryItem* item = 0;')+f+U+'}',
'thisexp':e(F%('this->Categories.begin()','this->Categories.end()',GI)+U),
'ptr':e('std::vector<CCategory>* c=&Categories;'+F%('c->begin()','c->end()',GI)+U),
'depth':H.replace('void NInventory::CTC','#pragma inline_recursion(on)\nvoid NInventory::CTC')+f+U+'}',
'ob0':None,
}
V.pop('ob0')
for k,s in V.items():
    f=L+'lt/w/r_%s.cpp'%k; o=L+'lt/tr/r_%s.obj'%k; open(f,'w').write(s)
    r=subprocess.run(['bash',L+'lt/cc.sh',f,o,*os.environ.get('FL','/O2 /Oy').split()],capture_output=True,text=True)
    print(k,'SAME TEXT' if k!='base' and s==t else '', (subprocess.run(['python3',L+'lt/w/cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0].split()[1:3] if os.path.exists(o) else r.stdout[-300:]),flush=True)
    if os.path.exists(o): os.remove(o)
