// Behaviour test of 0x005FA461, run on the object of the row: the destructor with its two trees, its map and its list, then the memory only when the flag asks for it
#define ROW "005fa461"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CTCInventoryAbilities;
namespace NHeroInformationScreens { class CBase; }
namespace NUISystem { class CComponent; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
enum EHeroAbility { };
namespace NHeroInformationScreens { enum EScreenType { }; }
enum EPlayerMode { };
class CWideString;
namespace NInventory { class CTCInventoryBase; }
namespace NInventory { class CItem; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CThing;
class CTCBase;
namespace NTCMessages { class CMessageBase; }
class CCharString;
enum ETCInterfaceType { };
class CEnginePrimitivePrepareInfo;
class CTCParamsBase;
class CPersistContext;
class CHeroAbilityDef;
template <class> class CDefPointer;
class CTCInventoryAbilities { public: enum EUISpellCategory { }; public: virtual ~CTCInventoryAbilities(); public: virtual NHeroInformationScreens::EScreenType GetScreenType() const; public: virtual EPlayerMode GetPlayerMode() const; public: virtual CWideString GetScreenName() const; public: virtual NUISystem::CComponent * ConstructScreen(NUISystem::CComponent * a0); public: virtual void OnItemSelected(long a0, bool & a1); public: virtual void OpenInventory(); public: virtual bool IsComponentSerialisable() const; public: virtual CCharString GetClassTypeName() const; public: virtual ETCInterfaceType GetInterfaceType() const; public: virtual void OnKill(); public: virtual void Copy(CTCBase const & a0); public: virtual void FrameUpdate(); public: virtual bool HasFrameUpdate() const; public: virtual void OnInitialActivate(); public: virtual void OnCreate(); public: virtual void OnSerialise(CPersistContext & a0, bool a1);  public: CTCInventoryAbilities() { } friend int __cdecl ::main(); };
namespace NHeroInformationScreens { class CBase { public: virtual bool IsInventoryScreen() const;  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<CTCInventoryAbilities::EUISpellCategory, std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>, std::_Select1st<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *> >, std::less<CTCInventoryAbilities::EUISpellCategory>, std::allocator<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *> > > { public: ~_Rb_tree();  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent *> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > > { public: ~_Rb_tree();  friend int __cdecl ::main(); }; }
class CWideString { public: long v; };
namespace NInventory { class CTCInventoryBase { public: enum EInventorySelectionState { }; protected: virtual void ConfiscateItems(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const & a0); protected: virtual void OnItemAdded(long a0, bool a1, bool a2); protected: virtual void OnItemReturnedToInventory(CThing & a0); public: virtual std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & GetComponents(); public: virtual bool AddItemToInventory(long a0, long a1, bool a2, bool a3, long a4, bool a5); protected: virtual bool AddItemToInventory(CThing & a0, bool a1, bool a2, long a3, bool a4); public: virtual void RemoveItemFromInventory(long a0, long a1); public: virtual void GetItemDescription(CWideString & a0, long a1, bool a2) const; public: virtual CWideString GetCategoryNameFromAssociation(CThing * a0) const; public: virtual bool GetIsEnabled() const; public: virtual void RemoveAllConfiscatedItems(); public: virtual void ReturnAllConfiscatedItems(); public: virtual void DecrementQuestCardItemSelection(); public: virtual void IncrementQuestCardItemSelection(); public: virtual bool ProcessQuestActivateAction(); public: virtual void ProcessAugmentAction(); public: virtual void ProcessTradeAction(); public: virtual void ProcessButtonWhiteReleased(); public: virtual void ProcessButtonWhitePressed(); public: virtual void ProcessDPadRightReleased(); public: virtual void ProcessDPadLeftReleased(); public: virtual void ProcessDPadDownReleased(); public: virtual void ProcessDPadUpReleased(); public: virtual void ProcessButtonYReleased(); public: virtual void ProcessButtonXReleased(); public: virtual void ProcessButtonBReleased(); public: virtual void ProcessButtonAReleased(); public: virtual void ProcessButtonYHeld(); public: virtual void ProcessButtonXHeld(); public: virtual void ProcessButtonBHeld(); public: virtual void ProcessButtonAHeld(); public: virtual void ProcessButtonYPressed(); public: virtual void ProcessButtonXPressed(); public: virtual void ProcessButtonBPressed(); public: virtual void ProcessButtonAPressed(); public: virtual bool GetInventoryGuildValidity(); public: virtual bool GetInventoryShoppingValidity(); public: virtual CThing * GetItemOfTypeInInventory(long a0); public: virtual void SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState a0); public: virtual float GetContinuedItemRepeatDelay() const; public: virtual float GetInitialItemRepeatDelay() const; public: virtual float GetContinuedCategoryRepeatDelay() const; public: virtual float GetInitialCategoryRepeatDelay() const; public: virtual void ProcessInventoryInputRight(); public: virtual void ProcessInventoryInputLeft(); public: virtual void ProcessInventoryInputDown(); public: virtual void ProcessInventoryInputUp(); public: virtual void OnChangeCategory(); public: virtual void OnItemHighlighted(long a0); public: virtual void OnItemDeselected(long a0, bool & a1); public: virtual void OnItemSelectedInHand(CThing & a0, bool & a1); public: virtual void AddCloseInventoryEvent(); public: virtual void CloseInventory(); public: virtual void UpdateMenuScrollButtonsItem(); public: virtual void UpdateMenuScrollButtonsCategory(); public: virtual void GlobalUpdate(bool a0); public: virtual void InitialActivate(); public: virtual ~CTCInventoryBase();  friend int __cdecl ::main(); }; }
class CTCBase { public: virtual void HandleMessage(NTCMessages::CMessageBase const & a0); public: virtual bool IsCopyable() const; public: virtual bool IsDriver() const; public: virtual bool IsSerialisableForHeroState() const; public: virtual bool IsSerialiseCreatable() const; public: virtual bool IsFreeForDeletion() const; public: virtual bool Validate(CCharString & a0) const; public: virtual void OnSetInLimbo(bool a0); public: virtual void OnLevelUnload(); public: virtual void OnDie(); public: virtual void DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0); public: virtual void BulletTimeFrameUpdate(); public: virtual void RenderUpdate(float a0); public: virtual void ConstructFromParams(CTCParamsBase const & a0); public: virtual void OnRemove();  friend int __cdecl ::main(); };
class CCharString { public: long v; };
namespace std { template<> class vector<std::pair<long, CDefPointer<CHeroAbilityDef const> >, std::allocator<std::pair<long, CDefPointer<CHeroAbilityDef const> > > > { public: ~vector();  friend int __cdecl ::main(); }; }
bool NHeroInformationScreens::CBase::IsInventoryScreen() const { return (bool)0; }
std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>, std::_Select1st<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *> >, std::less<CTCInventoryAbilities::EUISpellCategory>, std::allocator<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *> > >::~_Rb_tree() { Did('t', (long)this); }
std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent *> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > >::~_Rb_tree() { Did('t', (long)this); }
NHeroInformationScreens::EScreenType CTCInventoryAbilities::GetScreenType() const { return (NHeroInformationScreens::EScreenType)0; }
EPlayerMode CTCInventoryAbilities::GetPlayerMode() const { return (EPlayerMode)0; }
CWideString CTCInventoryAbilities::GetScreenName() const { return *(CWideString*)0; }
void NInventory::CTCInventoryBase::ConfiscateItems(std::vector<NInventory::CItem, std::allocator<NInventory::CItem> > const & a0) { }
void NInventory::CTCInventoryBase::OnItemAdded(long a0, bool a1, bool a2) { }
void NInventory::CTCInventoryBase::OnItemReturnedToInventory(CThing & a0) { }
std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > & NInventory::CTCInventoryBase::GetComponents() { return *(std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >*)0; }
bool NInventory::CTCInventoryBase::AddItemToInventory(long a0, long a1, bool a2, bool a3, long a4, bool a5) { return (bool)0; }
bool NInventory::CTCInventoryBase::AddItemToInventory(CThing & a0, bool a1, bool a2, long a3, bool a4) { return (bool)0; }
void NInventory::CTCInventoryBase::RemoveItemFromInventory(long a0, long a1) { }
void NInventory::CTCInventoryBase::GetItemDescription(CWideString & a0, long a1, bool a2) const { }
NUISystem::CComponent * CTCInventoryAbilities::ConstructScreen(NUISystem::CComponent * a0) { return (NUISystem::CComponent *)0; }
CWideString NInventory::CTCInventoryBase::GetCategoryNameFromAssociation(CThing * a0) const { return *(CWideString*)0; }
bool NInventory::CTCInventoryBase::GetIsEnabled() const { return (bool)0; }
void NInventory::CTCInventoryBase::RemoveAllConfiscatedItems() { }
void NInventory::CTCInventoryBase::ReturnAllConfiscatedItems() { }
void NInventory::CTCInventoryBase::DecrementQuestCardItemSelection() { }
void NInventory::CTCInventoryBase::IncrementQuestCardItemSelection() { }
bool NInventory::CTCInventoryBase::ProcessQuestActivateAction() { return (bool)0; }
void NInventory::CTCInventoryBase::ProcessAugmentAction() { }
void NInventory::CTCInventoryBase::ProcessTradeAction() { }
void NInventory::CTCInventoryBase::ProcessButtonWhiteReleased() { }
void NInventory::CTCInventoryBase::ProcessButtonWhitePressed() { }
void NInventory::CTCInventoryBase::ProcessDPadRightReleased() { }
void NInventory::CTCInventoryBase::ProcessDPadLeftReleased() { }
void NInventory::CTCInventoryBase::ProcessDPadDownReleased() { }
void NInventory::CTCInventoryBase::ProcessDPadUpReleased() { }
void NInventory::CTCInventoryBase::ProcessButtonYReleased() { }
void NInventory::CTCInventoryBase::ProcessButtonXReleased() { }
void NInventory::CTCInventoryBase::ProcessButtonBReleased() { }
void NInventory::CTCInventoryBase::ProcessButtonAReleased() { }
void NInventory::CTCInventoryBase::ProcessButtonYHeld() { }
void NInventory::CTCInventoryBase::ProcessButtonXHeld() { }
void NInventory::CTCInventoryBase::ProcessButtonBHeld() { }
void NInventory::CTCInventoryBase::ProcessButtonAHeld() { }
void NInventory::CTCInventoryBase::ProcessButtonYPressed() { }
void NInventory::CTCInventoryBase::ProcessButtonXPressed() { }
void NInventory::CTCInventoryBase::ProcessButtonBPressed() { }
void NInventory::CTCInventoryBase::ProcessButtonAPressed() { }
bool NInventory::CTCInventoryBase::GetInventoryGuildValidity() { return (bool)0; }
bool NInventory::CTCInventoryBase::GetInventoryShoppingValidity() { return (bool)0; }
CThing * NInventory::CTCInventoryBase::GetItemOfTypeInInventory(long a0) { return (CThing *)0; }
void NInventory::CTCInventoryBase::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState a0) { }
float NInventory::CTCInventoryBase::GetContinuedItemRepeatDelay() const { return (float)0; }
float NInventory::CTCInventoryBase::GetInitialItemRepeatDelay() const { return (float)0; }
float NInventory::CTCInventoryBase::GetContinuedCategoryRepeatDelay() const { return (float)0; }
float NInventory::CTCInventoryBase::GetInitialCategoryRepeatDelay() const { return (float)0; }
void NInventory::CTCInventoryBase::ProcessInventoryInputRight() { }
void NInventory::CTCInventoryBase::ProcessInventoryInputLeft() { }
void NInventory::CTCInventoryBase::ProcessInventoryInputDown() { }
void NInventory::CTCInventoryBase::ProcessInventoryInputUp() { }
void NInventory::CTCInventoryBase::OnChangeCategory() { }
void NInventory::CTCInventoryBase::OnItemHighlighted(long a0) { }
void NInventory::CTCInventoryBase::OnItemDeselected(long a0, bool & a1) { }
void NInventory::CTCInventoryBase::OnItemSelectedInHand(CThing & a0, bool & a1) { }
void CTCInventoryAbilities::OnItemSelected(long a0, bool & a1) { }
void NInventory::CTCInventoryBase::AddCloseInventoryEvent() { }
void NInventory::CTCInventoryBase::CloseInventory() { }
void CTCInventoryAbilities::OpenInventory() { }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsItem() { }
void NInventory::CTCInventoryBase::UpdateMenuScrollButtonsCategory() { }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const & a0) { }
void NInventory::CTCInventoryBase::GlobalUpdate(bool a0) { }
bool CTCBase::IsCopyable() const { return (bool)0; }
bool CTCBase::IsDriver() const { return (bool)0; }
bool CTCInventoryAbilities::IsComponentSerialisable() const { return (bool)0; }
CCharString CTCInventoryAbilities::GetClassTypeName() const { return *(CCharString*)0; }
ETCInterfaceType CTCInventoryAbilities::GetInterfaceType() const { return (ETCInterfaceType)0; }
bool CTCBase::IsSerialisableForHeroState() const { return (bool)0; }
bool CTCBase::IsSerialiseCreatable() const { return (bool)0; }
bool CTCBase::IsFreeForDeletion() const { return (bool)0; }
bool CTCBase::Validate(CCharString & a0) const { return (bool)0; }
void CTCBase::OnSetInLimbo(bool a0) { }
void CTCBase::OnLevelUnload() { }
void CTCInventoryAbilities::OnKill() { }
void CTCBase::OnDie() { }
void CTCInventoryAbilities::Copy(CTCBase const & a0) { }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0) { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCInventoryAbilities::FrameUpdate() { }
bool CTCInventoryAbilities::HasFrameUpdate() const { return (bool)0; }
void CTCBase::RenderUpdate(float a0) { }
void CTCInventoryAbilities::OnInitialActivate() { }
void NInventory::CTCInventoryBase::InitialActivate() { }
void CTCInventoryAbilities::OnCreate() { }
void CTCBase::ConstructFromParams(CTCParamsBase const & a0) { }
void CTCBase::OnRemove() { }
void CTCInventoryAbilities::OnSerialise(CPersistContext & a0, bool a1) { }
NInventory::CTCInventoryBase::~CTCInventoryBase() { Did('b', (long)this); }
std::vector<std::pair<long, CDefPointer<CHeroAbilityDef const> >, std::allocator<std::pair<long, CDefPointer<CHeroAbilityDef const> > > >::~vector() { Did('v', (long)this); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
int main()
{
    static long memory[0x400]; CTCInventoryAbilities* p;
    for (int i = 0; i < 2; ++i) {
        memset(memory, 0, sizeof memory); p = new (memory) CTCInventoryAbilities;
        if (i) delete p; else p->~CTCInventoryAbilities();
        WAS 't', (long)memory + 0x1ac); WAS 't', (long)memory + 0x1a0); WAS 't', (long)memory + 0x194); WAS 'v', (long)memory + 0x160); WAS 'b', (long)memory); if (i) WAS 'd', (long)memory); END;
    }
    if (g_bad) { printf("005fa461 FAIL\n"); return 1; }
    printf("AUTO_TINY_005fa461_TEST PASS\n");
    return 0;
}
