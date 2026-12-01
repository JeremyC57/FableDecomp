// CGameScriptInterface::KickOffDeathScreen() -- activate death completion UI and yield while it remains active
// Leaf: ?KickOffDeathScreen@CGameScriptInterface@@UBEXXZ
// NF560 (2026-11-30, virtual class move on NF558 B3's recipe; NF558-4): the self was ?KickOffDeathScreen@CGameScriptInterfaceMethods@@QBEXXZ (a non-virtual
//   member of a stand-in derived class); it is the CGameScriptInterface virtual of slot 310 (engine/CGameScriptInterface.h, vtable 0x01260F0C; Ego_r /
//   FableWin ?KickOffDeathScreen@CGameScriptInterface@@UBEXXZ; retail plain `ret`, NF554-1). Defined on the engine class (FABLE_RETAIL_NSCRIPT): the two
//   own-interface calls are the header's virtuals IsHeroControlledByPlayer (slot 394, +0x628) and NewScriptFrame (slot 7, +0x1C), replacing HEAD's
//   pointer-to-member union over __vftable. Callee respell (R499-2 / NF557-1): 0x005E4740 is Ego_r / FableWin
//   ?Activate@CTCQuestCompletionUI@@QAEXW4CompletionType@1@ABVCCharString@@_NABVCWideString@@2@Z (engine/CTCQuestCompletionUI.h, its CompletionType from
//   the GLOBALUPDATE opt-in: HERO_DIED = 3), was the stand-in ?Activate@CTCQuestCompletionUIMethods@@QAEXJABVCCharString@@_NABVCWideString@@1@Z; Ego_r's
//   twin 0x008D6A50 calls it at the same point (after the CWideString / CCharString ctors). The player creature's component map and LowerBound 0x0040F020
//   stay HEAD's row-local view (engine/ETCInterfaceType.h for the key, as 0x008A08A0).
// Retail00896D20 196bytes; uses native TC252 at CThing.Components+44 (donor+48).
//449970 GetMainPlayer,487DC0 GetPControlledCreature,40F020 LowerBound,99B6B0/99B510 wide ctor/dtor,
//99EBF0/99EAE0 narrow ctor/dtor,5E4740 CTCQuestCompletionUI::Activate.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerManager.h"
#define CPlayer CPlayerPdb
#include "engine/CPlayer.h"
#undef CPlayer
#include <stddef.h>
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCQuestCompletionUI.h"
class CTCBase;
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
struct CThingNative {void* VTable;unsigned char Base[0x1c];unsigned long UsingComponents[9];ComponentMap Components;};
class CThingPlayerCreature : public CThingNative { };
class CPlayer : public CPlayerPdb { public: CThingPlayerCreature* GetPControlledCreature() const; }; //00487DC0
FABLE_STATIC_ASSERT(offsetof(CThingNative,Components)==0x44);
FABLE_STATIC_ASSERT(sizeof(ComponentMap)==8);
void CGameScriptInterface::KickOffDeathScreen()const{
 CTCQuestCompletionUI* ui;CThingNative* hero=PlayerManager->GetMainPlayer().GetPControlledCreature();
 if(hero->UsingComponents[7]&0x10000000){ComponentMap* map=&hero->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)252);ComponentEntry* end=map->Finish;ui=static_cast<CTCQuestCompletionUI*>(((void*)(it==end||it->first>252?end:it)->second));}
 {CWideString summary(L"");CCharString name("",-1);ui->Activate(CTCQuestCompletionUI::HERO_DIED,name,true,summary,true);}
 if(IsHeroControlledByPlayer())while(ui->IsActive())NewScriptFrame();
}
