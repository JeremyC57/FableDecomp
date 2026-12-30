// CTCInventory::CreateEditBoxActions(NUISystem::CComponent* parent, const CCharString& buttonName, const CCharString& editBoxName, const CWideString& text, bool password, const CWideString& allowedCharacters) -- configure the named edit box (password flag, 25-character limit, text, inactive, allowed characters), give it an Enter action (type 3019), give the named button a left-click action of each type (the 3018 one carries the edit box as its parameter) and the Enter action as its back action, and remember the edit box
// Leaf: ?CreateEditBoxActions@CTCInventory@@QAEXPAVCComponent@NUISystem@@ABVCCharString@@1ABVCWideString@@_N2@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0058301A, 321 bytes, `ret 18h`. Size TU with a frame pointer:
//   `#pragma optimize("y", off)` + `("s", on)` [the size pragma alone gives the frame] (`leave`, `pop ecx` after operator new). No /EHsc (the two counted
//   pointers are destroyed with plain calls).
// Identity: Ego_r.pdb ?CreateEditBoxActions@CTCInventory@@QAEXPAVCComponent@NUISystem@@ABVCCharString@@1ABVCWideString@@_N2@Z
//   (the parked spellings took three longs for the last three parameters: wrong).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (FindChild's by-value argument); CComponent::FindChild
//   (slot 3, Ego_r ?FindChild@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z); the CEditBox virtuals SetPasswordBox (152),
//   SetMaxLength (153), SetText (143), SetActive (150), SetAllowedCharacters (154), AddActionOnEnter (148); operator new
//   0x00BFEA1A; NUISystem::CAction::CAction 0x0042BE50; CCountedPointer<CAction>(CAction*) 0x0042AA29 / ReleaseData 0x00429160;
//   list<CActionParam*>::push_back 0x0042B646; CComponent::AddActionOnLeftClicked (slot 71) and AddActionOnBack (slot 68)
//   on the button; list<CEditBox*>::push_back 0x005939EE.
// Slots: CEditBox's own block 142..155 follows the Ego_r.pdb definition order of its 16 virtuals against the retail
//   addresses of vtable 0x01246B8C (GetText 0x00540CF0 .. SetForbiddenCharacters 0x00540D40; SetText 143 and
//   AddActionOnEnter 148 are landed under those names); CComponent's slots 66..71 (AddAction, AddActionOnSelected,
//   AddActionOnBack, AddPreAction, AddActionOnInactive, AddActionOnLeftClicked) are the empty `ret 4` stubs
//   0x0052EFF0..0x0052F040 in the Ego_r.pdb order (66 / 67 / 71 agree with the landed CComponent models). The other
//   slots are layout-only fillers (the landed CEditBox::Initialise 0x00540620 spelling).
// The two push_backs are STLport `insert(end(), x)` bodies (`mov edx,[ecx]` = the sentinel, no `_M_next` load):
//   Ego_r.pdb CAction::UIActionParams is list<NUISystem::CActionParam*> and CTCInventory::EditBoxes list<NUISystem::CEditBox*>.
// Shape (chunk 859): one `editBox` variable, as the source would have it; the two STLport list push_backs (0x005939EE for
//   EditBoxes, 0x0042B646 for UIActionParams) have their BODIES in this TU as retail's TU had them from _list.h (push_back =
//   insert(end(), x), kept out of line; insert -> _M_create_node, allocator malloc, placement copy, link). With the body visible
//   VC7.1 knows the callee keeps no pointer to its argument, so `editBox` is not treated as aliased memory: its home store (the
//   dead editBoxName slot [ebp+10h], for the push_back's reference) floats to just before the first virtual call instead of
//   following `mov esi,eax`, and the calls go through the register without reloads (declaration-only push_back: 331 bytes with
//   a reload before every call, or the 2-line store residue with a second register copy; chunks 612/757/840/844/847, 50
//   attempts). The CActionParam conversion of editBox needs no null test (VC7.1 drops it after the virtual calls on the same
//   register); its temporary is homed in the dead `parent` slot [ebp+8].
// Layout: engine/CTCInventory.h (EditBoxes +0x144, opaque) through the layout-rename include; CComponent = CUIInterface
//   (+0) + CObserver (+4, 0x14 bytes) + CActionParam (+0x18) as the landed CEditBox::Initialise; CAction as there.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/CTCInventory.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_EActionType.h"
#include "engine/NUISystem_CEditBox.h"
#pragma optimize("s", on)

void CTCInventory::CreateEditBoxActions(NUISystem::CComponent* parent, const CCharString& buttonName,
                                        const CCharString& editBoxName, const CWideString& text, bool password,
                                        const CWideString& allowedCharacters)
{
    NUISystem::CEditBox* editBox = static_cast<NUISystem::CEditBox*>(parent->FindChild(editBoxName));
    editBox->SetPasswordBox(password);
    editBox->SetMaxLength(0x19);
    editBox->SetText(text);
    editBox->SetActive(false);
    editBox->SetAllowedCharacters(allowedCharacters);
    CCountedPointer<NUISystem::CAction> enter(new NUISystem::CAction);
    enter->ActionType = NUISystem::UI_ACTION_TYPE_DEACTIVATE_EDITBOX;
    editBox->AddActionOnEnter(enter);
    NUISystem::CComponent* button = parent->FindChild(buttonName);
    CCountedPointer<NUISystem::CAction> edit(new NUISystem::CAction);
    edit->ActionType = NUISystem::UI_ACTION_TYPE_ACTIVATE_EDITBOX;
    edit->UIActionParams.push_back(editBox);
    button->AddActionOnLeftClicked(enter);
    button->AddActionOnLeftClicked(edit);
    button->AddActionOnBack(enter);
    EditBoxes.push_back(editBox);
}
