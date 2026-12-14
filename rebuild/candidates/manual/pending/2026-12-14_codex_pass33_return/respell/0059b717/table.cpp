#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>
static unsigned removed,expected,icons,sequence;
static bool preparing;
static const unsigned* screen;
static unsigned offsetOf(const void* p) {
    return unsigned(static_cast<const char*>(p)-reinterpret_cast<const char*>(screen));
}
static void step(const void* p,unsigned offset) {
    if(preparing) return;
    assert(offsetOf(p)==offset);
    ++sequence;
}
namespace NUISystem {
class CList;
class CComponent {
public:
    unsigned serial;
    CComponent(unsigned n):serial(n){}
    virtual ~CComponent() {assert(removed==serial);++removed;}
};
}
class CEnginePrimitiveHandle {
public:
    unsigned serial;
    CEnginePrimitiveHandle(unsigned n):serial(n){}
    virtual ~CEnginePrimitiveHandle(){assert(icons==serial);++icons;}
};
namespace std {
template<class T> class allocator {};
template<class T> struct less {};
template<class T> struct _Select1st {};
template<class A,class B> struct pair {A first;B second;};
template<class K,class V,class S,class C,class A>class _Rb_tree {
public:
    void* header;
    unsigned count,cmp;
    ~_Rb_tree();
};
template<class T,class A=allocator<T> >class vector {
public:
    T *first,*last,*limit;
    T* erase(T*,T*);
    ~vector();
};
template<class T,class A>class _List_base {
public:
    void* header;
    ~_List_base() { step(this,0x140); }
};
}
class CWideString {
protected:
    static long NoStrings;
public:
    void* data;
    static long& count(){return NoStrings;}
    ~CWideString();
};
#ifdef TEST_GROUP
long CWideString::NoStrings=0;
#else
void checkSpecialString(const void* p) { step(p,0x1fc); }
#endif
class CPersistContext;
class CTCParamsBase;
class CEnginePrimitivePrepareInfo;
class CCharString {};
class CThing;
namespace NTCMessages {class CMessageBase;}
namespace NInventory {class CItem;}
enum ETCInterfaceType{UnknownInterface};
enum EPlayerMode{UnknownMode};
namespace NHeroInformationScreens {enum EScreenType{UnknownScreen};}
// Unused virtual services abort. Qualified calls keep the weak fixtures
// available to the separately compiled production virtual tables.
template<class T> static T& argument() {abort();}
class CTCBase {
public:
    virtual void OnRemove() { abort(); }
    virtual void ConstructFromParams(const CTCParamsBase&) { abort(); }
    virtual void RenderUpdate(float) { abort(); }
    virtual bool HasFrameUpdate() const { abort(); }
    virtual void FrameUpdate() { abort(); }
    virtual void BulletTimeFrameUpdate() { abort(); }
    virtual void OnDie() { abort(); }
    virtual void OnLevelUnload() { abort(); }
    virtual void OnSetInLimbo(bool) { abort(); }
    virtual bool Validate(CCharString&) const { abort(); }
    virtual bool IsFreeForDeletion() const { abort(); }
    virtual bool IsSerialiseCreatable() const { abort(); }
    virtual bool IsSerialisableForHeroState() const { abort(); }
    virtual bool IsDriver() const { abort(); }
    virtual bool IsCopyable() const { abort(); }
    virtual void HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
    void guardSlot(unsigned slot) {
        switch(slot) {
        case 2: CTCBase::OnRemove(); break;
        case 3: CTCBase::ConstructFromParams(argument<const CTCParamsBase >()); break;
        case 7: CTCBase::RenderUpdate(argument<float >()); break;
        case 8: CTCBase::HasFrameUpdate(); break;
        case 9: CTCBase::FrameUpdate(); break;
        case 10: CTCBase::BulletTimeFrameUpdate(); break;
        case 13: CTCBase::OnDie(); break;
        case 15: CTCBase::OnLevelUnload(); break;
        case 16: CTCBase::OnSetInLimbo(argument<bool >()); break;
        case 17: CTCBase::Validate(argument<CCharString >()); break;
        case 18: CTCBase::IsFreeForDeletion(); break;
        case 19: CTCBase::IsSerialiseCreatable(); break;
        case 20: CTCBase::IsSerialisableForHeroState(); break;
        case 24: CTCBase::IsDriver(); break;
        case 25: CTCBase::IsCopyable(); break;
        case 27: CTCBase::HandleMessage(argument<const NTCMessages::CMessageBase >()); break;
        default: abort();
        }
    }
};
namespace NInventory {
class CTCInventoryBase {
public:
    enum EInventorySelectionState { Unknown };
    virtual ~CTCInventoryBase();
protected:
    virtual void OnSerialise(CPersistContext&,bool) { abort(); }
public:
    virtual void InitialActivate() { abort(); }
    virtual void OnInitialActivate() { abort(); }
    virtual void Copy(const CTCBase&) { abort(); }
    virtual void UpdateMenuScrollButtonsCategory() { abort(); }
    virtual void UpdateMenuScrollButtonsItem() { abort(); }
    virtual void AddCloseInventoryEvent() { abort(); }
    virtual void OnItemSelectedInHand(CThing&,bool&) { abort(); }
    virtual void OnItemDeselected(long,bool&) { abort(); }
    virtual void ProcessInventoryInputLeft() { abort(); }
    virtual void ProcessInventoryInputRight() { abort(); }
    virtual float GetInitialCategoryRepeatDelay() const { abort(); }
    virtual float GetContinuedCategoryRepeatDelay() const { abort(); }
    virtual float GetInitialItemRepeatDelay() const { abort(); }
    virtual float GetContinuedItemRepeatDelay() const { abort(); }
    virtual void SetInventorySelectionState(EInventorySelectionState) { abort(); }
    virtual CThing* GetItemOfTypeInInventory(long) { abort(); }
    virtual bool GetInventoryGuildValidity() { abort(); }
    virtual void ProcessButtonAPressed() { abort(); }
    virtual void ProcessButtonBPressed() { abort(); }
    virtual void ProcessButtonXPressed() { abort(); }
    virtual void ProcessButtonYPressed() { abort(); }
    virtual void ProcessButtonAHeld() { abort(); }
    virtual void ProcessButtonBHeld() { abort(); }
    virtual void ProcessButtonXHeld() { abort(); }
    virtual void ProcessButtonYHeld() { abort(); }
    virtual void ProcessButtonBReleased() { abort(); }
    virtual void ProcessButtonXReleased() { abort(); }
    virtual void ProcessButtonYReleased() { abort(); }
    virtual void ProcessDPadUpReleased() { abort(); }
    virtual void ProcessDPadDownReleased() { abort(); }
    virtual void ProcessDPadLeftReleased() { abort(); }
    virtual void ProcessDPadRightReleased() { abort(); }
    virtual void ProcessButtonWhitePressed() { abort(); }
    virtual void ProcessButtonWhiteReleased() { abort(); }
    virtual void ProcessAugmentAction() { abort(); }
    virtual bool ProcessQuestActivateAction() { abort(); }
    virtual void IncrementQuestCardItemSelection() { abort(); }
    virtual void DecrementQuestCardItemSelection() { abort(); }
    virtual void ReturnAllConfiscatedItems() { abort(); }
    virtual void RemoveAllConfiscatedItems() { abort(); }
    virtual CWideString GetCategoryNameFromAssociation(CThing*) const { abort(); }
    virtual NUISystem::CComponent* ConstructScreen(NUISystem::CComponent*) { abort(); }
    virtual void GetItemDescription(CWideString&,long,bool) const;
    virtual std::vector<NUISystem::CComponent*>& GetComponents() { abort(); }
protected:
    virtual void OnItemReturnedToInventory(CThing&) { abort(); }
    virtual void OnItemAdded(long,bool,bool) { abort(); }
    virtual void ConfiscateItems(const std::vector<NInventory::CItem>&) { abort(); }
public:
    void guardSlot(unsigned slot) {
        switch(slot) {
        case 1: CTCInventoryBase::OnSerialise(argument<CPersistContext >(), argument<bool >()); break;
        case 5: CTCInventoryBase::InitialActivate(); break;
        case 6: CTCInventoryBase::OnInitialActivate(); break;
        case 12: CTCInventoryBase::Copy(argument<const CTCBase >()); break;
        case 28: CTCInventoryBase::UpdateMenuScrollButtonsCategory(); break;
        case 29: CTCInventoryBase::UpdateMenuScrollButtonsItem(); break;
        case 32: CTCInventoryBase::AddCloseInventoryEvent(); break;
        case 34: CTCInventoryBase::OnItemSelectedInHand(argument<CThing >(), argument<bool >()); break;
        case 35: CTCInventoryBase::OnItemDeselected(argument<long >(), argument<bool >()); break;
        case 40: CTCInventoryBase::ProcessInventoryInputLeft(); break;
        case 41: CTCInventoryBase::ProcessInventoryInputRight(); break;
        case 42: CTCInventoryBase::GetInitialCategoryRepeatDelay(); break;
        case 43: CTCInventoryBase::GetContinuedCategoryRepeatDelay(); break;
        case 44: CTCInventoryBase::GetInitialItemRepeatDelay(); break;
        case 45: CTCInventoryBase::GetContinuedItemRepeatDelay(); break;
        case 46: CTCInventoryBase::SetInventorySelectionState(argument<EInventorySelectionState >()); break;
        case 47: CTCInventoryBase::GetItemOfTypeInInventory(argument<long >()); break;
        case 49: CTCInventoryBase::GetInventoryGuildValidity(); break;
        case 50: CTCInventoryBase::ProcessButtonAPressed(); break;
        case 51: CTCInventoryBase::ProcessButtonBPressed(); break;
        case 52: CTCInventoryBase::ProcessButtonXPressed(); break;
        case 53: CTCInventoryBase::ProcessButtonYPressed(); break;
        case 54: CTCInventoryBase::ProcessButtonAHeld(); break;
        case 55: CTCInventoryBase::ProcessButtonBHeld(); break;
        case 56: CTCInventoryBase::ProcessButtonXHeld(); break;
        case 57: CTCInventoryBase::ProcessButtonYHeld(); break;
        case 59: CTCInventoryBase::ProcessButtonBReleased(); break;
        case 60: CTCInventoryBase::ProcessButtonXReleased(); break;
        case 61: CTCInventoryBase::ProcessButtonYReleased(); break;
        case 62: CTCInventoryBase::ProcessDPadUpReleased(); break;
        case 63: CTCInventoryBase::ProcessDPadDownReleased(); break;
        case 64: CTCInventoryBase::ProcessDPadLeftReleased(); break;
        case 65: CTCInventoryBase::ProcessDPadRightReleased(); break;
        case 66: CTCInventoryBase::ProcessButtonWhitePressed(); break;
        case 67: CTCInventoryBase::ProcessButtonWhiteReleased(); break;
        case 69: CTCInventoryBase::ProcessAugmentAction(); break;
        case 70: CTCInventoryBase::ProcessQuestActivateAction(); break;
        case 71: CTCInventoryBase::IncrementQuestCardItemSelection(); break;
        case 72: CTCInventoryBase::DecrementQuestCardItemSelection(); break;
        case 73: CTCInventoryBase::ReturnAllConfiscatedItems(); break;
        case 74: CTCInventoryBase::RemoveAllConfiscatedItems(); break;
        case 76: CTCInventoryBase::GetCategoryNameFromAssociation(argument<CThing* >()); break;
        case 77: CTCInventoryBase::ConstructScreen(argument<NUISystem::CComponent* >()); break;
        case 78: CTCInventoryBase::GetItemDescription(argument<CWideString >(), argument<long >(), argument<bool >()); break;
        case 82: CTCInventoryBase::GetComponents(); break;
        case 83: CTCInventoryBase::OnItemReturnedToInventory(argument<CThing >()); break;
        case 84: CTCInventoryBase::OnItemAdded(argument<long >(), argument<bool >(), argument<bool >()); break;
        case 85: CTCInventoryBase::ConfiscateItems(argument<const std::vector<NInventory::CItem> >()); break;
        default: abort();
        }
    }
};
}
namespace NHeroInformationScreens {
class CBase {
public:
    virtual bool IsInventoryScreen() const { abort(); }
    void guardSlot(unsigned slot) {
        switch(slot) {
        case 3: CBase::IsInventoryScreen(); break;
        default: abort();
        }
    }
};
}
class CTCInventoryTrade {
public:
    virtual ~CTCInventoryTrade();
    virtual void OnCreate() { abort(); }
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
    virtual void OnKill() { abort(); }
    virtual ETCInterfaceType GetInterfaceType() const { abort(); }
    virtual CCharString GetClassTypeName() const { abort(); }
    virtual bool IsComponentSerialisable() const { abort(); }
    virtual void GlobalUpdate(bool);
    virtual void OpenInventory() { abort(); }
    virtual void CloseInventory() { abort(); }
    virtual void OnItemSelected(long,bool&);
    virtual void OnItemHighlighted(long) { abort(); }
    virtual void OnChangeCategory() { abort(); }
    virtual void ProcessInventoryInputUp() { abort(); }
    virtual void ProcessInventoryInputDown() { abort(); }
    virtual bool GetInventoryShoppingValidity() { abort(); }
    virtual void ProcessButtonAReleased() { abort(); }
    virtual void ProcessTradeAction() { abort(); }
    virtual bool GetIsEnabled() const;
    virtual void RemoveItemFromInventory(long,long) { abort(); }
    virtual bool AddItemToInventory(CThing&,bool,bool,long,bool) { abort(); }
    virtual bool AddItemToInventory(long,long,bool,bool,long,bool) { abort(); }
    virtual void OpenInventoryPC();
    virtual void CloseInventoryPC() { abort(); }
    virtual CWideString GetScreenName() const { abort(); }
    virtual EPlayerMode GetPlayerMode() const { abort(); }
    virtual NHeroInformationScreens::EScreenType GetScreenType() const { abort(); }
    virtual bool IsInventoryScreen() const { abort(); }
    void guardSlot(unsigned slot) {
        switch(slot) {
        case 4: CTCInventoryTrade::OnCreate(); break;
        case 11: CTCInventoryTrade::DrawPreparePrimitivesForRendering(argument<const CEnginePrimitivePrepareInfo >()); break;
        case 14: CTCInventoryTrade::OnKill(); break;
        case 21: CTCInventoryTrade::GetInterfaceType(); break;
        case 22: CTCInventoryTrade::GetClassTypeName(); break;
        case 23: CTCInventoryTrade::IsComponentSerialisable(); break;
        case 26: CTCInventoryTrade::GlobalUpdate(argument<bool >()); break;
        case 30: CTCInventoryTrade::OpenInventory(); break;
        case 31: CTCInventoryTrade::CloseInventory(); break;
        case 33: CTCInventoryTrade::OnItemSelected(argument<long >(), argument<bool >()); break;
        case 36: CTCInventoryTrade::OnItemHighlighted(argument<long >()); break;
        case 37: CTCInventoryTrade::OnChangeCategory(); break;
        case 38: CTCInventoryTrade::ProcessInventoryInputUp(); break;
        case 39: CTCInventoryTrade::ProcessInventoryInputDown(); break;
        case 48: CTCInventoryTrade::GetInventoryShoppingValidity(); break;
        case 58: CTCInventoryTrade::ProcessButtonAReleased(); break;
        case 68: CTCInventoryTrade::ProcessTradeAction(); break;
        case 75: CTCInventoryTrade::GetIsEnabled(); break;
        case 79: CTCInventoryTrade::RemoveItemFromInventory(argument<long >(), argument<long >()); break;
        case 80: CTCInventoryTrade::AddItemToInventory(argument<CThing >(), argument<bool >(), argument<bool >(), argument<long >(), argument<bool >()); break;
        case 81: CTCInventoryTrade::AddItemToInventory(argument<long >(), argument<long >(), argument<bool >(), argument<bool >(), argument<long >(), argument<bool >()); break;
        case 86: CTCInventoryTrade::OpenInventoryPC(); break;
        case 87: CTCInventoryTrade::CloseInventoryPC(); break;
        case 0: CTCInventoryTrade::GetScreenName(); break;
        case 1: CTCInventoryTrade::GetPlayerMode(); break;
        case 2: CTCInventoryTrade::GetScreenType(); break;
        case 3: CTCInventoryTrade::IsInventoryScreen(); break;
        default: abort();
        }
    }
};

typedef NUISystem::CComponent* Key;
typedef std::vector<Key> Components;
typedef std::vector<CEnginePrimitiveHandle> Icons;
typedef std::_List_base<long,std::allocator<long> > Missing;
template<class K,class V>struct Tree {
    typedef std::pair<K const,V> Entry;
    typedef std::_Rb_tree<K,Entry,std::_Select1st<Entry>,std::less<K>,std::allocator<Entry> > Type;
};
typedef Tree<long,long>::Type Specials;
typedef Tree<Key,Key>::Type Lists;
typedef Tree<Key,std::pair<long,long> >::Type Amounts;
typedef Tree<Key,NUISystem::CList*>::Type Categories;
typedef Tree<Key,std::pair<CWideString,long> >::Type Labels;
namespace std {
template<> inline Specials::~_Rb_tree(){step(this,0x1a4);}
#ifndef TEST_GROUP
template<> inline Lists::~_Rb_tree(){if(!preparing)step(this,sequence==1?0x20c:0x200);}
template<> inline Labels::~_Rb_tree(){if(!preparing)step(this,0x1c8-(sequence-4)*12);}
template<> inline Categories::~_Rb_tree(){if(!preparing)step(this,0x198-(sequence-8)*12);}
template<> inline Amounts::~_Rb_tree(){if(!preparing)step(this,sequence==11?0x150:0x144);}
template<> inline Icons::~vector(){step(this,0x134);}
template<> inline Key* Components::erase(Key* f,Key* l) {
    if(!preparing) {
        assert(removed==expected && f==first && l==last);
        typedef bool (__fastcall *Enabled)(const void*,void*);
        typedef void (__fastcall *Select)(const void*,void*,long,bool&);
        unsigned* slots=reinterpret_cast<unsigned*>(screen[0]);
        assert(reinterpret_cast<Enabled>(slots[75])(screen,0)==bool(screen[0x15c/4]));
        bool handled=true;
        reinterpret_cast<Select>(slots[33])(screen,0,9,handled);
        assert(!handled);
        step(this,12);
    }
    last=f;
    return f;
}
#endif
}
inline NInventory::CTCInventoryBase::~CTCInventoryBase() {
    if(preparing) return;
    assert(this==reinterpret_cast<const void*>(screen));
    assert(screen[3]==screen[4] && removed==expected);
#ifdef TEST_GROUP
    assert(sequence==2);
    assert(CWideString::count()==0);
#else
    assert(sequence==15);
#endif
    ++sequence;
}
#ifdef TEST_GROUP
struct Node {bool colour;Node *parent,*left,*right;unsigned value[3];};
static Node* nodes(unsigned n,Node* parent) {
    if(!n)return 0;
    Node* p=(Node*)calloc(1,sizeof(Node));
    assert(p);
    p->parent=parent;
    p->left=nodes((n-1)/2,p);
    p->right=nodes(n/2,p);
    return p;
}
static void populate(unsigned* storage,unsigned offset,unsigned count) {
    Node* h=(Node*)calloc(1,sizeof(Node));
    assert(h);
    h->parent=nodes(count,h);
    h->left=h->right=h;
    unsigned* map=storage+offset/4;
    map[0]=unsigned(h);map[1]=count;
}
#endif
void exerciseDestruction() {
    assert(&CTCBase::guardSlot && &NInventory::CTCInventoryBase::guardSlot);
    assert(&CTCInventoryTrade::guardSlot && &NHeroInformationScreens::CBase::guardSlot);
    preparing=true;
    {
        Specials specials;
        Missing missing;
        NInventory::CTCInventoryBase base;
#ifndef TEST_GROUP
        Lists lists;Labels labels;Categories categories;Amounts amounts;
        CWideString string;Icons handles;
        assert(&Components::erase);
#endif
    }
    preparing=false;
    for(unsigned i=0;i<8192;++i) {
        double aligned[72]={0};
        unsigned* state=reinterpret_cast<unsigned*>(aligned);
        screen=state;
        state[0x15c/4]=i&1;
        state[140]=0x1234;
        Key components[10]={0};
        unsigned total=i%11;
        expected=sequence=removed=icons=0;
        for(unsigned j=0;j<total;++j)
            if((i+j)%3)components[j]=new NUISystem::CComponent(expected++);
        state[3]=unsigned(components);
        state[4]=state[5]=unsigned(components+total);
#ifdef TEST_GROUP
        const unsigned offsets[]={0x144,0x150,0x180,0x18c,0x198,0x1b0,0x1bc,0x1c8,0x200,0x20c};
        CWideString::count()=1;
        for(unsigned k=0;k<10;++k){
            unsigned count=(i+k)%7;
            populate(state,offsets[k],count);
            if(k>=5 && k<=7) CWideString::count()+=count;
        }
        unsigned count=i%8;
        if(count) {
            CEnginePrimitiveHandle* begin=(CEnginePrimitiveHandle*)malloc(count*sizeof(CEnginePrimitiveHandle));
            for(unsigned index=0;index<count;++index)new(begin+index)CEnginePrimitiveHandle(index);
            state[0x134/4]=unsigned(begin);
            state[0x138/4]=state[0x13c/4]=unsigned(begin+count);
        }
#endif
        CTCInventoryTrade* p=reinterpret_cast<CTCInventoryTrade*>(state);
        p->CTCInventoryTrade::~CTCInventoryTrade();
        assert(removed==expected && state[140]==0x1234);
#ifdef TEST_GROUP
        assert(sequence==3 && icons==count);
#else
        assert(sequence==16);
#endif
    }
    puts("0059ec48_DISPATCH PASS 8192");
}
