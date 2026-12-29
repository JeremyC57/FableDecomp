// CTCInventoryClothing::CreateMenuDesc(const CCharString& descriptionSymbol) -- create the description component from its UI definition ("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF"), set its text to the game text bank's entry for the symbol, and return it counted
// Grade: RELOCATION_MATCH -- the shared engine/CCountedPointer.h in place of the parked local CCountedPointer stand-in (declared-only ctor/copy/dtor): with the real inline bodies in this size TU VC7.1 still calls 0x00429C15 / 0x00428928 / 0x004291DE out of line and the component pointer now lands straight in esi (parked residue 137v135 closed; 11 parked grades tried other forms)
// Leaf: ?CreateMenuDesc@CTCInventoryClothing@@AAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@ABVCCharString@@@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005b358c, 135 bytes, thiscall, `ret 8` (hidden CCountedPointer result + symbol), ebp frame
//   in a size-optimised TU (unaligned address, `leave`).
// Identity (proven): Ego_r.pdb / FableWin.pdb ?CreateMenuDesc@CTCInventoryClothing@@AAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@ABVCCharString@@@Z
//   (private); the definition string "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF" and the caller the CTCInventoryClothing slot-77 screen builder 0x005B76D1 (six calls).
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, NUISystem::CManager::CreateComponent(const CCharString&, bool) 0x0041DB1D, CCountedPointer<CComponent>
//   (CComponent*) 0x00429C15 / copy 0x00428928 / ~CCountedPointer 0x004291DE, NGameText::CDataBank::GetTextBySymbol 0x009C95E0,
//   ~CWideString 0x0099B510; the component's SetValue(const CWideString&, bool, bool) vtable slot 144 (+0x240); global
//   CMainGameComponent::Get() 0x013B86A0 (Ego_r.pdb CMainGameComponent::PTextBank +0x14).
// Shape (family L013): `#pragma optimize("s", on)`; the definition string goes through the implicit
//   const char* -> const CCharString& conversion (the temporary's address is reloaded for the push); the text bank is
//   read into a local before the call; the CWideString temporary is homed on the symbol's argument slot.
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (engine/CCountedPointer.h).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#pragma optimize("s", on)
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CText.h"

CCountedPointer<NUISystem::CComponent> CTCInventoryClothing::CreateMenuDesc(const CCharString& descriptionSymbol)
{
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> description(manager->CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF", false));
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    static_cast<NUISystem::CText*>(description.Get())->SetValue(bank.GetTextBySymbol(descriptionSymbol), true, true);
    return description;
}
