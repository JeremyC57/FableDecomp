// Behaviour test for 0x0057832D CTCInventoryExperience::CTCInventoryExperience(CThing&). It links the row's own object, runs the constructor, calls every function of the class table and deletes the object.
// Expected values from Fable.exe: the calls that the constructor makes and the bytes that it writes; the owner of each slot of the class table 0x0124F11C; the calls of the
// deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset of the object.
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
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
template<> std::map<CCharString, unsigned long>::map();                                        // 0x00579B0A
template<> std::map<EHeroTrainableStatType, SExpSpendUndo>::map();                             // 0x0057A0E8
template<> std::map<EHeroAbility, SExpSpendUndo>::map();                                       // 0x0057A106
template<> std::map<EHeroTrainableStatType, NUISystem::CComponent*>::map();                    // 0x0057986E
template<> std::map<EHeroAbility, NUISystem::CComponent*>::map();                              // 0x00579842
template<> std::list<CSliderAnimator>::list(const std::allocator<CSliderAnimator>&);           // 0x005792BF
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
template<> std::list<CSliderAnimator, std::allocator<CSliderAnimator> >::list(const std::allocator<CSliderAnimator>& a) : std::_List_base<CSliderAnimator, std::allocator<CSliderAnimator> >(a) { Log("list+", this); }
void Write1() { new (g_blob) std::list<CSliderAnimator, std::allocator<CSliderAnimator> >; }
template<> std::map<CCharString, unsigned long, std::less<CCharString>, std::allocator<std::pair<CCharString const, unsigned long> > >::map() : _M_t(std::less<CCharString>(), std::allocator<std::pair<CCharString const, unsigned long> >()) { Log("map+", this); }
void Write2() { new (g_blob) std::map<CCharString, unsigned long, std::less<CCharString>, std::allocator<std::pair<CCharString const, unsigned long> > >; }
template<> std::map<EHeroAbility, NUISystem::CComponent *, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > >::map() : _M_t(std::less<EHeroAbility>(), std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> >()) { Log("map+", this); }
void Write3() { new (g_blob) std::map<EHeroAbility, NUISystem::CComponent *, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > >; }
template<> std::map<EHeroAbility, SExpSpendUndo, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, SExpSpendUndo> > >::map() : _M_t(std::less<EHeroAbility>(), std::allocator<std::pair<EHeroAbility const, SExpSpendUndo> >()) { Log("map+", this); }
void Write4() { new (g_blob) std::map<EHeroAbility, SExpSpendUndo, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, SExpSpendUndo> > >; }
template<> std::map<EHeroTrainableStatType, NUISystem::CComponent *, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > >::map() : _M_t(std::less<EHeroTrainableStatType>(), std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> >()) { Log("map+", this); }
void Write5() { new (g_blob) std::map<EHeroTrainableStatType, NUISystem::CComponent *, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > >; }
template<> std::map<EHeroTrainableStatType, SExpSpendUndo, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, SExpSpendUndo> > >::map() : _M_t(std::less<EHeroTrainableStatType>(), std::allocator<std::pair<EHeroTrainableStatType const, SExpSpendUndo> >()) { Log("map+", this); }
void Write6() { new (g_blob) std::map<EHeroTrainableStatType, SExpSpendUndo, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, SExpSpendUndo> > >; }
NHeroInformationScreens::CBase::CBase() { Log("screen+", this); }
NInventory::CTCInventoryBase::CTCInventoryBase(CThing& thing) : CTCBase(thing) { Instead("inventory+", this); }
CTCInventoryExperience::~CTCInventoryExperience() { Log("own-", this); g_quiet = true; }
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
bool NHeroInformationScreens::CBase::IsInventoryScreen() const { Ran('P'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void NInventory::CTCInventoryBase::ProcessButtonAReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonYReleased() { Ran('P'); }
void NInventory::CTCInventoryBase::CloseInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::GlobalUpdate(bool) { Ran('P'); }
void NInventory::CTCInventoryBase::OnChangeCategory() { Ran('P'); }
void NInventory::CTCInventoryBase::OpenInventory() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonAHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonBHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonXHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessButtonYHeld() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputDown() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputLeft() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputRight() { Ran('P'); }
void NInventory::CTCInventoryBase::ProcessInventoryInputUp() { Ran('P'); }
void NInventory::CTCInventoryBase::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState) { Ran('P'); }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsItem() { Ran('P'); }
template<> std::map<CCharString, unsigned long, std::less<CCharString>, std::allocator<std::pair<CCharString const, unsigned long> > >::~map() { Log("map-", this); }
template<> std::map<EHeroTrainableStatType, SExpSpendUndo, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, SExpSpendUndo> > >::~map() { Log("map-", this); }
NHeroInformationScreens::CBase::~CBase() { }
NInventory::CTCInventoryBase::~CTCInventoryBase() { Log("inventory-", this); g_quiet = true; }
bool NInventory::CTCInventoryBase::IsComponentSerialisable() const { Ran('P'); return false; }
void NInventory::CTCInventoryBase::OnCreate() { Ran('P'); }
void NInventory::CTCInventoryBase::OnKill() { Ran('P'); }
void NInventory::CTCInventoryBase::OnSerialise(CPersistContext &, bool) { Ran('P'); }
template<> std::map<EHeroAbility, SExpSpendUndo, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, SExpSpendUndo> > >::~map() { Log("map-", this); }
template<> std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >::~vector() { Log("vector-", this); }
void Write7(std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >* p) { delete p; }
template<> std::vector<long, std::allocator<long> >::~vector() { Log("vector-", this); }
void Write8(std::vector<long, std::allocator<long> >* p) { delete p; }
template<> std::vector<CTCInventoryExperience::ExperienceSpendInfo, std::allocator<CTCInventoryExperience::ExperienceSpendInfo> >::~vector() { Log("vector-", this); }
void Write9(std::vector<CTCInventoryExperience::ExperienceSpendInfo, std::allocator<CTCInventoryExperience::ExperienceSpendInfo> >* p) { delete p; }
template<> std::map<EHeroTrainableStatType, NUISystem::CComponent *, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > >::~map() { Log("map-", this); }
CCharString::CCharString(const CCharString&) { }
CWideString::CWideString(const CWideString&) { }
template<> std::map<EHeroAbility, NUISystem::CComponent *, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > >::~map() { Log("map-", this); }
template<> std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >::~vector() { Log("vector-", this); }
void Write10(std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >* p) { delete p; }
template<> std::vector<NInventory::CCategory, std::allocator<NInventory::CCategory> >::~vector() { Log("vector-", this); }
void Write11(std::vector<NInventory::CCategory, std::allocator<NInventory::CCategory> >* p) { delete p; }
template<> std::vector<CCharString, std::allocator<CCharString> >::~vector() { Log("vector-", this); }
void Write12(std::vector<CCharString, std::allocator<CCharString> >* p) { delete p; }
CWideString::~CWideString() { Log("wide-", this); }
CCharString::~CCharString() { Log("string-", this); }
// The object after the constructor, byte by byte: -- not written, tt a class table, pp a block of malloc, ** written by a base or member constructor (a stand-in here).
static const char g_image[] =
    "********************************"      // +0x0
    "********************************"      // +0x10
    "********************************"      // +0x20
    "********************************"      // +0x30
    "********************************"      // +0x40
    "********************************"      // +0x50
    "********************************"      // +0x60
    "********************************"      // +0x70
    "********************************"      // +0x80
    "********************************"      // +0x90
    "********************************"      // +0xa0
    "********************************"      // +0xb0
    "********************************"      // +0xc0
    "********************************"      // +0xd0
    "********************************"      // +0xe0
    "********************************"      // +0xf0
    "********************************"      // +0x100
    "********************************"      // +0x110
    "********************************"      // +0x120
    "********************************"      // +0x130
    "********************************"      // +0x140
    "****************0000000000000000"      // +0x150
    "00000000000000000000000000000000"      // +0x160
    "00000000000000000000000000000000"      // +0x170
    "00000000000000000000000000000000"      // +0x180
    "00000000000000000000000000000000"      // +0x190
    "00------********----------------"      // +0x1a0
    "--------------------------------"      // +0x1b0
    "--------------------------------"      // +0x1c0
    "--------------------------------"      // +0x1d0
    "00000000000000000000000000000000"      // +0x1e0
    "00000000000000000000000000000000"      // +0x1f0
    "00000000--------0000000000000000"      // +0x200
    "0000000000--------------00------"      // +0x210
    "--------************************"      // +0x220
    "************************00000000"      // +0x230
    "00000000000000000000000000000000"      // +0x240
    "000000000000000000000000--------"      // +0x250
    "--------------------------------";      // +0x260
static bool ImageIs(const unsigned char* p)
{
    for (int i = 0; g_image[2 * i]; ++i) {
        char a = g_image[2 * i], b = g_image[2 * i + 1]; bool good = true;
        if (a == '-') good = p[i] == 0xAB;
        else if (a == 't' || a == 'p') good = (i & 3) != 0 || (*(const unsigned long*)(p + i) != 0 && *(const unsigned long*)(p + i) != 0xABABABAB);
        else if (a != '*') { unsigned value; char text[3] = { a, b, 0 }; sscanf(text, "%x", &value); good = p[i] == value; }
        if (!good) { printf("byte +0x%x is %02x, not %c%c\n", i, p[i], a, b); return false; }
    }
    return true;
}
struct Call_NInventory__CTCInventoryBase : public NInventory::CTCInventoryBase {                         // protected functions: a derived class may name them
    static void AddItemToInventory_1(NInventory::CTCInventoryBase* p) { bool (NInventory::CTCInventoryBase::*f)(CThing &, bool, bool, long, bool) = &Call_NInventory__CTCInventoryBase::AddItemToInventory; (p->*f)(*(CThing*)g_blob, false, false, 0, false); }
    static void OnItemReturnedToInventory_1(NInventory::CTCInventoryBase* p) { void (NInventory::CTCInventoryBase::*f)(CThing &) = &Call_NInventory__CTCInventoryBase::OnItemReturnedToInventory; (p->*f)(*(CThing*)g_blob); }
    static void OnItemAdded_1(NInventory::CTCInventoryBase* p) { void (NInventory::CTCInventoryBase::*f)(long, bool, bool) = &Call_NInventory__CTCInventoryBase::OnItemAdded; (p->*f)(0, false, false); }
    static void ConfiscateItems_1(NInventory::CTCInventoryBase* p) { void (NInventory::CTCInventoryBase::*f)(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const &) = &Call_NInventory__CTCInventoryBase::ConfiscateItems; (p->*f)(*(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const*)g_blob); }
};
static void CallTable(CTCInventoryExperience* p)                                    // every function of the class table but the destructor, in the order of the slots
{
    p->OnSerialise(*(CPersistContext*)g_blob, false); static_cast<CTCBase*>(p)->OnRemove();
    static_cast<CTCBase*>(p)->ConstructFromParams(*(CTCParamsBase const*)g_blob); p->OnCreate();
    static_cast<NInventory::CTCInventoryBase*>(p)->InitialActivate(); static_cast<NInventory::CTCInventoryBase*>(p)->OnInitialActivate();
    static_cast<CTCBase*>(p)->RenderUpdate(0.0f); static_cast<CTCBase*>(p)->HasFrameUpdate(); static_cast<CTCBase*>(p)->FrameUpdate();
    static_cast<CTCBase*>(p)->BulletTimeFrameUpdate(); p->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo const*)g_blob);
    static_cast<NInventory::CTCInventoryBase*>(p)->Copy(*(CTCBase const*)g_blob); static_cast<CTCBase*>(p)->OnDie(); p->OnKill();
    static_cast<CTCBase*>(p)->OnLevelUnload(); static_cast<CTCBase*>(p)->OnSetInLimbo(false); static_cast<CTCBase*>(p)->Validate(*(CCharString*)g_blob);
    static_cast<CTCBase*>(p)->IsFreeForDeletion(); static_cast<CTCBase*>(p)->IsSerialiseCreatable(); static_cast<CTCBase*>(p)->IsSerialisableForHeroState();
    p->GetInterfaceType(); p->GetClassTypeName(); p->IsComponentSerialisable(); static_cast<CTCBase*>(p)->IsDriver(); static_cast<CTCBase*>(p)->IsCopyable();
    p->GlobalUpdate(false); static_cast<CTCBase*>(p)->HandleMessage(*(NTCMessages::CMessageBase const*)g_blob);
    static_cast<NInventory::CTCInventoryBase*>(p)->UpdateMenuScrollButtonsCategory(); p->UpdateMenuScrollButtonsItem(); p->OpenInventory();
    p->CloseInventory(); static_cast<NInventory::CTCInventoryBase*>(p)->AddCloseInventoryEvent(); p->OnItemSelected(0, *(bool*)g_blob);
    static_cast<NInventory::CTCInventoryBase*>(p)->OnItemSelectedInHand(*(CThing*)g_blob, *(bool*)g_blob);
    static_cast<NInventory::CTCInventoryBase*>(p)->OnItemDeselected(0, *(bool*)g_blob); static_cast<NInventory::CTCInventoryBase*>(p)->OnItemHighlighted(0);
    p->OnChangeCategory(); p->ProcessInventoryInputUp(); p->ProcessInventoryInputDown(); p->ProcessInventoryInputLeft(); p->ProcessInventoryInputRight();
    static_cast<NInventory::CTCInventoryBase*>(p)->GetInitialCategoryRepeatDelay();
    static_cast<NInventory::CTCInventoryBase*>(p)->GetContinuedCategoryRepeatDelay();
    static_cast<NInventory::CTCInventoryBase*>(p)->GetInitialItemRepeatDelay(); static_cast<NInventory::CTCInventoryBase*>(p)->GetContinuedItemRepeatDelay();
    p->SetInventorySelectionState((NInventory::CTCInventoryBase::EInventorySelectionState)0);
    static_cast<NInventory::CTCInventoryBase*>(p)->GetItemOfTypeInInventory(0); static_cast<NInventory::CTCInventoryBase*>(p)->GetInventoryShoppingValidity();
    static_cast<NInventory::CTCInventoryBase*>(p)->GetInventoryGuildValidity(); static_cast<NInventory::CTCInventoryBase*>(p)->ProcessButtonAPressed();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessButtonBPressed(); static_cast<NInventory::CTCInventoryBase*>(p)->ProcessButtonXPressed();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessButtonYPressed(); p->ProcessButtonAHeld(); p->ProcessButtonBHeld(); p->ProcessButtonXHeld();
    p->ProcessButtonYHeld(); p->ProcessButtonAReleased(); p->ProcessButtonBReleased(); p->ProcessButtonXReleased(); p->ProcessButtonYReleased();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessDPadUpReleased(); static_cast<NInventory::CTCInventoryBase*>(p)->ProcessDPadDownReleased();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessDPadLeftReleased(); static_cast<NInventory::CTCInventoryBase*>(p)->ProcessDPadRightReleased();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessButtonWhitePressed(); static_cast<NInventory::CTCInventoryBase*>(p)->ProcessButtonWhiteReleased();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessTradeAction(); static_cast<NInventory::CTCInventoryBase*>(p)->ProcessAugmentAction();
    static_cast<NInventory::CTCInventoryBase*>(p)->ProcessQuestActivateAction();
    static_cast<NInventory::CTCInventoryBase*>(p)->IncrementQuestCardItemSelection();
    static_cast<NInventory::CTCInventoryBase*>(p)->DecrementQuestCardItemSelection();
    static_cast<NInventory::CTCInventoryBase*>(p)->ReturnAllConfiscatedItems(); static_cast<NInventory::CTCInventoryBase*>(p)->RemoveAllConfiscatedItems();
    static_cast<NInventory::CTCInventoryBase*>(p)->GetIsEnabled(); static_cast<NInventory::CTCInventoryBase*>(p)->GetCategoryNameFromAssociation(0);
    static_cast<NInventory::CTCInventoryBase*>(p)->ConstructScreen(0);
    static_cast<NInventory::CTCInventoryBase*>(p)->GetItemDescription(*(CWideString*)g_blob, 0, false);
    static_cast<NInventory::CTCInventoryBase*>(p)->RemoveItemFromInventory(0, 0); Call_NInventory__CTCInventoryBase::AddItemToInventory_1(p);
    static_cast<NInventory::CTCInventoryBase*>(p)->AddItemToInventory(0, 0, false, false, 0, false);
    static_cast<NInventory::CTCInventoryBase*>(p)->GetComponents(); Call_NInventory__CTCInventoryBase::OnItemReturnedToInventory_1(p);
    Call_NInventory__CTCInventoryBase::OnItemAdded_1(p); Call_NInventory__CTCInventoryBase::ConfiscateItems_1(p); p->OpenInventoryInternal(false);
    p->OpenInventoryInternalPC(false); p->OpenInventoryOld(); p->CloseInventoryInternal(false); p->CloseInventoryInternalPC(false);
}
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(sizeof(CTCInventoryExperience)); memset(p, 0xAB, sizeof(CTCInventoryExperience)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCInventoryExperience* component = new (p) CTCInventoryExperience(thing);
    CHECK((void*)component == p && sizeof(CTCInventoryExperience) == 0x270 && strcmp(g_log, "inventory+0 screen+130 map+134 map+140 map+14c list+1a4 map+224 map+230 ") == 0);
    CHECK(ImageIs((const unsigned char*)p));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    CallTable(component);
    CHECK(strcmp(g_ran, "DBBDPPBBBBDPBDBBBBBBDDDBBDBPDDDPDPPPDDDDDPPPPDPPPPPPPDDDDDDDDPPPPPPPPPPPPPPPPPPPPPPPPDDDDD") == 0);
    g_log[0] = 0; g_quiet = false;
    delete component;
    CHECK(strcmp(g_log, "own-0 delete ") == 0);
    if (g_fails) { printf("log %s\ntable %s\n", g_log, g_ran); return 1; }
    printf("0057832d_TEST PASS\n");
    return 0;
}
