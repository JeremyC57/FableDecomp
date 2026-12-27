// Behaviour test for 0x00606F80 CTCInventoryMap::~CTCInventoryMap(). It links the row's own object.
// From the code in Fable.exe: without the flag at +0x240 every component of the vector at +0xc is deleted through its slot 0 and the vector is emptied; the pointers at +0x188 and +0x214 become 0; the members go in the reverse order of their declaration, then the base.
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
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYMAP_LOGBOOK
#define FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS
#define FABLE_RETAIL_VT_CTCINVENTORYMAP
class CThing;
#include "engine/CRegion.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CTCInventoryMap.h"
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
CCharString::~CCharString() { Log("string-", this); }
NInventory::CTCInventoryBase::~CTCInventoryBase() { Log("inventory-", this); g_quiet = true; }
CWideString::~CWideString() { Log("wide-", this); }
void NInventory::CTCInventoryBase::AddCloseInventoryEvent() { Ran('P'); }
bool NInventory::CTCInventoryBase::AddItemToInventory(CThing &, bool, bool, long, bool) { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::AddItemToInventory(long, long, bool, bool, long, bool) { Ran('P'); return false; }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCInventoryMap::CloseInventory() { Ran('D'); }
void NInventory::CTCInventoryBase::ConfiscateItems(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const &) { Ran('P'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
NUISystem::CComponent * CTCInventoryMap::ConstructScreen(NUISystem::CComponent *) { Ran('D'); return 0; }
void CTCInventoryMap::Copy(CTCBase const &) { Ran('D'); }
void NInventory::CTCInventoryBase::DecrementQuestCardItemSelection() { Ran('P'); }
void CTCInventoryMap::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('D'); }
void CTCInventoryMap::FrameUpdate() { Ran('D'); }
CWideString NInventory::CTCInventoryBase::GetCategoryNameFromAssociation(CThing *) const { Ran('P'); return *(const CWideString*)g_blob; }
CCharString CTCInventoryMap::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & NInventory::CTCInventoryBase::GetComponents() { Ran('P'); return *(std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >*)g_blob; }
float NInventory::CTCInventoryBase::GetContinuedCategoryRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetContinuedItemRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetInitialCategoryRepeatDelay() const { Ran('P'); return 0.0f; }
float NInventory::CTCInventoryBase::GetInitialItemRepeatDelay() const { Ran('P'); return 0.0f; }
ETCInterfaceType CTCInventoryMap::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
bool NInventory::CTCInventoryBase::GetInventoryGuildValidity() { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::GetInventoryShoppingValidity() { Ran('P'); return false; }
bool NInventory::CTCInventoryBase::GetIsEnabled() const { Ran('P'); return false; }
void NInventory::CTCInventoryBase::GetItemDescription(CWideString &, long, bool) const { Ran('P'); }
CThing * NInventory::CTCInventoryBase::GetItemOfTypeInInventory(long) { Ran('P'); return 0; }
EPlayerMode CTCInventoryMap::GetPlayerMode() const { Ran('D'); return (EPlayerMode)0; }
CWideString CTCInventoryMap::GetScreenName() const { Ran('D'); return *(const CWideString*)g_blob; }
NHeroInformationScreens::EScreenType CTCInventoryMap::GetScreenType() const { Ran('D'); return (NHeroInformationScreens::EScreenType)0; }
void NInventory::CTCInventoryBase::GlobalUpdate(bool) { Ran('P'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCInventoryMap::HasFrameUpdate() const { Ran('D'); return false; }
void NInventory::CTCInventoryBase::IncrementQuestCardItemSelection() { Ran('P'); }
void NInventory::CTCInventoryBase::InitialActivate() { Ran('P'); }
bool NInventory::CTCInventoryBase::IsComponentSerialisable() const { Ran('P'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool NHeroInformationScreens::CBase::IsInventoryScreen() const { Ran('P'); return false; }
bool CTCInventoryMap::IsInventoryScreen() const { Ran('D'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCInventoryMap::OnChangeCategory() { Ran('D'); }
void CTCInventoryMap::OnCreate() { Ran('D'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCInventoryMap::OnInitialActivate() { Ran('D'); }
void NInventory::CTCInventoryBase::OnItemAdded(long, bool, bool) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemDeselected(long, bool &) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemHighlighted(long) { Ran('P'); }
void NInventory::CTCInventoryBase::OnItemReturnedToInventory(CThing &) { Ran('P'); }
void CTCInventoryMap::OnItemSelected(long, bool &) { Ran('D'); }
void NInventory::CTCInventoryBase::OnItemSelectedInHand(CThing &, bool &) { Ran('P'); }
void CTCInventoryMap::OnKill() { Ran('D'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCInventoryMap::OnSerialise(CPersistContext &, bool) { Ran('D'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void CTCInventoryMap::OpenInventory() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessAugmentAction() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAPressed() { Ran('P'); }
void CTCInventoryMap::ProcessButtonAReleased() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessButtonBHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBPressed() { Ran('P'); }
void CTCInventoryMap::ProcessButtonBReleased() { Ran('D'); }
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
void CTCInventoryMap::ProcessInventoryInputDown() { Ran('D'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputLeft() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputRight() { Ran('P'); }
void CTCInventoryMap::ProcessInventoryInputUp() { Ran('D'); }
bool NInventory::CTCInventoryBase::ProcessQuestActivateAction() { Ran('P'); return false; }
void NInventory::CTCInventoryBase::ProcessTradeAction() { Ran('P'); }
void NInventory::CTCInventoryBase::RemoveAllConfiscatedItems() { Ran('P'); }
void NInventory::CTCInventoryBase::RemoveItemFromInventory(long, long) { Ran('P'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void NInventory::CTCInventoryBase::ReturnAllConfiscatedItems() { Ran('P'); }
void NInventory::CTCInventoryBase::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState) { Ran('P'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsCategory() { Ran('P'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsItem() { Ran('P'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
template<> void std::_Rb_tree<long, std::pair<long const, CRegion>, std::_Select1st<std::pair<long const, CRegion> >, std::less<long>, std::allocator<std::pair<long const, CRegion> > >::_M_erase(std::_Rb_tree_node<std::pair<long const, CRegion> > * node) { CHECK(node == (void*)0x77); Log("erase", this); }
template<> void std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, NUISystem::CComponent *>, std::_Select1st<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, NUISystem::CComponent *> >, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory>, std::allocator<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, NUISystem::CComponent *> > >::_M_erase(std::_Rb_tree_node<std::pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, NUISystem::CComponent *> > * node) { CHECK(node == (void*)0x77); Log("erase", this); }
NUISystem::CComponent * NInventory::CTCInventoryBase::ConstructScreen(NUISystem::CComponent *) { Ran('P'); return 0; }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCBase::FrameUpdate() { Ran('B'); }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void NInventory::CTCInventoryBase::ProcessButtonAReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBReleased() { Ran('P'); }
CCharString::CCharString(const CCharString&) { }
CWideString::CWideString(const CWideString&) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
void NInventory::CTCInventoryBase::CloseInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::Copy(CTCBase const &) { Ran('P'); }
void NInventory::CTCInventoryBase::OnChangeCategory() { Ran('P'); }
void NInventory::CTCInventoryBase::OnCreate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnInitialActivate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnKill() { Ran('P'); }
void NInventory::CTCInventoryBase::OnSerialise(CPersistContext &, bool) { Ran('P'); }
void NInventory::CTCInventoryBase::OpenInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputDown() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputUp() { Ran('P'); }
struct Component { virtual void* Delete(unsigned flags) { CHECK(flags == 1); sprintf(g_log + strlen(g_log), "component%ld ", number); return this; } long number; } g_components[2];      // slot 0 deletes
static unsigned char* g_field;
static TreeNode* Head() { TreeNode* n = (TreeNode*)calloc(1, 0x80); n->parent = (TreeNode*)0x77; n->left = n->right = n; return n; }
static void Two(int offset, int size)          // a vector with two elements
{
    char* start = (char*)calloc(2, size); At<char*>(g_field, offset) = start; At<char*>(g_field, offset + 4) = At<char*>(g_field, offset + 8) = start + 2 * size;
}
static unsigned char g_object[0x400];
static void Destroy() { g_log[0] = 0; g_quiet = false; ((CTCInventoryMap*)g_object)->CTCInventoryMap::~CTCInventoryMap(); }
int main()
{
    g_obj = (char*)g_object;
    void* list[4] = { &g_components[0], 0, &g_components[1] }; g_components[0].number = 1; g_components[1].number = 2; g_field = g_object;
    At<TreeNode*>(g_object, 0x218) = Head(); At<long>(g_object, 0x21c) = 1;                     // a map with something in it
    At<TreeNode*>(g_object, 0x144) = Head(); At<long>(g_object, 0x148) = 1;                     // a map with something in it
    { Node* n = (Node*)malloc(0x10); n->next = n->prev = n; At<Node*>(g_object, 0x24c) = n; }
    Two(0x150, 4);
    Two(0x15c, 4);
    Two(0x168, 4);
    Two(0x18c, 28);
    At<void*>(g_object, 0xc) = list; At<void*>(g_object, 0x10) = list + 3; At<void*>(g_object, 0x14) = list + 4;
    At<bool>(g_object, 0x240) = false; At<void*>(g_object, 0x188) = At<void*>(g_object, 0x214) = g_blob;
    Destroy();
    CHECK(strcmp(g_log, "component1 component2 erase218 string-local string-local wide-local wide-local wide-local wide-local wide-local wide-local erase144 inventory-0 ") == 0 && At<void*>(g_object, 0x10) == list); CHECK(At<void*>(g_object, 0x188) == 0 && At<void*>(g_object, 0x214) == 0);
    memset(g_object, 0, sizeof g_object);                          // as an inventory screen: the components stay
    At<TreeNode*>(g_object, 0x218) = Head(); At<long>(g_object, 0x21c) = 1;                     // a map with something in it
    At<TreeNode*>(g_object, 0x144) = Head(); At<long>(g_object, 0x148) = 1;                     // a map with something in it
    { Node* n = (Node*)malloc(0x10); n->next = n->prev = n; At<Node*>(g_object, 0x24c) = n; }
    Two(0x150, 4);
    Two(0x15c, 4);
    Two(0x168, 4);
    Two(0x18c, 28);
    At<void*>(g_object, 0xc) = list; At<void*>(g_object, 0x10) = list + 3; At<void*>(g_object, 0x14) = list + 4;
    At<bool>(g_object, 0x240) = true; At<void*>(g_object, 0x188) = At<void*>(g_object, 0x214) = g_blob;
    Destroy();
    CHECK(strcmp(g_log, "erase218 string-local string-local wide-local wide-local wide-local wide-local wide-local wide-local erase144 inventory-0 ") == 0 && At<void*>(g_object, 0x10) == list + 3); CHECK(At<void*>(g_object, 0x188) == 0 && At<void*>(g_object, 0x214) == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("00606f80_TEST PASS\n");
    return 0;
}
