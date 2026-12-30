from pre2 import CB
from b3 import *
import re
t=ro('00858a20'); a=t.index('// Shape:'); b=t.index('// Layout:'); body=t[t.index('void CCombatActionBase::SetupCombatInterrupts()\n'):]
ev=CB%('#define FABLE_RETAIL_CRESOURCELIST\n#define FABLE_RETAIL_CDEFINITIONMANAGER\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n#define FABLE_RETAIL_CCREATUREDEF_TRANSFER                // engine/CCreatureStatsDef.h\'s retail variant (on CSubDefClassBase)\n#define FABLE_RETAIL_CCREATURESTATSDEF_TYPENAME_INLINE\n','#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29\n#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33\n#define FABLE_RETAIL_CTHINGBASEDEF\n')
body=body.replace('PAnimEntry->AnimID','PAnimEntry->BankIndex').replace('NAnimationEvents::CManager* manager = GetAnimManager();','const NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();').replace('manager->','manager.').replace('CAnimEventVector events;','std::vector<std::pair<CCharString, float> > events;').replace('''        const CThingBaseDef* creatureDef = ((CThing*)PCreature.GetPItem())->PDef;
        if (creatureDef->GetSubDef(&stats))''','''        if (PCreature->PeekBaseDef().GetSubDef(&stats))''')
wr('00858a20','''// CCombatActionBase::SetupCombatInterrupts() -- reads the strike-interrupt, reset-combo, movement-interrupt and strike-speed-variation events of the action's animation into the interrupt times / frame and their Has* flags
// Leaf: ?SetupCombatInterrupts@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00858A20, 665 bytes (+ int3 padding), plain `ret`.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0, CManager::GetEvents (virtual slot 0), AnimHasEvent 0x006F9720, GetEventTimeInSeconds 0x006F9790, the virtual GetAnimDelayTime (slot 6), CBaseIntelligentPointer::GetPItem
//   0x00A01B50, CDefClassBase::GetSubDef<CCreatureStatsDef> 0x00696130, CCharString's constructor 0x0099EBF0 / destructor 0x0099EAE0, _ftol 0x00BFEA70, free 0x00BFEA14.
// Data: CMainGameComponent::ConstantFPS 0x01375550, STRIKE_ACTION_FINISHED 0x013BAC88, STRIKE_EVENT_RESET_COMBO 0x013BAC74, COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT 0x013BACE0 (their initializers in both PDBs).
// Shape: the list of events is fetched and never read. A time scale of 1.0f leaves the four `*=` as plain copies and the movement frame's way through a float, as in Fable.exe.
// Classes: the shared headers.
'''+ev.replace('#include "engine/CCombatActionBase.h"\n','#include "engine/CCombatActionBase.h"\n#include "engine/CThingBaseDef.h"\n#include "engine/CCreatureStatsDef.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n')+'''
extern const CCharString STRIKE_ACTION_FINISHED;                         // 0x013BAC88 ("COMBT_ACTION_FINISHED")
extern const CCharString STRIKE_EVENT_RESET_COMBO;                       // 0x013BAC74 ("STRIKE_EVENT_RESET_COMBO")
extern const CCharString COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT;   // 0x013BACE0 ("ALLOW_MOVEMENT_INTERRUPT")

'''+body)
