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
V={
'noident':e(F%(BE+(GI,))+'->UpdateItemStatsForThing(thing);'),
'pred':e('NInventory::CIsInventoryCategory pred(%s); '%GI+F.replace('NInventory::CIsInventoryCategory(%s)','%s')%(BE+('pred',))+'->UpdateItemStatsForThing(thing);'),
'ref':e('std::vector<CCategory>& c=Categories; '+F%('c.begin()','c.end()',GI)+'->UpdateItemStatsForThing(thing);'),
'itlocals':e('std::vector<CCategory>::iterator b=Categories.begin(), z=Categories.end(); '+F%('b','z',GI)+'->UpdateItemStatsForThing(thing);'),
'itlocals2':e('long ident=%s; std::vector<CCategory>::iterator b=Categories.begin(), z=Categories.end(); '%GI+F%('b','z','ident')+'->UpdateItemStatsForThing(thing);'),
'itend':e('std::vector<CCategory>::iterator it='+F%(BE+(GI,))+'; if(it!=Categories.end()) it->UpdateItemStatsForThing(thing);'),
'helper_long':h('CCategory* GetCat(long id){return '+F%(BE+('id',))+';}','GetCat(%s)->UpdateItemStatsForThing(thing);'%GI),
'helper_ref':h('CCategory& GetCat(long id){return *'+F%(BE+('id',))+';}','GetCat(%s).UpdateItemStatsForThing(thing);'%GI),
'helper_force':h('FABLE_FORCEINLINE CCategory* GetCat(long id){return '+F%(BE+('id',))+';}','GetCat(%s)->UpdateItemStatsForThing(thing);'%GI),
'helper_thing':h('void Upd(long id,const CThing& t){'+F%(BE+('id',))+'->UpdateItemStatsForThing(t);}','Upd(%s,thing);'%GI),
'direct_member':VEC.replace('Categories.begin(), Categories.end()','Categories._M_start, Categories._M_finish').replace('#include "engine/CVectorMap.h"','#define protected public\n#include "engine/CVectorMap.h"\n#undef protected'),
}
for k,s in V.items():
    f=L+'lt/w/r_%s.cpp'%k; o=L+'lt/tr/r_%s.obj'%k; open(f,'w').write(s)
    r=subprocess.run(['bash',L+'lt/cc.sh',f,o,'/O2','/Oy'],capture_output=True,text=True)
    print(k,'SAME TEXT' if k!='base' and s==t else '', (subprocess.run(['python3',L+'lt/w/cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0].split()[1:3] if os.path.exists(o) else r.stdout[-300:]),flush=True)
    if os.path.exists(o): os.remove(o)
