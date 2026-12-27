import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('0045d57d','004e6cc6','005c14c4','004daee9','006eba60','00961e80','00910740','0064f6dc')
for a,c,h,m in (('0045d57d','CCameraManagerSetDef','','CameraManagerMain, CameraManagerCombat, CameraManagerPCMain, CameraManagerPCCombat'),('004e6cc6','CAreaOfEffectAttackDef','#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n','TrapIndex, ExplosionIndex, ObstructionRadius, ObstructionLifeTime')):
    wr(path(a),'''// %s::operator=(const %s&) -- the base assignment, then the four members in declaration order
// Leaf: ??4%s@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe @ 0x%s, 45 bytes. Callee: CParentDefClassBase::operator= 0x00431ED0.
// Members: %s (+0x3C..+0x48).
// Name: Ego_r.pdb / FableWin.pdb; the only caller is %s::Copy (a tail jump), which already used it. Was a stand-in named after the
//   address. The compiler makes this function: the header declares no operator=, and the helper below only takes its address, so that VC7.1 emits it
//   (pick-any). The helper is scaffolding, not retail.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
%s#include "engine/%s.h"

namespace {
typedef %s& (%s::*TAssign)(const %s&);
TAssign ReferenceAssign()
{
    return &%s::operator=;
}
}
'''%(c,c,c,a.upper(),m,c,h,c,c,c,c,c),'\n')
cut('005c14c4','struct CLongVector {','struct CPerItemData {','#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY      // vector<long> copy constructor 0x00514160\n#include "stlport/fable_containers.h"\n\n')
ed('005c14c4',('CLongVector Augmentations;      ','std::vector<long> Augmentations;'),('// Leaf: ??0CPerItemData\n','// Leaf: ??0CPerItemData@@QAE@ABU0@@Z\n'))
I='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // 0x004A96F0\n'; J='#include "engine/CIntelligentPointer.h"\n'
A='#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE\n'
cut('004daee9','struct CIntelligentPointer {','class CTCVillageMember',I+J)
ed('004daee9',('CIntelligentPointer         PVillage; ','CIntelligentPointer<CThing>  PVillage; '))
#cut('00961fb0','struct CBaseIntelligentPointer {','class CTCTargetingAI',I+A+J)
#ed('00961fb0',('    CIntelligentPointer PTarget;  ','    CIntelligentPointer<CThing> PTarget;  '))
t,n=rd(path('00961e80')); t=t.replace('#define FABLE_RETAIL_CINTELLIGENTPOINTER\n',I+A,1)
i=t.index('struct CIntelligentPointerConstThing'); j=t.index('};\n',i)+3; t=t[:i]+t[j:].replace('CIntelligentPointerConstThing PTarget;    ','CIntelligentPointer<CThing> PTarget;    ').replace('CIntelligentPointerConstThing target(enemy);','CIntelligentPointer<CThing> target(enemy);')
t=t.replace('CIntelligentPointer<const CThing>(CThing*) @ 0x004A96F0','CIntelligentPointer<CThing>(CThing*) @ 0x004A96F0'); wr(path('00961e80'),t,n)
t,n=rd(path('00910740')); t=re.sub(r'public:\n    CThingList\* PeekAllThings\(\) const; .*\n','protected:\n    const std::list<CClass*, std::allocator<CClass*> >& PeekClassList() const;   // 0x0049C770\npublic:\n',t).replace('CThingList* things = PeekAllThings();','CThingList* things = (CThingList*)&PeekClassList();').replace('class CThingSearchTools {','namespace std { template <class _Tp, class _Alloc> class list; }\nclass CClass;\nclass CThingSearchTools {',1).replace('PeekAllThings','PeekClassList'); wr(path('00910740'),t,n)
t,n=rd(path('006eba60')); t=t.replace('#include "engine/CThingCreatureBase.h"','#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTHINGPHYSICAL\n#define FABLE_RETAIL_CTHINGGAMEOBJECT\n#define FABLE_RETAIL_CTHINGCREATUREBASE\n#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF\n#include "engine/CThingCreatureBase.h"',1); t=re.sub(r'    ::CCombatTypeDef\* GetCombatTypeDef\(\); .*\n','',t); t=t.replace('creature->GetCombatTypeDef()->','creature->GetCombatTypeDef().'); t=t.replace('#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF\n','#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF\n#define FABLE_RETAIL_GROUP_ACTION_FACING\n',1); t=re.sub(r'struct CCombatManager;\n','',t,count=1); t=re.sub(r'struct CThingCreatureBase : ::CThingCreatureBase \{.*?\n\};\n','',t,count=1,flags=re.S); t=t.replace('        creature->GetCombatManager();','        const CCombatManager& manager = static_cast<const CThingCreatureBase*>(creature)->GetCombatManager(); (void)&manager;   // retail makes the call and drops the result'); wr(path('006eba60'),t,n)
t,n=rd(path('0064f6dc')); t=t.replace('GuiOracleDefView* __fastcall PeekGuiDef();','').replace('*def=PeekGuiDef();','*def=(GuiOracleDefView*)&CPlayerGui::PeekGuiDef();'); t=t.replace('#include "engine/CPlayerGui.h"\n','class CPlayerGuiDef;\n#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF_DECL\n#include "engine/CPlayerGui.h"\n',1); wr(path('0064f6dc'),t,n)
