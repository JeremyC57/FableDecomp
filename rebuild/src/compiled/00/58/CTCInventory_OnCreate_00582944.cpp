// CTCInventory::OnCreate() -- registers the inventory screen with the GUI manager, sets the inventory def from the owner's creature
// sub-def (CCreatureDef::Inventory), runs the base OnCreate and clears quick-access assignment and the flash state
// Leaf: ?OnCreate@CTCInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00582944, 137 bytes; frame-pointer size TU (`#pragma optimize("y", off)` +
//   `optimize("s", on)`), no EH frame.
// Port (agentDEF61 2026-12-08, run oncreate, D60-6): off the local CTCInventory / CTCInventoryBase / CThing / CDefClassBase / dtor-less
//   CDefPointer model onto engine/CTCInventory.h (complete class), engine/CThing.h (GetPBaseDef, the by-value def pointer copy at
//   ParentThing +0x70), engine/CDefClassBase_GetSubDef.h (GetSubDef<CCreatureDef>, called out of line at 0x00485815: the shared template
//   body visible but kept out of line by FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, 0x0066BC10's device, so VC7.1 knows the sub-def
//   slot does not escape and keeps it in edi across the later calls as retail does; declaration-only reloads it from [ebp-4]),
//   engine/CCreatureDef.h (DIALOGUEVOICES + SCREENINVENTORIES: Inventory +0x78; STATGETTYPENAME for the GetSubDef body), the base's
//   CTCINVENTORYBASE_ONCREATE opt-in (OnCreate / SetPDef, PDB spellings), engine/CDefPointer.h, engine/CPlayerGui.h and
//   engine/NHeroInformationScreens_CManager.h. Precedent: the landed CTCInventoryQuests::OnCreate 0x0061A6A0.
//   Retail's final sub-def release `dec [edi+4] ; jne` with no null test (0x005829BD) is the ordinary CDefPointer destructor: the
//   pointer is dereferenced first (`push [edi+78h]`, 0x0058299C), and VC7.1 then drops the destructor's null test and its dead zero
//   store. The temporary def pointer's release keeps its test (0x00582989).
//   +0x1CE is CTCInventory::QuickAccessFlashState (Ego_r layout; it was the local QuickAccessAssignPending).
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCINVENTORYBASE_ONCREATE
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_CCREATUREDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER_REFERENCE   // NF300: the PDB reference form (0x0066EB11)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CInventoryDef.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventory.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCInventory::OnCreate()
{
    CPlayerGui::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> p_creature_def;
    ParentThing->GetPBaseDef()->GetSubDef(&p_creature_def);
    SetPDef(p_creature_def->Inventory);
    NInventory::CTCInventoryBase::OnCreate();
    SetQuickAccessAssign(false);
    QuickAccessFlashState = false;
}
