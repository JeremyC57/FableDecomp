// Behaviour test for 0x0057846F CTCInventoryExperience::~CTCInventoryExperience(). It links the row's own object.
// From the code in Fable.exe: every component of the vector at +0xc is deleted through its slot 0 and erased; the pointers at +0x1c4, +0x1d8 and +0x1dc become 0; the members go in the reverse order of their declaration, then the base.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
template <> std::vector<CCharString>::~vector();                                               // 0x00414EA0
template <> std::vector<CEnginePrimitiveHandle>::~vector();                                    // 0x00440C40
template <> std::vector<NUISystem::CComponent*>::iterator std::vector<NUISystem::CComponent*>::erase(iterator position);   // 0x00485468
namespace NInventory { class CItem { public: ~CItem() { } long words[5]; }; }          // complete, for the destructor of the base
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x400];
static char* g_obj; static char g_log[2048]; static bool g_quiet;
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
// A stand-in of a base with bases of its own notes one line for all of them.
static void Instead(const char* what, const void* where) { g_log[0] = 0; Log(what, where); }
static char g_ran[128]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 126) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
struct Node { Node* next; Node* prev; };                        // a list's own node
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
template<> std::_List_base<CSliderAnimator, std::allocator<CSliderAnimator> >::~_List_base() { Log("list-", this); }
template<> std::_Rb_tree<CCharString, std::pair<CCharString const, unsigned long>, std::_Select1st<std::pair<CCharString const, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, unsigned long> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent *> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, SExpSpendUndo>, std::_Select1st<std::pair<EHeroAbility const, SExpSpendUndo> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, SExpSpendUndo> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, SExpSpendUndo>, std::_Select1st<std::pair<EHeroTrainableStatType const, SExpSpendUndo> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, SExpSpendUndo> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::vector<CCharString, std::allocator<CCharString> >::~vector() { Log("vector-", this); }
void Write1(std::vector<CCharString, std::allocator<CCharString> >* p) { delete p; }
template<> std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >::~vector() { Log("vector-", this); }
void Write2(std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >* p) { delete p; }
NInventory::CTCInventoryBase::~CTCInventoryBase() { Log("inventory-", this); g_quiet = true; }
void NInventory::CTCInventoryBase::AddCloseInventoryEvent() { Ran('P'); }
bool NInventory::CTCInventoryBase::AddItemToInventory(CThing &, bool, bool, long, bool) { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::AddItemToInventory(long, long, bool, bool, long, bool) { Ran('P'); return false; }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCInventoryExperience::CloseInventory() { Ran('D'); }
void CTCInventoryExperience::CloseInventoryInternal(bool) { Ran('D'); }
void CTCInventoryExperience::CloseInventoryInternalPC(bool) { Ran('D'); }
void NInventory::CTCInventoryBase::ConfiscateItems(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const &) { Ran('P'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
NUISystem::CComponent * NInventory::CTCInventoryBase::ConstructScreen(NUISystem::CComponent *) { Ran('P'); return 0; }
void NInventory::CTCInventoryBase::Copy(CTCBase const &) { Ran('P'); }
void NInventory::CTCInventoryBase::DecrementQuestCardItemSelection() { Ran('P'); }
void CTCInventoryExperience::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('D'); }
void CTCBase::FrameUpdate() { Ran('B'); }
CWideString NInventory::CTCInventoryBase::GetCategoryNameFromAssociation(CThing *) const { Ran('P'); return *(const CWideString*)g_blob; }
CCharString CTCInventoryExperience::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & NInventory::CTCInventoryBase::GetComponents() { Ran('P'); return *(std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >*)g_blob; }
float NInventory::CTCInventoryBase::GetContinuedCategoryRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetContinuedItemRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetInitialCategoryRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetInitialItemRepeatDelay() const { Ran('P'); return 0.0f; }
ETCInterfaceType CTCInventoryExperience::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
bool NInventory::CTCInventoryBase::GetInventoryGuildValidity() { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::GetInventoryShoppingValidity() { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::GetIsEnabled() const { Ran('P'); return false; }
void NInventory::CTCInventoryBase::GetItemDescription(CWideString &, long, bool) const { Ran('P'); }
CThing * NInventory::CTCInventoryBase::GetItemOfTypeInInventory(long) { Ran('P'); return 0; }
EPlayerMode CTCInventoryExperience::GetPlayerMode() const { Ran('D'); return (EPlayerMode)0; }
CWideString CTCInventoryExperience::GetScreenName() const { Ran('D'); return *(const CWideString*)g_blob; }
NHeroInformationScreens::EScreenType CTCInventoryExperience::GetScreenType() const { Ran('D'); return (NHeroInformationScreens::EScreenType)0; }
void CTCInventoryExperience::GlobalUpdate(bool) { Ran('D'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void NInventory::CTCInventoryBase::IncrementQuestCardItemSelection() { Ran('P'); }
void NInventory::CTCInventoryBase::InitialActivate() { Ran('P'); }
bool CTCInventoryExperience::IsComponentSerialisable() const { Ran('D'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool NHeroInformationScreens::CBase::IsInventoryScreen() const { Ran('P'); return false; }
bool CTCInventoryExperience::IsInventoryScreen() const { Ran('D'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCInventoryExperience::OnChangeCategory() { Ran('D'); }
void CTCInventoryExperience::OnCreate() { Ran('D'); }
void CTCBase::OnDie() { Ran('B'); }
void NInventory::CTCInventoryBase::OnInitialActivate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemAdded(long, bool, bool) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemDeselected(long, bool &) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemHighlighted(long) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemReturnedToInventory(CThing &) { Ran('P'); }
void CTCInventoryExperience::OnItemSelected(long, bool &) { Ran('D'); }
void NInventory::CTCInventoryBase::OnItemSelectedInHand(CThing &, bool &) { Ran('P'); }
void CTCInventoryExperience::OnKill() { Ran('D'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCInventoryExperience::OnSerialise(CPersistContext &, bool) { Ran('D'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void CTCInventoryExperience::OpenInventory() { Ran('D'); }
void CTCInventoryExperience::OpenInventoryInternal(bool) { Ran('D'); }
void CTCInventoryExperience::OpenInventoryInternalPC(bool) { Ran('D'); }
void CTCInventoryExperience::OpenInventoryOld() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessAugmentAction() { Ran('P'); }
void CTCInventoryExperience::ProcessButtonAHeld() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonAPressed() { Ran('P'); }
void CTCInventoryExperience::ProcessButtonAReleased() { Ran('D'); }
void CTCInventoryExperience::ProcessButtonBHeld() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonBPressed() { Ran('P'); }
void CTCInventoryExperience::ProcessButtonBReleased() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonWhitePressed() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonWhiteReleased() { Ran('P'); }
void CTCInventoryExperience::ProcessButtonXHeld() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonXPressed() { Ran('P'); }
void CTCInventoryExperience::ProcessButtonXReleased() { Ran('D'); }
void CTCInventoryExperience::ProcessButtonYHeld() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonYPressed() { Ran('P'); }
void CTCInventoryExperience::ProcessButtonYReleased() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessDPadDownReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadLeftReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadRightReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadUpReleased() { Ran('P'); }
void CTCInventoryExperience::ProcessInventoryInputDown() { Ran('D'); }
void CTCInventoryExperience::ProcessInventoryInputLeft() { Ran('D'); }
void CTCInventoryExperience::ProcessInventoryInputRight() { Ran('D'); }
void CTCInventoryExperience::ProcessInventoryInputUp() { Ran('D'); }
bool NInventory::CTCInventoryBase::ProcessQuestActivateAction() { Ran('P'); return false; }
void NInventory::CTCInventoryBase::ProcessTradeAction() { Ran('P'); }
void NInventory::CTCInventoryBase::RemoveAllConfiscatedItems() { Ran('P'); }
void NInventory::CTCInventoryBase::RemoveItemFromInventory(long, long) { Ran('P'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void NInventory::CTCInventoryBase::ReturnAllConfiscatedItems() { Ran('P'); }
void CTCInventoryExperience::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState) { Ran('D'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsCategory() { Ran('P'); }
void CTCInventoryExperience::UpdateMenuScrollButtonsItem() { Ran('D'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void NInventory::CTCInventoryBase::ProcessButtonYReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonYHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::CloseInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::OnChangeCategory() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputDown() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputLeft() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputRight() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputUp() { Ran('P'); }
void NInventory::CTCInventoryBase::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState) { Ran('P'); }
CWideString::CWideString(const CWideString&) { }
void NInventory::CTCInventoryBase::GlobalUpdate(bool) { Ran('P'); }
bool NInventory::CTCInventoryBase::IsComponentSerialisable() const { Ran('P'); return false; }
void NInventory::CTCInventoryBase::OnCreate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnKill() { Ran('P'); }
void NInventory::CTCInventoryBase::OnSerialise(CPersistContext &, bool) { Ran('P'); }
void NInventory::CTCInventoryBase::OpenInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsItem() { Ran('P'); }
CCharString::CCharString(const CCharString&) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
struct Component { virtual void* Delete(unsigned flags) { CHECK(flags == 1); sprintf(g_log + strlen(g_log), "component%ld ", number); return this; } long number; } g_components[2];      // slot 0 deletes
template<> std::vector<NUISystem::CComponent*>::iterator std::vector<NUISystem::CComponent*>::erase(iterator position)
{
    Log("erase", this); memmove(position, position + 1, (char*)_M_finish - (char*)(position + 1)); --_M_finish; return position;
}
void WriteErase(std::vector<NUISystem::CComponent*>* p) { p->erase(p->begin()); }
static unsigned char g_object[0x400];
static void Destroy() { g_log[0] = 0; g_quiet = false; ((CTCInventoryExperience*)g_object)->CTCInventoryExperience::~CTCInventoryExperience(); }
int main()
{
    g_obj = (char*)g_object;
    void* list[3] = { &g_components[0], &g_components[1], 0 }; g_components[0].number = 1; g_components[1].number = 2;
    At<void*>(g_object, 0xc) = list; At<void*>(g_object, 0x10) = list + 2; At<void*>(g_object, 0x14) = list + 3;
    At<void*>(g_object, 0x1c4) = At<void*>(g_object, 0x1d8) = At<void*>(g_object, 0x1dc) = g_blob;
    Destroy();
    CHECK(strcmp(g_log, "component1 erasec component2 erasec vector-248 tree-230 tree-224 list-1a4 vector-194 vector-188 vector-17c vector-170 vector-164 vector-158 tree-14c tree-140 tree-134 inventory-0 ") == 0);
    CHECK(At<void*>(g_object, 0x1c4) == 0 && At<void*>(g_object, 0x1d8) == 0 && At<void*>(g_object, 0x1dc) == 0 && At<void*>(g_object, 0x10) == list);
    memset(g_object, 0, sizeof g_object); Destroy();
    CHECK(strcmp(g_log, "vector-248 tree-230 tree-224 list-1a4 vector-194 vector-188 vector-17c vector-170 vector-164 vector-158 tree-14c tree-140 tree-134 inventory-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("0057846f_TEST PASS\n");
    return 0;
}
