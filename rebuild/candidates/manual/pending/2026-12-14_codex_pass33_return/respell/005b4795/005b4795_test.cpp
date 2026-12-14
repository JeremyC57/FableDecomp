#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTCINVENTORYBASE_GETALLSELECTEDITEMS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#endif
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ACTIVATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_PROCESSBUTTONARELEASED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryClothing.h"

#ifdef FABLE_TEST_REAL_POINTERS
#include "engine/CDefString.h"
#endif
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"

#include "engine/CIntelligentPointer.h"
typedef CIntelligentPointer<CThing> Pointer;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)+8];
    T* ptr() { return reinterpret_cast<T*>(data); }
};
static CBaseObjectPointer*& record(void* thing) {
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(thing)+4);
}
#ifndef FABLE_TEST_REAL_POINTERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(record(this))--record(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& p=record(const_cast<CBaseIntelligentPointer*>(this));
    if(p && !p->object){--p->refcount; p=0;}
    return p?p->object:0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* object) {
    assert(!record(this));
    if(object){
        assert(record(object));
        record(this)=record(object);
        ++record(this)->refcount;
    }
}
#endif
static Image<CThing> things[4];
static CBaseObjectPointer nodes[4];
static void prepare(){
    assert(sizeof(Pointer)==8);
    for(int i=0;i<4;++i){
        nodes[i].refcount=3;
        nodes[i].object=things[i].ptr();
        record(things[i].ptr())=nodes+i;
    }
}

static void put(unsigned char* p,int n,void* value){
    memcpy(p+n,&value,4);
}
#ifndef FABLE_TEST_REAL_POINTERS
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing* p){
    SetPItem(p);
}
#endif

static unsigned constructed,destroyed;
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
inline CCharString::CCharString():PStringData(0){}
CCharString::~CCharString(){assert(!PStringData);}
inline CTCBase::CTCBase(CThing& owner)
    :ParentThing(&owner),ToBeRemoved(false),IsInGlobalUpdateTCs(false){++constructed;}
inline CTCBase::~CTCBase(){++destroyed;}

inline void CTCBase::OnSerialise(CPersistContext&,bool){abort();}
inline void CTCBase::OnRemove(){abort();}
inline void CTCBase::ConstructFromParams(const CTCParamsBase&){abort();}
inline void CTCBase::OnCreate(){abort();}
inline void CTCBase::InitialActivate(){abort();}
inline void CTCBase::OnInitialActivate(){abort();}
inline void CTCBase::RenderUpdate(float){abort();}
inline bool CTCBase::HasFrameUpdate()const{return false;}
inline void CTCBase::FrameUpdate(){abort();}
inline void CTCBase::BulletTimeFrameUpdate(){abort();}
inline void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&){abort();}
inline void CTCBase::Copy(const CTCBase&){abort();}
inline void CTCBase::OnDie(){abort();}
inline void CTCBase::OnKill(){abort();}
inline void CTCBase::OnLevelUnload(){abort();}
inline void CTCBase::OnSetInLimbo(bool){abort();}
inline bool CTCBase::Validate(CCharString&)const{abort();}
inline bool CTCBase::IsFreeForDeletion()const{abort();}
inline bool CTCBase::IsSerialiseCreatable()const{abort();}
inline bool CTCBase::IsSerialisableForHeroState()const{abort();}
inline bool CTCBase::IsComponentSerialisable()const{abort();}
inline bool CTCBase::IsDriver()const{abort();}
inline bool CTCBase::IsCopyable()const{abort();}
inline void CTCBase::GlobalUpdate(bool){abort();}
inline void CTCBase::HandleMessage(const NTCMessages::CMessageBase&){abort();}

typedef NInventory::CTCInventoryBase Inventory;
typedef NUISystem::CComponent Widget;
typedef NHeroInformationScreens::CBase Screen;
typedef NHeroInformationScreens::EScreenType ScreenType;
inline CWideString::CWideString():PStringData(0){}
inline CWideString::~CWideString(){}
#ifndef FABLE_TEST_REAL_POINTERS
inline Screen::CBase(){}
#endif
inline Screen::~CBase(){}
inline bool Screen::IsInventoryScreen() const {return true;}
inline Inventory::CTCInventoryBase(CThing& owner):CTCBase(owner){}
inline Inventory::~CTCInventoryBase(){}
inline void Inventory::InitialActivate(){abort();}
inline void Inventory::Copy(const CTCBase&){abort();}
inline void Inventory::OnKill(){abort();}
inline bool Inventory::IsComponentSerialisable()const{return true;}
inline void Inventory::OnSerialise(CPersistContext&,bool){abort();}
inline void Inventory::UpdateMenuScrollButtonsCategory(){abort();}
inline void Inventory::UpdateMenuScrollButtonsItem(){abort();}
inline void Inventory::OpenInventory(){abort();}
inline void Inventory::CloseInventory(){abort();}
inline void Inventory::AddCloseInventoryEvent(){abort();}
inline void Inventory::OnItemSelectedInHand(CThing&,bool&){abort();}
inline void Inventory::OnItemDeselected(long,bool&){abort();}
inline void Inventory::OnItemHighlighted(long){abort();}
inline void Inventory::OnChangeCategory(){abort();}
inline void Inventory::ProcessInventoryInputUp(){abort();}
inline void Inventory::ProcessInventoryInputDown(){abort();}
inline void Inventory::ProcessInventoryInputLeft(){abort();}
inline void Inventory::ProcessInventoryInputRight(){abort();}
inline float Inventory::GetInitialCategoryRepeatDelay()const{abort();}
inline float Inventory::GetContinuedCategoryRepeatDelay()const{abort();}
inline float Inventory::GetInitialItemRepeatDelay()const{abort();}
inline float Inventory::GetContinuedItemRepeatDelay()const{abort();}
inline void Inventory::SetInventorySelectionState(EInventorySelectionState){abort();}
inline CThing* Inventory::GetItemOfTypeInInventory(long){abort();}
inline bool Inventory::GetInventoryShoppingValidity(){abort();}
inline bool Inventory::GetInventoryGuildValidity(){abort();}
inline void Inventory::ProcessButtonAPressed(){abort();}
inline void Inventory::ProcessButtonBPressed(){abort();}
inline void Inventory::ProcessButtonXPressed(){abort();}
inline void Inventory::ProcessButtonYPressed(){abort();}
inline void Inventory::ProcessButtonAHeld(){abort();}
inline void Inventory::ProcessButtonBHeld(){abort();}
inline void Inventory::ProcessButtonXHeld(){abort();}
inline void Inventory::ProcessButtonYHeld(){abort();}
inline void Inventory::ProcessButtonAReleased(){abort();}
inline void Inventory::ProcessButtonBReleased(){abort();}
inline void Inventory::ProcessButtonXReleased(){abort();}
inline void Inventory::ProcessButtonYReleased(){abort();}
inline void Inventory::ProcessDPadUpReleased(){abort();}
inline void Inventory::ProcessDPadDownReleased(){abort();}
inline void Inventory::ProcessDPadLeftReleased(){abort();}
inline void Inventory::ProcessDPadRightReleased(){abort();}
inline void Inventory::ProcessButtonWhitePressed(){abort();}
inline void Inventory::ProcessButtonWhiteReleased(){abort();}
inline void Inventory::ProcessTradeAction(){abort();}
inline void Inventory::ProcessAugmentAction(){abort();}
inline bool Inventory::ProcessQuestActivateAction(){abort();}
inline void Inventory::IncrementQuestCardItemSelection(){abort();}
inline void Inventory::DecrementQuestCardItemSelection(){abort();}
inline void Inventory::ReturnAllConfiscatedItems(){abort();}
inline void Inventory::RemoveAllConfiscatedItems(){abort();}
inline bool Inventory::GetIsEnabled()const{abort();}
inline CWideString Inventory::GetCategoryNameFromAssociation(CThing*)const{abort();}
inline Widget* Inventory::ConstructScreen(Widget*){abort();}
inline void Inventory::GetItemDescription(CWideString&,long,bool)const{abort();}
inline void Inventory::RemoveItemFromInventory(long,long){abort();}
inline bool Inventory::AddItemToInventory(long,long,bool,bool,long,bool){abort();}
inline bool Inventory::AddItemToInventory(CThing&,bool,bool,long,bool){abort();}
inline std::vector<Widget*>& Inventory::GetComponents(){return Components;}
inline void Inventory::OnItemReturnedToInventory(CThing&){abort();}
inline void Inventory::OnItemAdded(long,bool,bool){abort();}
inline void Inventory::ConfiscateItems(const std::vector<NInventory::CItem>&){abort();}

typedef CTCInventoryClothing Menu;
inline CCharString Menu::GetClassTypeName()const{return CCharString();}
inline ETCInterfaceType Menu::GetInterfaceType()const{return TCI_INVENTORY_CLOTHING;}
inline void Menu::OnCreate(){abort();}
inline void Menu::OnInitialActivate(){abort();}
inline void Menu::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&){abort();}
inline void Menu::OnKill(){abort();}
inline void Menu::GlobalUpdate(bool){abort();}
void Menu::OpenInventory(){SetUpSelectedClothes();}
inline void Menu::CloseInventory(){abort();}
inline void Menu::OnItemSelected(long,bool&){abort();}
inline void Menu::OnItemHighlighted(long){abort();}
inline void Menu::OnChangeCategory(){abort();}
inline void Menu::ProcessButtonAReleased(){abort();}
inline void Menu::RemoveItemFromInventory(long,long){abort();}
inline void Menu::GetItemDescription(CWideString&,long,bool)const{abort();}
inline const std::vector<long>& Menu::GetInitialItems()const{abort();}
inline Widget* Menu::ConstructScreen(Widget*){abort();}
inline CWideString Menu::GetScreenName()const{return CWideString();}
inline EPlayerMode Menu::GetPlayerMode()const{return PLAYER_MODE_NAVIGATE_INVENTORY_CLOTHING;}
inline ScreenType Menu::GetScreenType()const{return NHeroInformationScreens::INVENTORY_CLOTHING_SCREEN;}
inline void Menu::OnSerialise(CPersistContext&,bool){abort();}
inline void Menu::OnItemAdded(long,bool,bool){abort();}
inline void Menu::OnItemDeselected(long,bool&){abort();}
static CThing* killed;
static Menu* cleared;
void CThing::Kill(bool flag){
    assert(!killed && !cleared && !flag);
    killed=this;
}
void Menu::ClearClothingMenuEntries(){
    assert(!cleared && killed==PMannequin);
    cleared=this;
}
#ifndef FABLE_TEST_REAL_POINTERS
inline Menu::~CTCInventoryClothing(){}
inline CTCInventoryClothing::CTCInventoryClothing(CThing& owner)
    : NInventory::CTCInventoryBase(owner), PMannequin(0), UseMannequin(false),
      LoadedFromSaveGame(false), ClothingList(0)
{
}
#endif

static Image<CThingBaseDef> thingDef;
static Image<CHeroSuitDef> suit;
static Image<CAppearanceModifierDef> modifier;
static Image<CGameDefinitionManager> database;
static long input[13], selected[6], current;
static unsigned length, fetched, queries, writes;
static const char* request;
static Menu* subject;
typedef CDefClassBase::CSubDefInfo Info;
static Info info;
CCharString::CCharString(const char* text,long n):PStringData(0) {
    assert(n==-1);
    request=text;
}
static const Info* __fastcall lookup(const CDefClassBase* self,void*,const CCharString& name) {
    assert(self==thingDef.ptr() && request);
    ++queries;
    if(!strcmp(request,"CHeroSuitDef")){
        info.DefIndex=37;
        return current%4==0 ? &info : 0;
    }
    assert(!strcmp(request,"CAppearanceModifierDef") && current%4!=0);
    info.DefIndex=43;
    return &info;
}
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const {
    assert(this==subject);
    return *database.ptr();
}
#ifndef FABLE_TEST_REAL_POINTERS
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long i)const{
    assert(this==database.ptr() && i>0);
    current=i;
    ++fetched;
    CDefPointer<const CDefClassBase> p;
    p.Object=thingDef.ptr();
    p.Object->AddRef();
    return p;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long i){
    assert(this==database.ptr());
    CDefPointer<CDefClassBase> p;
    if(current%4==0){
        assert(i==37);
        p.Object=suit.ptr();
    } else {
        assert(i==43);
        modifier.ptr()->SuitPart=static_cast<EClothingSuitPart>(current%6);
        p.Object=modifier.ptr();
    }
    p.Object->AddRef();
    return p;
}
#else
struct DefinitionAccess: CDefinitionManager { typedef CInstantiatedDefInfo Entry; };
typedef DefinitionAccess::Entry Slot;
static Image<Slot> data[44];
static Slot* byIndex[44];
void CDefinitionManager::LoadDef(unsigned long index) const{
    assert(this==database.ptr() && index>0 && index<44);
    CDefClassBase* value;
    if(index==37){
        assert(current%4==0);
        value=suit.ptr();
    } else if(index==43){
        assert(current%4!=0);
        modifier.ptr()->SuitPart=static_cast<EClothingSuitPart>(current%6);
        value=modifier.ptr();
    } else {
        assert(index<=28);
        current=index;
        ++fetched;
        value=thingDef.ptr();
    }
    byIndex[index]->PDef.Object=value;
}
#endif
void Inventory::GetAllSelectedItems(std::vector<long>& items) const {
    assert(subject==this && !items.size() && !subject->CurrentClothingSelected.size());
    std::vector<long> copy(length);
    for(unsigned i=0;i<length;++i)copy[i]=input[i];
    items.swap(copy);
}
template<> long& std::map<EClothingSuitPart,long>::operator[](const EClothingSuitPart& key){
    assert(this==&subject->CurrentClothingSelected);
    assert(key>0 && key<=5 && key==current%6 && current%4!=0);
    ++writes;
    return selected[key];
}

int main(){
    prepare();

    {
        struct Roots: Inventory, Screen {
            Roots(CThing& owner): Inventory(owner){}
            virtual ETCInterfaceType GetInterfaceType()const{return TCI_INVENTORY_CLOTHING;}
            virtual CCharString GetClassTypeName()const{return CCharString();}
            virtual void OnItemSelected(long,bool&){abort();}
            virtual EPlayerMode GetPlayerMode()const{return PLAYER_MODE_NULL;}
            virtual ScreenType GetScreenType()const{return NHeroInformationScreens::NULL_SCREEN_TYPE;}
            virtual CWideString GetScreenName()const{return CWideString();}
        } roots(*things[1].ptr());
        assert(&roots.GetParentThing()==things[1].ptr());
    }
    assert(constructed==1 && destroyed==1);
    constructed=destroyed=0;
#ifndef FABLE_TEST_REAL_POINTERS
    {std::map<long,CEnginePrimitiveHandle> morphs;assert(morphs.size()==0);}
    {std::map<EClothingSuitPart,long> parts;assert(parts.size()==0);}
    {std::map<Widget*,long> entries;assert(entries.size()==0);}
#endif
    {Pointer check(things[0].ptr());assert(check.Get()==things[0].ptr());}
    {
        struct Probe:Menu {
            Probe(CThing& owner):Menu(owner){}
        } sample(*things[2].ptr());
        assert(&sample.GetParentThing()==things[2].ptr());
    }
    assert(constructed==1 && destroyed==1);
    constructed=destroyed=0;


#ifdef FABLE_TEST_REAL_POINTERS
    for(int i=0;i<44;++i)byIndex[i]=data[i].ptr();
    put(database.data,0xa4,byIndex);
#endif
    void* methods[25]={0};
    methods[14]=reinterpret_cast<void*>(&lookup);
    put(thingDef.data,0,methods);
    put(thingDef.data,28,database.ptr());
    unsigned refs=7;
    memcpy(thingDef.data+4,&refs,4);
    memcpy(suit.data+4,&refs,4);
    memcpy(modifier.data+4,&refs,4);
    for(unsigned trial=0;trial<4096;++trial){
        cleared=0;
        Menu menu(*things[trial%4].ptr());
        subject=&menu;
        long expected[6]={0};
        memset(selected,0,sizeof(selected));
        length=trial%14;
        unsigned nf=0,nq=0,nw=0;
        fetched=queries=writes=0;
        for(unsigned j=0;j<length;++j){
            long n=long((trial*17+7*j)%34)-5;
            input[j]=n;
            if(n<=0)continue;
            ++nf;
            ++nq;
            if(n%4==0)continue;
            ++nq;
            if(n%6==0)continue;
            expected[n%6]=n;
            ++nw;
        }
        if(trial&1){
            typedef std::_Rb_tree_node<std::pair<EClothingSuitPart const,long> > Node;
            Node* node=new(malloc(sizeof(Node))) Node();
            std::_Rb_tree_node_base* root=0;
            memcpy(&root,&menu.CurrentClothingSelected,4);
            node->_M_parent=root;
            node->_M_left=node->_M_right=0;
            node->_M_color=true;
            root->_M_parent=root->_M_left=root->_M_right=node;
            unsigned one=1;
            memcpy(reinterpret_cast<unsigned char*>(&menu.CurrentClothingSelected)+4,&one,4);
        }
        menu.OpenInventory();
        assert(fetched==nf && queries==nq && writes==nw);
        assert(!memcmp(expected,selected,sizeof(selected)));
        assert(!memcmp(thingDef.data+4,&refs,4) && !memcmp(suit.data+4,&refs,4));
        assert(!memcmp(modifier.data+4,&refs,4));
    }
    puts("005b4795_TEST PASS 4096 selected clothing lists");
    return 0;
}
