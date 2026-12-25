// Behaviour test for 0x004E7D7B CTCInventoryClothing::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the calls that the function makes, in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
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
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_PROCESSBUTTONARELEASED
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ACTIVATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_HISCREEN
class CEnginePrimitivePrepareInfo;
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryClothing.h"
template <> std::map<EClothingSuitPart, long>::map();                                // 0x004DF7FF
template <> std::map<long, CEnginePrimitiveHandle>::map();                           // 0x004E76DF
template <> std::map<NUISystem::CComponent*, long>::map();                           // 0x004DF81D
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
// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran: B = CTCBase, P = another base, D = the class's own.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
template<> std::map<long, CEnginePrimitiveHandle, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >::map() : _M_t(std::less<long>(), std::allocator<std::pair<long const, CEnginePrimitiveHandle> >()) { Log("map+", this); }
void Write1() { new (g_blob) std::map<long, CEnginePrimitiveHandle, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >; }
template<> std::map<NUISystem::CComponent *, long, std::less<NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *const, long> > >::map() : _M_t(std::less<NUISystem::CComponent *>(), std::allocator<std::pair<NUISystem::CComponent *const, long> >()) { Log("map+", this); }
void Write2() { new (g_blob) std::map<NUISystem::CComponent *, long, std::less<NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *const, long> > >; }
template<> std::map<EClothingSuitPart, long, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, long> > >::map() : _M_t(std::less<EClothingSuitPart>(), std::allocator<std::pair<EClothingSuitPart const, long> >()) { Log("map+", this); }
void Write3() { new (g_blob) std::map<EClothingSuitPart, long, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, long> > >; }
NHeroInformationScreens::CBase::CBase() { Log("screen+", this); }
NInventory::CTCInventoryBase::CTCInventoryBase(CThing& thing) : CTCBase(thing) { Instead("inventory+", this); }
template<> std::_Rb_tree<long, std::pair<long const, CEnginePrimitiveHandle>, std::_Select1st<std::pair<long const, CEnginePrimitiveHandle> >, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, long>, std::_Select1st<std::pair<NUISystem::CComponent *const, long> >, std::less<NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *const, long> > >::~_Rb_tree() { Log("tree-", this); }
template<> std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, long>, std::_Select1st<std::pair<EClothingSuitPart const, long> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, long> > >::~_Rb_tree() { Log("tree-", this); }
CTCInventoryClothing::~CTCInventoryClothing() { Log("own-", this); g_quiet = true; }
void NInventory::CTCInventoryBase::AddCloseInventoryEvent() { Ran('P'); }
bool NInventory::CTCInventoryBase::AddItemToInventory(CThing &, bool, bool, long, bool) { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::AddItemToInventory(long, long, bool, bool, long, bool) { Ran('P'); return false; }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCInventoryClothing::CloseInventory() { Ran('D'); }
void NInventory::CTCInventoryBase::ConfiscateItems(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const &) { Ran('P'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
NUISystem::CComponent * CTCInventoryClothing::ConstructScreen(NUISystem::CComponent *) { Ran('D'); return 0; }
void NInventory::CTCInventoryBase::Copy(CTCBase const &) { Ran('P'); }
void NInventory::CTCInventoryBase::DecrementQuestCardItemSelection() { Ran('P'); }
void CTCInventoryClothing::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('D'); }
void CTCBase::FrameUpdate() { Ran('B'); }
CWideString NInventory::CTCInventoryBase::GetCategoryNameFromAssociation(CThing *) const { Ran('P'); return *(const CWideString*)g_blob; }
CCharString CTCInventoryClothing::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & NInventory::CTCInventoryBase::GetComponents() { Ran('P'); return *(std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >*)g_blob; }
float NInventory::CTCInventoryBase::GetContinuedCategoryRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetContinuedItemRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetInitialCategoryRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetInitialItemRepeatDelay() const { Ran('P'); return 0.0f; }
std::vector<long, std::allocator<long> > const & CTCInventoryClothing::GetInitialItems() const { Ran('D'); return *(std::vector<long, std::allocator<long> > const*)g_blob; }
ETCInterfaceType CTCInventoryClothing::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
bool NInventory::CTCInventoryBase::GetInventoryGuildValidity() { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::GetInventoryShoppingValidity() { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::GetIsEnabled() const { Ran('P'); return false; }
void CTCInventoryClothing::GetItemDescription(CWideString &, long, bool) const { Ran('D'); }
CThing * NInventory::CTCInventoryBase::GetItemOfTypeInInventory(long) { Ran('P'); return 0; }
EPlayerMode CTCInventoryClothing::GetPlayerMode() const { Ran('D'); return (EPlayerMode)0; }
CWideString CTCInventoryClothing::GetScreenName() const { Ran('D'); return *(const CWideString*)g_blob; }
NHeroInformationScreens::EScreenType CTCInventoryClothing::GetScreenType() const { Ran('D'); return (NHeroInformationScreens::EScreenType)0; }
void CTCInventoryClothing::GlobalUpdate(bool) { Ran('D'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void NInventory::CTCInventoryBase::IncrementQuestCardItemSelection() { Ran('P'); }
void NInventory::CTCInventoryBase::InitialActivate() { Ran('P'); }
bool NInventory::CTCInventoryBase::IsComponentSerialisable() const { Ran('P'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool NHeroInformationScreens::CBase::IsInventoryScreen() const { Ran('P'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCInventoryClothing::OnChangeCategory() { Ran('D'); }
void CTCInventoryClothing::OnCreate() { Ran('D'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCInventoryClothing::OnInitialActivate() { Ran('D'); }
void CTCInventoryClothing::OnItemAdded(long, bool, bool) { Ran('D'); }
void CTCInventoryClothing::OnItemDeselected(long, bool &) { Ran('D'); }
void CTCInventoryClothing::OnItemHighlighted(long) { Ran('D'); }
void NInventory::CTCInventoryBase::OnItemReturnedToInventory(CThing &) { Ran('P'); }
void CTCInventoryClothing::OnItemSelected(long, bool &) { Ran('D'); }
void NInventory::CTCInventoryBase::OnItemSelectedInHand(CThing &, bool &) { Ran('P'); }
void CTCInventoryClothing::OnKill() { Ran('D'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCInventoryClothing::OnSerialise(CPersistContext &, bool) { Ran('D'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void CTCInventoryClothing::OpenInventory() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessAugmentAction() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAPressed() { Ran('P'); }
void CTCInventoryClothing::ProcessButtonAReleased() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonBHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBPressed() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonWhitePressed() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonWhiteReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXPressed() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonYHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonYPressed() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonYReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadDownReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadLeftReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadRightReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessDPadUpReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputDown() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputLeft() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputRight() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputUp() { Ran('P'); }
bool NInventory::CTCInventoryBase::ProcessQuestActivateAction() { Ran('P'); return false; }
void NInventory::CTCInventoryBase::ProcessTradeAction() { Ran('P'); }
void NInventory::CTCInventoryBase::RemoveAllConfiscatedItems() { Ran('P'); }
void CTCInventoryClothing::RemoveItemFromInventory(long, long) { Ran('D'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void NInventory::CTCInventoryBase::ReturnAllConfiscatedItems() { Ran('P'); }
void NInventory::CTCInventoryBase::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState) { Ran('P'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsCategory() { Ran('P'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsItem() { Ran('P'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::InitialActivate() { Ran('B'); }
void CTCBase::OnCreate() { Ran('B'); }
void NInventory::CTCInventoryBase::OnItemAdded(long, bool, bool) { Ran('P'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void NInventory::CTCInventoryBase::RemoveItemFromInventory(long, long) { Ran('P'); }
NUISystem::CComponent * NInventory::CTCInventoryBase::ConstructScreen(NUISystem::CComponent *) { Ran('P'); return 0; }
void NInventory::CTCInventoryBase::GetItemDescription(CWideString &, long, bool) const { Ran('P'); }
void NInventory::CTCInventoryBase::OnChangeCategory() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::CloseInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::GlobalUpdate(bool) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemDeselected(long, bool &) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemHighlighted(long) { Ran('P'); }
void NInventory::CTCInventoryBase::OpenInventory() { Ran('P'); }
CCharString::CCharString(const CCharString&) { }
CWideString::CWideString(const CWideString&) { }
template<> std::vector<std::pair<EClothingSuitPart, NUISystem::CComponent *>, std::allocator<std::pair<EClothingSuitPart, NUISystem::CComponent *> > >::~vector() { Log("vector-", this); }
void Write4(std::vector<std::pair<EClothingSuitPart, NUISystem::CComponent *>, std::allocator<std::pair<EClothingSuitPart, NUISystem::CComponent *> > >* p) { delete p; }
NHeroInformationScreens::CBase::~CBase() { }
NInventory::CTCInventoryBase::~CTCInventoryBase() { Log("inventory-", this); g_quiet = true; }
CWideString::~CWideString() { Log("wide-", this); }
void NInventory::CTCInventoryBase::OnCreate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnInitialActivate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnKill() { Ran('P'); }
void NInventory::CTCInventoryBase::OnSerialise(CPersistContext &, bool) { Ran('P'); }
template<> std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >::~vector() { Log("vector-", this); }
void Write5(std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >* p) { delete p; }
template<> std::vector<NInventory::CCategory, std::allocator<NInventory::CCategory> >::~vector() { Log("vector-", this); }
void Write6(std::vector<NInventory::CCategory, std::allocator<NInventory::CCategory> >* p) { delete p; }
CCharString::~CCharString() { Log("string-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(sizeof(CTCInventoryClothing)); memset(p, 0xAB, sizeof(CTCInventoryClothing)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCInventoryClothing* component = new (p) CTCInventoryClothing(thing);
    g_log[0] = 0; g_quiet = false;
    component->~CTCInventoryClothing();                                          // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "own-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    g_quiet = false; g_log[0] = 0; memset(p, 0xAB, sizeof(CTCInventoryClothing)); component = new (p) CTCInventoryClothing(thing);
    g_log[0] = 0; g_quiet = false;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "own-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("AUTO_TINY_004e7d7b_TEST PASS\n");
    return 0;
}
