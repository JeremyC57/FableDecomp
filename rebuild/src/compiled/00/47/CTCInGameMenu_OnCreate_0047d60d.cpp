// CTCInGameMenu::OnCreate @ 0x0047d60d  (__fastcall, void, 59 bytes)
//
// Genuine VC7.1 (cl /c /O2 /Oy /W3) reconstruction -- byte-exact vs retail
// (the two call rel32 operands are relocation-masked). Frame pointers are
// forced on (retail keeps push ebp/leave) via #pragma optimize("y",off);
// size optimization ("s",on) reproduces the `and [ebp-4],0` zero-init idiom.
//
// The body is the classic inlined intrusive-counted-pointer pattern:
//   * a zero-initialised counted-pointer local `h` (holds the object ptr),
//   * a getter that fills it: this->field4->provider70->GetHeld(&h)
//     (ecx = this->field4->[+0x70]; &h pushed),
//   * a member call consuming the held object's +0xa8 field:
//     this->SetPDef(o->fieldA8)  (ecx = this),
//   * the inlined counted-pointer release: --o->refs; if it hit zero, call the
//     object's virtual slot 1 (vtbl[+4]) -> `dec [esi+4]; jne; mov eax,[esi];
//     mov ecx,esi; call [eax+4]`.
// Caching h.obj into the local `o` and using it for BOTH the apply argument and
// the release is what makes cl keep the object live in esi (this stays in edi)
// across the apply call, matching the retail register allocation exactly.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   agentNF15: the held object is the owner's CCreatureDef sub-def: GetHeld = CDefClassBase::GetSubDef<CCreatureDef> 0x00485815
//   (Ego_r.pdb ??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z) on the thing's def +0x70.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0047d60d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnCreate@CTCInGameMenu@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#define FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
#define FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME
#define FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
#define FABLE_RETAIL_CTCINGAMEMENU_VSLOTS
#define FABLE_RETAIL_MENU_CLEANUP_PASS33
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
void CTCInGameMenu::OnCreate()
{
    CDefPointer<const CCreatureDef> creature;
    GetParentThing().PeekBaseDef().GetSubDef(&creature);
    SetPDef(creature->InGameMenuScreen);
}
