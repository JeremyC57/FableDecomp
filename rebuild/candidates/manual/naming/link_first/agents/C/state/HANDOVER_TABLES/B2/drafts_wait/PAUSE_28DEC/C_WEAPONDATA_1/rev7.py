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

def lv(cls,use=BE): return H.replace('std::vector<CCategory> Categories;','LV Categories;').replace('namespace NInventory {\nclass CTCInv','namespace NInventory {\n'+cls+'\nclass CTCInv')+F%(use+(GI,))+U+'}'
D='CCategory *s,*f,*e;'
V={
'nobase':lv('struct LV{%s CCategory* begin(){return s;} CCategory* end(){return f;}};'%D),
'nobase_const':lv('struct LV{%s CCategory* begin()const{return s;} CCategory* end()const{return f;}};'%D),
'nobase_ref':lv('struct LV{%s CCategory*& begin(){return s;} CCategory*& end(){return f;}};'%D),
'nobase_force':lv('struct LV{%s __forceinline CCategory* begin(){return s;} __forceinline CCategory* end(){return f;}};'%D),
'nobase_endonly':lv('struct LV{%s CCategory* begin(){return s;} CCategory* end(){return f;}};'%D,('Categories.s','Categories.end()')),
'nobase_beginonly':lv('struct LV{%s CCategory* begin(){return s;} CCategory* end(){return f;}};'%D,('Categories.begin()','Categories.f')),
'size':lv('struct LV{%s CCategory* begin(){return s;} CCategory* end(){return f;} int size(){return f-s;}};'%D,('Categories.begin()','Categories.begin()+Categories.size()')),
'nopred':H+F.replace('NInventory::CIsInventoryCategory(%s)','(const NInventory::CIsInventoryCategory&)%s')%(BE+(GI,))+U+'}',
}
for k,s in V.items():
    f=L+'lt/w/r_%s.cpp'%k; o=L+'lt/tr/r_%s.obj'%k; open(f,'w').write(s)
    r=subprocess.run(['bash',L+'lt/cc.sh',f,o,*os.environ.get('FL','/O2 /Oy').split()],capture_output=True,text=True)
    print(k,'SAME TEXT' if k!='base' and s==t else '', (subprocess.run(['python3',L+'lt/w/cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0].split()[1:3] if os.path.exists(o) else r.stdout[-300:]),flush=True)
    if os.path.exists(o): os.remove(o)
