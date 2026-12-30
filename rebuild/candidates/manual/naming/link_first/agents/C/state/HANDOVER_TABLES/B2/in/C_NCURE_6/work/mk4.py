exec(open('SCRATCH/lanes/CB3/nc6/mk1.py').read().split('# 0065c2d0')[0])
import sys
def rd(r):return open(I+r+'.cpp').read()
def ok(r,t):open(N+'t/'+r+'.cpp','w').write(t if t.endswith('\n') else t+'\n')
# 005b3c95
t=open(N+'k/005b3c95.cpp').read();i=t.index('namespace NInventory {');j=t.index('void CTCInventoryClothing::OnItemAdded')
t=t[:i]+t[j:];t=t.replace('#include "fable_string.h"\n',D('CTCINVENTORYBASE CTCINVENTORYBASE_VTABLE CTCINVENTORYCLOTHING_CALCULATE CTCINVENTORYCLOTHING_SCREEN CTCINVENTORYCLOTHING_MENUENTRIES CLOTHING_LIFETIME_PASS33 STLP_MAP')+'#include "fable_string.h"\n',1).replace('#include "engine/CTCHero.h"\n','#include "engine/CTCHero.h"\n#include "engine/CTCInventoryClothing.h"\n')
ok('005b3c95',t)
# 005f694d
t=open(N+'k/005f694d.cpp').read();i=t.index('enum EHeroAbility {');j=t.index('#ifdef _MSC_VER\n#pragma auto_inline(off)')
t=t[:i].rstrip()+'\n\n'+t[j:];t=t.replace('#include "rebuild_abi.h"\n',D('CTCBASE CTCINVENTORYABILITIES CTCINVENTORYABILITIES_ASSIGN CTCINVENTORYABILITIES_BUTTONS CTCINVENTORYABILITIES_EXPRESSIONS CTCINVENTORYABILITIES_RESETASSIGNED')+'#include "rebuild_abi.h"\n',1).replace('#include "engine/NUISystem_CUIMiscThingsDef.h"\n','#include "engine/NUISystem_CUIMiscThingsDef.h"\n#include "engine/CTCInventoryAbilities.h"\n')
ok('005f694d',t)
# 005f8ec0 / 005f9bfe
t=open(N+'k/005f8ec0.cpp').read();h=t[:t.index('#pragma optimize("s", on)\n')]
ok('005f8ec0',h+D('STLP_UNINITIALIZED_FILL_N_DECL_ONLY')+inc('stlport/fable_containers.h engine/EHeroAbility.h')+'#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\ntemplate std::vector<EHeroAbility>::vector(unsigned int);\n')
t=open(N+'k/005f9bfe.cpp').read();h=t[:t.index('#include "fable_compiler.h"')]
ok('005f9bfe',h+D('STLP_UNINIT_FALSE_FASTCALL_DECL CHUNK_READER_PASS29 CCHARSTRING DEF_CLASS_BASE')+inc('fable_string.h stlport/fable_containers.h engine/CDefClassBase.h engine/CDefPointer.h engine/CHeroAbilityDef.h')+'#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\ntemplate std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::vector(unsigned int, const std::pair<long, CDefPointer<const CHeroAbilityDef> >&, const std::allocator<std::pair<long, CDefPointer<const CHeroAbilityDef> > >&);\n')
SW='DEF_CLASS_BASE CENGINEPERSISTENTPRIMITIVEBASE NPLAYERGUI_CDRAWBASE_HANDLES CDRAWQUESTINFO_ELEMENTS CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK CDRAWQUESTINFO_ADDELEMENT CDRAWQUESTINFO_ADD_ELEMENTS %s CINTELLIGENTPOINTER CWIDESTRING STLP_VECTOR_DTOR_OUTOFLINE CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY'
for r,sw,cls in(('0064f93f','CDRAWQUESTINFO_TIMER_CTOR','AddTimer'),('0064fa77','CDRAWQUESTINFO_COUNTERLIST_CTOR','AddCounterList'),('0064fadf','CDRAWQUESTINFO_CTOR_PASS23','AddTick')):
    t=rd(r) if 0 else open(N+'k/%s.cpp'%r).read()
    i=t.index('#pragma optimize("s", on)');h=''.join(l+'\n' for l in t[:t.index('#define FABLE_RETAIL_CCOUNTED')].split('\n') if l.startswith('//'))
    b=t[t.index('long CDrawQuestInfo::'+cls):]
    ok(r,h+D(SW%sw)+'#include "engine/NPlayerGui_CDrawQuestInfo.h"\n#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\nnamespace NPlayerGui {\n'+b)
# 006c1e70: shared list and back_insert_iterator
t=open(N+'k/006c1e70.cpp').read();h=''.join(l+'\n' for l in t[:t.index('extern "C"')].split('\n') if l.startswith('//'))
ok('006c1e70',h+D('CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY SHOP_POINTER_COPY_LOCAL TRESPASSER_CREATURE_POINTER_OWNER_PASS32 STLP_LIST STLP_BACK_INSERTER')+inc('rebuild_abi.h stlport/fable_containers.h engine/CIntelligentPointer.h')+'class CThingAICreature;\ntemplate std::back_insert_iterator<std::list<CIntelligentPointer<CThingAICreature> > >&\nstd::back_insert_iterator<std::list<CIntelligentPointer<CThingAICreature> > >::operator=(const CIntelligentPointer<CThingAICreature>&);\n')
