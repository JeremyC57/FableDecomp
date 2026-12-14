#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <cwchar>
#include "engine/NUISystem_EActionType.h"
template<class T> static T& offset(void* p,unsigned n){return *reinterpret_cast<T*>(static_cast<char*>(p)+n);}
struct Narrow {const char* text;unsigned length,capacity,refs;char store[128];};
struct Wide {wchar_t* text;wchar_t* end;wchar_t* limit;unsigned refs;wchar_t store[140];};
static Narrow narrowPool[512];static Wide widePool[768];static unsigned narrows,wides;
static Narrow* narrow(const char* s){unsigned i=0;for(;i<narrows;++i)if(!strcmp(s,narrowPool[i].text))return narrowPool+i;assert(narrows<512&&strlen(s)<128);Narrow* n=narrowPool+narrows++;strcpy(n->store,s);n->text=n->store;n->length=strlen(s);n->capacity=n->length+1;n->refs=1;return n;}
static Wide* wide(const wchar_t* s){for(unsigned i=0;i<wides;++i)if(!wcscmp(s,widePool[i].text))return widePool+i;assert(wides<768&&wcslen(s)<140);Wide* w=widePool+wides++;wcscpy(w->store,s);w->text=w->store;w->end=w->text+wcslen(s);w->limit=w->end+1;w->refs=1;return w;}
static bool fixtureServices();
class CCharString {public:Narrow* b;CCharString(const char*,long=-1);CCharString(const CCharString&);~CCharString();bool operator!=(const char*)const;const char* str()const{return b?b->text:"";}};
inline CCharString::CCharString(const char* s,long n):b(narrow(s?s:"")){assert(n==-1);}
inline CCharString::CCharString(const CCharString& s):b(s.b){}
inline CCharString::~CCharString(){}
inline bool CCharString::operator!=(const char* p)const{return strcmp(str(),p)!=0;}
inline CCharString __fastcall operator+(const CCharString& a,const char* b){char tmp[128];sprintf(tmp,"%s%s",a.str(),b);return CCharString(tmp);}
inline CCharString __fastcall operator+(const char* a,const CCharString& b){char tmp[128];sprintf(tmp,"%s%s",a,b.str());return CCharString(tmp);}
inline CCharString __fastcall GFIntToCharString(long n){char tmp[32];sprintf(tmp,"%ld",n);return CCharString(tmp);}
class CWideString {public:Wide* b;CWideString();CWideString(const wchar_t* s):b(wide(s)){}CWideString(const CWideString&);~CWideString();const CWideString& operator=(const CWideString&);const CWideString& operator+=(const CWideString&);const CWideString& operator+=(const wchar_t*);const wchar_t* str()const{return b?b->text:L"";}};
inline CWideString::CWideString():b(wide(L"")){}
inline CWideString::CWideString(const CWideString& s):b(s.b){}
inline CWideString::~CWideString(){}
inline const CWideString& CWideString::operator=(const CWideString& s){b=s.b;return *this;}
inline const CWideString& CWideString::operator+=(const wchar_t* p){wchar_t buffer[140];wcscpy(buffer,str());wcscat(buffer,p);b=wide(buffer);return *this;}
inline const CWideString& CWideString::operator+=(const CWideString& s){return *this+=s.str();}
inline CWideString __fastcall GFIntToWideString(long value){wchar_t tmp[24];swprintf(tmp,L"%ld",value);return CWideString(tmp);}
class CTCInventoryStats{public:static CWideString __fastcall GetXString();};
inline CWideString __fastcall CTCInventoryStats::GetXString(){return CWideString(L" x");}
namespace NUISystem {class CComponent{};class CList{};class CViewport{};}
namespace std {
template<class T>class allocator{};template<class T>struct less{};template<class A,class B>struct pair{A first;B second;~pair(){}};
template<class T,class A=allocator<T> >class vector{public:T* first;T* last;T* cap;vector(T* b=0,T* e=0):first(b),last(e),cap(e){}~vector(){}};
template<class T>struct _Select1st{};template<class T>struct _Nonconst_traits{};
struct _Rb_tree_node_base{unsigned color;_Rb_tree_node_base* up,*left,*right;};
template<class V>struct Node:_Rb_tree_node_base{V value;Node(const V& v):value(v){}};
template<class V,class T>struct _Rb_tree_iterator{_Rb_tree_node_base* n;_Rb_tree_iterator(_Rb_tree_node_base* n=0):n(n){}_Rb_tree_iterator(const _Rb_tree_iterator& x):n(x.n){}};
static _Rb_tree_node_base* makeHeader(){_Rb_tree_node_base* h=new _Rb_tree_node_base;h->up=0;h->left=h->right=h;h->color=0;return h;}
template<class V>static void clearNodes(_Rb_tree_node_base* n){if(n){clearNodes<V>(n->left);clearNodes<V>(n->right);delete (Node<V>*)n;}}
template<class K,class V,class G,class C,class A>class _Rb_tree{public:_Rb_tree_node_base* header;unsigned size,flags;typedef _Rb_tree_iterator<V,_Nonconst_traits<V> > It;
 It insert_unique(It,const V&);
};
template<class K,class V,class G,class C,class A>_Rb_tree_iterator<V,_Nonconst_traits<V> > _Rb_tree<K,V,G,C,A>::insert_unique(It hint,const V& value){
 _Rb_tree_node_base* p=header;_Rb_tree_node_base** child=&header->up;
 while(*child){p=*child;K k=((Node<V>*)p)->value.first;if(k==value.first)return It(p);child=value.first<k?&p->left:&p->right;}
 Node<V>* n=new Node<V>(value);n->up=p;n->left=n->right=0;n->color=1;*child=n;
 if(!size)header->left=header->right=n;
 else {if(value.first<((Node<V>*)header->left)->value.first)header->left=n;if(((Node<V>*)header->right)->value.first<value.first)header->right=n;}
 ++size;return It(n);
}
template<class K,class V,class C=less<K>,class A=allocator<pair<const K,V> > >class map {
 public:typedef pair<const K,V> Value;typedef _Rb_tree<K,Value,_Select1st<Value>,C,A> Tree;Tree tree;
 map(){tree.header=makeHeader();tree.flags=tree.size=0;}
 map(const map& o){tree.header=makeHeader();tree.flags=tree.size=0;copyNodes(o.tree.header->up);}
 void copyNodes(_Rb_tree_node_base* n){if(n){Node<Value>* t=(Node<Value>*)n;put(t->value.first,t->value.second);copyNodes(n->left);copyNodes(n->right);}}
 ~map(){clearNodes<Value>(tree.header->up);delete tree.header;}
 V& operator[](K const&);
 void put(K k,V v){Value p={k,v};tree.insert_unique(typename Tree::It(tree.header),p);}
};
inline void* __fastcall __copy_trivial(const void* first,const void* last,void* out) {
    size_t bytes=static_cast<const char*>(last)-static_cast<const char*>(first);
    memmove(out,first,bytes);return static_cast<char*>(out)+bytes;
}
template<size_t N>class bitset{public:bool test(unsigned)const;};
}
using namespace NUISystem;
typedef std::map<long,long> LongMap;typedef std::map<CComponent*,long> CountMap;typedef std::map<CComponent*,CList*> ListMap;typedef std::map<CComponent*,std::pair<CWideString,long> > LabelMap;
template class std::_Rb_tree<long,LongMap::Value,std::_Select1st<LongMap::Value>,std::less<long>,std::allocator<LongMap::Value> >;
template class std::_Rb_tree<CComponent*,CountMap::Value,std::_Select1st<CountMap::Value>,std::less<CComponent*>,std::allocator<CountMap::Value> >;
template class std::_Rb_tree<CComponent*,ListMap::Value,std::_Select1st<ListMap::Value>,std::less<CComponent*>,std::allocator<ListMap::Value> >;
template class std::_Rb_tree<CComponent*,LabelMap::Value,std::_Select1st<LabelMap::Value>,std::less<CComponent*>,std::allocator<LabelMap::Value> >;
struct RefBlock{long count;void (__fastcall* release)(void*);void* owner;};
template<class T>class CCountedPointer{public:T* data;void* info;CCountedPointer(T*);CCountedPointer():data(0),info(0){}};
template<class T>class CDefPointer{public:T* p;CDefPointer(T* p=0):p(p){}CDefPointer(const CDefPointer& o):p(o.p){}~CDefPointer(){}};
struct Blob{unsigned words[256];};static unsigned seed;
static bool bit(unsigned i){return (seed&(1u<<i))!=0;}
inline CWideString __fastcall operator+(const CWideString& a,const CWideString& b){CWideString c(a);c+=b;return c;}
struct Part{unsigned* vt;const char* name;CWideString text;std::vector<CCountedPointer<CComponent> > children;CCountedPointer<CComponent> values[6];};
static unsigned baseTable[165],listTable[165],viewTable[165],used,childAdds,frameAdds,viewAdds,initCount,stateCalls;
static Part parts[256],*top,*menu,*frame,*view,*buy,*gold,*categories[3],*groups[3],*titles[3];
static const char* groupKeys[]={"PC_TRADING_CLOTHING_LIST","PC_TRADING_WEAPONS_LIST","PC_TRADING_ITEMS_LIST"};
static const char* entryKeys[]={"PC_TRADING_MENU_CLOTHING_ENTRY","PC_TRADING_MENU_WEAPONS_ENTRY","PC_TRADING_MENU_ITEMS_ENTRY"};
static const char* textKeys[]={"PC_TEXT_CLOTHING","PC_TEXT_WEAPONS","PC_TEXT_ITEMS"};
static unsigned listSizes[256],addedChildren[256],subtitles[3],names[3];
static Part* create(const char* s,int type=0){assert(used<256);Part* p=parts+used++;p->vt=type==1?listTable:type==2?viewTable:baseTable;p->name=narrow(s)->text;p->text=CWideString(L"Goods");p->children.first=p->children.last=p->values;p->children.cap=p->values+6;return p;}
static void attach(Part* p,Part* child){assert(p->children.last!=p->children.cap);p->children.last->data=(CComponent*)child;p->children.last->info=0;++p->children.last;}
static Part* lookup(Part*,const char*);static unsigned nameSets;
struct Interface{
 virtual CComponent* find(CCharString n){return (CComponent*)lookup((Part*)this,n.str());}
 virtual void init(){assert((Part*)this==menu);++initCount;}
 virtual void change(unsigned n){assert((Part*)this==menu&&n==5);++stateCalls;}
 virtual std::vector<CCountedPointer<CComponent> >& children(){return ((Part*)this)->children;}
 virtual void add(CCountedPointer<CComponent>& p){assert(p.data&&p.info);++childAdds;++addedChildren[(Part*)this-parts];}
 virtual void place(CComponent* p){assert((Part*)this==frame&&p);++frameAdds;}
 virtual void fake(CComponent* p){assert((Part*)this==view&&p);++viewAdds;}
 virtual void offsets(unsigned n){assert(n);listSizes[(Part*)this-parts]=n;}
 virtual CComponent* first(unsigned t){assert(t==6);return (CComponent*)this;}
 virtual const CWideString& get(){return ((Part*)this)->text;}
 virtual void set(const CWideString& s,bool a,bool b){assert(a&&b);((Part*)this)->text=s;}
 virtual CCharString getName(){return CCharString(((Part*)this)->name);}
 virtual void setName(const CCharString& s){assert(*s.str());++nameSets;}
 virtual void defaultChild(long x){assert(x==0);}
 virtual void* destroy(unsigned x){assert(x==1);return this;}
};
static Interface api;
static void vtables(){unsigned* v=*(unsigned**)&api;baseTable[0]=v[14];baseTable[3]=v[0];baseTable[9]=v[8];baseTable[43]=v[1];baseTable[48]=v[2];baseTable[53]=v[3];baseTable[59]=baseTable[60]=v[4];baseTable[124]=v[5];baseTable[142]=v[9];baseTable[144]=v[10];baseTable[83]=v[12];baseTable[84]=v[11];memcpy(listTable,baseTable,sizeof baseTable);listTable[145]=listTable[146]=v[4];listTable[157]=listTable[158]=v[13];listTable[156]=v[7];memcpy(viewTable,baseTable,sizeof baseTable);viewTable[142]=v[6];}
namespace NUISystem {
class CManager{public:static CManager* __fastcall GetInstance();static void __fastcall OnOpenMenus();CComponent* CreateComponent(const CCharString&,bool);};
inline CManager* __fastcall CManager::GetInstance(){extern Blob consoleManager;return (CManager*)&consoleManager;}
inline CComponent* CManager::CreateComponent(const CCharString& s,bool flag){assert(!flag);if(!strcmp(s.str(),"UI_TRADING_MENU"))return (CComponent*)menu;return (CComponent*)create(s.str(),!strcmp(s.str(),"UI_SUB_LIST"));}
}
static void __fastcall ignoreReleased(void* p){assert(p);}
template<class T>CCountedPointer<T>::CCountedPointer(T* x):data(x),info(0){if(x){RefBlock* q=new RefBlock;q->count=1;q->release=ignoreReleased;q->owner=x;info=q;}}
template class CCountedPointer<CComponent>;
class CDefClassBase{};class CHairCardDef{};class CTattooDef{};class CPlayer;class CThing{public:CPlayer& GetPlayer();};class CThingPlayerCreature{};class CPlayer {public:const CThingPlayerCreature* PeekPControlledCreature()const;CThingPlayerCreature* GetPControlledCreature()const;};
class CPlayerManager{public:const CPlayer& GetMainPlayer()const;};
class CDefinitionManager {friend bool ::fixtureServices();protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);public:long GetGlobalIndexFromClassIndex(const CCharString&,long)const;long GetDefGlobalIndexFromName(const CCharString&)const;CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager{public:static CGameDefinitionManager& __fastcall Get();};class CTCBase {friend bool ::fixtureServices();protected:const CGameDefinitionManager& GetDefinitionManager()const;};
class CMainGameComponent{protected:static CMainGameComponent* PMainGameComponent;};
class C2DBoxF{public:float x[4];};
namespace NInventory {class CTCInventoryBase {friend bool ::fixtureServices();protected:long GetHighlightedItem()const;void SetNumberOfSelectedItemOwned(long);public:virtual void OpenInventory();void SetInventoryAnimRenderBox(const C2DBoxF&);CThing* GetBuildingThing()const;void GetAllItems(std::vector<std::pair<long,long> >&)const;};}
template<class T>class CIVCountedPointer{public:T* p;CIVCountedPointer(T* p):p(p){}~CIVCountedPointer(){}};class CBankFile{public:bool EntryExists(unsigned long)const;};namespace NGameText {class CDataBankTextEntry{};class CTextEntry{public:CWideString GetText()const;};class CDataBank{public:const CDataBankTextEntry* GetTextInfo(unsigned long)const;CIVCountedPointer<const CTextEntry> GetPTextEntry(unsigned long,bool)const;const CWideString GetTextBySymbol(const CCharString&)const;};}
enum EUIInventoryCategory{TREASURE,POTIONS,GIFTS,PRODUCE,OTHER};class CTCInventoryItem {public:static long __fastcall GetInventoryCategory(long);static EUIInventoryCategory __fastcall GetUIInventoryCategory(long);static bool __fastcall IsBuyable(long);static CDefPointer<const CHairCardDef> __fastcall GetHairCardDef(long);static CDefPointer<const CTattooDef> __fastcall GetTattooCardDef(long);};
class CTCShop{public:unsigned long GetName()const;std::vector<long> GetWantedItemsList()const;const LongMap GetStockList()const;bool IsTitleShop()const;bool IsTattooShop()const;bool IsBarberShop()const;long GetMaxStock(long)const;};
class CTCInventoryTrade {friend bool ::fixtureServices();public:enum EItem_Menu_Type{CLOTHES,WEAPON,ITEM};virtual void OpenInventory();void ResetInventoryTradeItems();void InitialiseSellableItems();CComponent* ConstructSpecialShopList(const std::vector<std::pair<long,long> >&,CCharString&);bool AddSellItemToList(long,long,CList*,CViewport*,bool);bool AddBuyItemToList(long,long,CList*,CViewport*,bool);void AddWantedItemToList(long,CList*,CViewport*);
private:bool AddItemOfTypeToInventory(long,long);void ConstructSubtitles(CComponent*,LabelMap&);std::pair<unsigned long,unsigned long> RefreshEntriesAmountsAndAvailabilities(CComponent*,ListMap&);
};
static Blob trade,shop,building,playerThing,heroStats,inventory,mainGame,textBank,itemDefs[6],subDefs[6],hair,tattoo;static CPlayer player;static CPlayerManager players;static CGameDefinitionManager definitions;static unsigned typeTable[25],subInfo[6],resetCalls,attachCalls,refreshCalls,subtitleCalls;
static long assignedGroups[3];static long stock[6],own[6],expectedStock[6],outOfStock[6],shown[6],added[6],addedQty[6],expectedTotals[3];
static bool hasTitle(unsigned k){return (k+seed/13)%5==0;}
static bool isHair(unsigned k){return (k+seed/5)%7==1;}
static bool isTat(unsigned k){return (k+seed/11)%8==2;}
static bool buyable(unsigned k){return (k+seed/17)%5!=1;}
static unsigned shopType(){return (seed/11)%4;}
CMainGameComponent* CMainGameComponent::PMainGameComponent=(CMainGameComponent*)&mainGame;
inline const CThingPlayerCreature* CPlayer::PeekPControlledCreature()const{assert(this==&player);return (CThingPlayerCreature*)&playerThing;}
inline const CPlayer& CPlayerManager::GetMainPlayer()const{assert(this==&players);return player;}
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager()const{return definitions;}
inline CThing* NInventory::CTCInventoryBase::GetBuildingThing()const{assert(this==(CTCInventoryBase*)&trade);return (CThing*)&building;}
inline void NInventory::CTCInventoryBase::GetAllItems(std::vector<std::pair<long,long> >& v)const{assert(this==(CTCInventoryBase*)&inventory||this==(CTCInventoryBase*)&trade);unsigned n=0;for(unsigned i=0;i<6;++i)n+=own[i]!=0;if(!n)return;
 v.first=(std::pair<long,long>*)::operator new(n*sizeof(*v.first));v.last=v.first;v.cap=v.first+n;for(i=0;i<6;++i)if(own[i]){v.last->first=10+i;v.last->second=own[i];++v.last;}}
static unsigned* __fastcall getTitle(Blob* self,void*,const CCharString& s){unsigned k=self-itemDefs;assert(k<6&&!strcmp(s.str(),"CHeroTitleDef"));return hasTitle(k)?subInfo+k:0;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)const{if(n==7){extern Blob misc; ++misc.words[1];return (CDefClassBase*)&misc;}assert(n>=10&&n<16);++itemDefs[n-10].words[1];return (CDefClassBase*)(itemDefs+n-10);}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n){assert(n>=30&&n<36);++subDefs[n-30].words[1];return (CDefClassBase*)(subDefs+n-30);}
inline const LongMap CTCShop::GetStockList()const{assert(this==(CTCShop*)&shop);LongMap m;for(unsigned i=0;i<6;++i)if(stock[i]>=0)m.put(10+i,stock[i]);return m;}
inline bool CTCShop::IsTitleShop()const{return shopType()==1;}
inline bool CTCShop::IsTattooShop()const{return shopType()==2;}
inline bool CTCShop::IsBarberShop()const{return shopType()==3;}
long CTCShop::GetMaxStock(long n)const{assert(n>=10&&n<16);return (seed+n)%3;}
inline bool __fastcall CTCInventoryItem::IsBuyable(long n){return buyable(n-10);}
inline CDefPointer<const CHairCardDef> __fastcall CTCInventoryItem::GetHairCardDef(long n){if(!isHair(n-10))return 0;++hair.words[1];return (CHairCardDef*)&hair;}
inline CDefPointer<const CTattooDef> __fastcall CTCInventoryItem::GetTattooCardDef(long n){if(!isTat(n-10))return 0;++tattoo.words[1];return (CTattooDef*)&tattoo;}
inline const CWideString NGameText::CDataBank::GetTextBySymbol(const CCharString& s)const{assert(this==(CDataBank*)&textBank);wchar_t text[100];swprintf(text,L"%S",s.str());return CWideString(text);}
inline void CTCInventoryTrade::ResetInventoryTradeItems(){++resetCalls;}
inline bool CTCInventoryTrade::AddItemOfTypeToInventory(long id,long qty){assert(id>=10&&id<16&&qty>0);++added[id-10];addedQty[id-10]=qty;return true;}
struct Component {unsigned key;Blob* ptr;};
static void prepareThing(Blob& thing,Component* slots,unsigned count){std::vector<Component>& list=offset<std::vector<Component> >(&thing,0x44);list.first=slots;list.cap=list.last=slots+count;for(unsigned i=0;i<count;++i)thing.words[8+slots[i].key/32]|=1u<<(slots[i].key%32);}
static void freeRawTree(std::_Rb_tree_node_base* n){if(n){freeRawTree(n->left);freeRawTree(n->right);::operator delete(n);}}
struct Link {Link* next,*prev;long n;};
class CASoundManager{};CASoundManager* PSoundManager=0;
namespace NHeroInformationScreens {
enum EScreenType{SCREEN_ZERO};class CBase{};class CManager{public:const CBase* GetCurrentScreen();void SelectScreenOfType(EScreenType);};
}
class CPlayerGui{public:NHeroInformationScreens::CManager* GetPHeroInfoScreensManager()const;};
template<class T>class CTBaseSingletonNoDefaultAlloc {private:static CCountedPointer<T> PClass;};
template<class T>CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
template class CTBaseSingletonNoDefaultAlloc<CPlayerGui>;
Blob misc;Blob consoleManager;
static Blob engine,display,sound,screen,tradeDef,textEntry;static CPlayerGui gui;static NHeroInformationScreens::CManager screens;
static unsigned soundVT[80],engineVT[80],tradeVT[100],secondVT[8],screenVT[8],managerVT[64];
static unsigned soundCalls,openMenus,renderCalls,selectedScreens,physicalOpen,boxCalls,closeCalls,ownedCalls,sellSet,specialSet,clearActions,managerTrade,playerSet;
static unsigned renderTotals[3][3],renderCallsByType[3],wanted[6];static Part* links[200];static int parents[200];static unsigned linkCount;
static bool enabled(){return bit(1);}
static CComponent* __fastcall noop(void* p,void*){return (CComponent*)p;}
static void __fastcall setSound(void*,void*,long flags,float gain,float duration){unsigned codes[]={16,64,128};assert(soundCalls<3&&flags==long(codes[soundCalls])&&gain==0&&duration==500);++soundCalls;}
static void __fastcall setRendering(void*,void*,bool flag){assert(!flag);++renderCalls;}
static void __fastcall setPlayer(void*,void*,CThingPlayerCreature* p){assert(p==(CThingPlayerCreature*)&playerThing);++playerSet;}
static bool __fastcall isTrade(void*,void*){return bit(5);}
static int __fastcall currentScreen(void*,void*){return 23;}
static bool __fastcall valid(void*,void*){return bit(3);}
static bool __fastcall isEnabled(void*,void*){return enabled();}
static void __fastcall closeIt(void*,void*){++closeCalls;}
static void __fastcall clearParams(void*,void*){++clearActions;}
static void __fastcall setTrade(void*,void*,CTCInventoryTrade* t){assert(t==(CTCInventoryTrade*)&trade);++managerTrade;}
inline void __fastcall CManager::OnOpenMenus(){++openMenus;}
inline CPlayer& CThing::GetPlayer(){return player;}
inline CThingPlayerCreature* CPlayer::GetPControlledCreature()const{return (CThingPlayerCreature*)&playerThing;}
inline NHeroInformationScreens::CManager* CPlayerGui::GetPHeroInfoScreensManager()const{return &screens;}
inline const NHeroInformationScreens::CBase* NHeroInformationScreens::CManager::GetCurrentScreen(){return (CBase*)&screen;}
inline void NHeroInformationScreens::CManager::SelectScreenOfType(EScreenType type){assert(type==6);++selectedScreens;}
inline void NInventory::CTCInventoryBase::OpenInventory(){++physicalOpen;}
inline void NInventory::CTCInventoryBase::SetInventoryAnimRenderBox(const C2DBoxF& b){for(unsigned i=0;i<4;++i)assert(b.x[i]==float(i)+0.5f);++boxCalls;}
long NInventory::CTCInventoryBase::GetHighlightedItem()const{return bit(4)?14:-1;}
inline void NInventory::CTCInventoryBase::SetNumberOfSelectedItemOwned(long n){assert(n==14);++ownedCalls;}
inline CGameDefinitionManager& __fastcall CGameDefinitionManager::Get(){return definitions;}
inline long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString& s,long n)const{assert(n==1&&!strcmp(s.str(),"UI_MISC_THINGS_DEF"));return 7;}
static const char* const categoriesNames[]={"FOOD","MELEE_WEAPONS","RANGED_WEAPONS","CLOTHES_HEADWEAR","CLOTHES_TORSO_WEAR","CLOTHES_GLOVES","CLOTHES_LEGWEAR","CLOTHES_FOOTWEAR","CLOTHES_SUITS","GIFTS","TROPHIES","POTIONS"};
inline long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& s)const{for(unsigned i=0;i<12;++i)if(!strcmp(s.str()+19,categoriesNames[i]))return i;assert(false);return -1;}
inline long __fastcall CTCInventoryItem::GetInventoryCategory(long id){return (seed/3+id-10)%13;}
inline EUIInventoryCategory __fastcall CTCInventoryItem::GetUIInventoryCategory(long id){return (EUIInventoryCategory)((seed/7+id)%6);}
inline unsigned long CTCShop::GetName()const{return bit(2)?33:0;}
bool CBankFile::EntryExists(unsigned long n)const{assert(n==33);return bit(6);}
inline const NGameText::CDataBankTextEntry* NGameText::CDataBank::GetTextInfo(unsigned long n)const{assert(n==33);return bit(7)?(CDataBankTextEntry*)&textEntry:0;}
inline CIVCountedPointer<const NGameText::CTextEntry> NGameText::CDataBank::GetPTextEntry(unsigned long n,bool must)const{assert(n==33&&must);if(!bit(8))return (CTextEntry*)0;++textEntry.words[1];return (CTextEntry*)&textEntry;}
inline CWideString NGameText::CTextEntry::GetText()const{return CWideString(L"Shop Name");}
inline std::vector<long> CTCShop::GetWantedItemsList()const {unsigned count=0;for(unsigned i=0;i<6;++i)count+=wanted[i];long* data=count?(long*)::operator new(sizeof(long)*count):0;long* end=data;for(i=0;i<6;++i)if(wanted[i])*end++=10+i;return std::vector<long>(data,end);}
inline void CTCInventoryTrade::InitialiseSellableItems(){++sellSet;}
inline CComponent* CTCInventoryTrade::ConstructSpecialShopList(const std::vector<std::pair<long,long> >& v,CCharString& n){const char* expected[]={"","UI_TITLESHOP_MENU","UI_TATOOIST_MENU","UI_BARBER_MENU"};assert(shopType()&&!strcmp(n.str(),expected[shopType()]));unsigned count=0;for(unsigned i=0;i<6;++i)if(own[i]&&(shopType()==1||(shopType()==2?isTat(i):isHair(i)))){assert(v.first+count<v.last&&v.first[count].first==long(10+i)&&v.first[count].second==own[i]);++count;}assert(unsigned(v.last-v.first)==count);++specialSet;return bit(9)?0:(CComponent*)menu;}
static unsigned mainCat(unsigned i){long c=(seed/3+i)%13;return c==1||c==2?1:c>=3&&c<=8?0:2;}
static bool displayItem(unsigned mode,long id,long qty,CList* list,CViewport* v,bool selected){assert(id>=10&&id<16&&list&&(Part*)v==view&&!selected);unsigned k=id-10;assert(mode>1||!isHair(k)&&!isTat(k));++renderCallsByType[mode];bool show=(seed+k)%4!=1;if(mode==2||show)renderTotals[mode][mainCat(k)]+=qty;return show;}
inline bool CTCInventoryTrade::AddSellItemToList(long id,long qty,CList* list,CViewport* v,bool flag){return displayItem(0,id,qty,list,v,flag);}
inline bool CTCInventoryTrade::AddBuyItemToList(long id,long qty,CList* list,CViewport* v,bool flag){return displayItem(1,id,qty,list,v,flag);}
inline void CTCInventoryTrade::AddWantedItemToList(long id,CList* list,CViewport* v){displayItem(2,id,1,list,v,false);}
inline void CTCInventoryTrade::ConstructSubtitles(CComponent* l,LabelMap& labels){assert(l&&(char*)&labels>=(char*)&trade+0x1b0&&(char*)&labels<=(char*)&trade+0x1c8);++subtitleCalls;}
inline std::pair<unsigned long,unsigned long> CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilities(CComponent* at,ListMap& m){assert(at&&(char*)&m>=(char*)&trade+0x180&&(char*)&m<=(char*)&trade+0x198);++refreshCalls;std::pair<unsigned long,unsigned long> p={0,0};return p;}
static Part* lookup(Part* p,const char* s){
 if(!strcmp(s,"UI_SCROLLING_VIEWPORT_TEXT_AREA"))return view;if(!strcmp(s,"UI_GOLD_AMOUNT_TRADE_SCREEN"))return bit(2)?gold:0;if(!strcmp(s,"UI_TRADING_MENU_SCREEN")&&!bit(4))return 0;
 for(unsigned i=0;i<linkCount;++i)if(parents[i]==p-parts&&!strcmp(links[i]->name,s))return links[i];
 assert(linkCount<200);Part* n=create(s,strstr(s,"LIST")!=0);parents[linkCount]=p-parts;links[linkCount++]=n;
 if(!strcmp(s,"UI_TRADING_GOODS_LIST")){const char* names[]={"UI_TRADING_MENU_CLOTHING_ENTRY","UI_TRADING_MENU_WEAPONS_ENTRY","UI_TRADING_MENU_ITEMS_ENTRY","OTHER_ENTRY"};for(i=0;i<4;++i)if((seed>>(i+3))&1)attach(n,create(names[i]));}
 else if(strstr(s,"_LIST")){if(bit(3))attach(n,create("item"));}
 return n;
}
static void scenario(unsigned state){
 seed=state;used=linkCount=resetCalls=attachCalls=refreshCalls=subtitleCalls=initCount=stateCalls=nameSets=0;
 soundCalls=openMenus=renderCalls=selectedScreens=physicalOpen=boxCalls=closeCalls=ownedCalls=sellSet=specialSet=clearActions=managerTrade=playerSet=0;
 memset(&trade,0,sizeof trade);memset(addedChildren,0,sizeof addedChildren);memset(renderTotals,0,sizeof renderTotals);memset(renderCallsByType,0,sizeof renderCallsByType);memset(added,0,sizeof added);memset(addedQty,0,sizeof addedQty);
 menu=create("UI_TRADING_MENU",1);view=create("viewport",2);gold=create("gold");top=create("root",1);
 unsigned maps[]={0x144,0x150,0x180,0x18c,0x198,0x1a4,0x1b0,0x1bc,0x1c8,0x200,0x20c};
 for(unsigned i=0;i<11;++i)offset<std::_Rb_tree_node_base*>(&trade,maps[i])=std::makeHeader();
 Link* stockRoot=(Link*)::operator new(sizeof(Link));stockRoot->next=stockRoot->prev=stockRoot;offset<Link*>(&trade,0x140)=stockRoot;
 offset<CPlayerManager*>(&mainGame,0x1c)=&players;offset<Blob*>(&mainGame,0x14)=&textBank;offset<Blob*>(&mainGame,0x28)=&display;offset<Blob*>(&display,0x2c)=&engine;
 offset<Blob*>(&trade,4)=&playerThing;offset<Blob*>(&trade,0x68)=&tradeDef;tradeDef.words[1]=textEntry.words[1]=misc.words[1]=1;
 for(i=0;i<4;++i)offset<float>(&tradeDef,0xa4+4*i)=float(i)+0.5f;
 trade.words[0]=(unsigned)tradeVT;offset<unsigned*>(&trade,0x130)=secondVT;sound.words[0]=(unsigned)soundVT;engine.words[0]=(unsigned)engineVT;screen.words[0]=(unsigned)screenVT;consoleManager.words[0]=(unsigned)managerVT;
 PSoundManager=bit(0)?(CASoundManager*)&sound:0;offset<long>(&heroStats,0x3c)=100+(seed%200);
 Component buildingComps[]={{83,&shop}};Component playerComps[]={{4,&heroStats},{17,&inventory}};prepareThing(building,buildingComps,1);prepareThing(playerThing,playerComps,2);
 for(i=0;i<6;++i){itemDefs[i].words[0]=(unsigned)typeTable;itemDefs[i].words[7]=(unsigned)&definitions;itemDefs[i].words[1]=subDefs[i].words[1]=1;subInfo[i]=30+i;
  own[i]=(seed+i)%4!=1?1+(seed+i)%5:0;stock[i]=int((seed/7+i*3)%6)-2;wanted[i]=((seed>>(i+2))&1); }
 hair.words[1]=tattoo.words[1]=1;((CTCInventoryTrade*)&trade)->CTCInventoryTrade::OpenInventory();
 assert(openMenus==1&&renderCalls==1&&soundCalls==3*unsigned(bit(0))&&playerSet==1&&selectedScreens==unsigned(!bit(5))&&physicalOpen==1&&resetCalls==1&&boxCalls==1&&ownedCalls==unsigned(bit(4)));
 assert(closeCalls==unsigned(!enabled())&&offset<bool>(&trade,0x15c)==bit(3)&&(!selectedScreens||offset<long>(&trade,0x174)==23));
 assert(clearActions==unsigned(enabled())&&managerTrade==unsigned(enabled())&&sellSet==unsigned(enabled()&&!shopType())&&specialSet==unsigned(enabled()&&shopType()));
 bool normal=enabled()&&!shopType();bool opened=normal||(enabled()&&shopType()&&!bit(9));assert(initCount==unsigned(opened)&&stateCalls==unsigned(opened)&&refreshCalls==3*unsigned(normal)&&subtitleCalls==3*unsigned(normal));
 std::vector<CComponent*>& history=offset<std::vector<CComponent*> >(&trade,0xc);assert(history.last-history.first==long(opened));if(opened)assert(history.first[0]==(CComponent*)menu);::operator delete(history.first);
 if(normal){
  unsigned nSell=0,nBuy=0,nWanted=0;
  for(i=0;i<6;++i){if(!isHair(i)&&!isTat(i)){nSell+=own[i]!=0;nBuy+=(stock[i]>0&&buyable(i))||(stock[i]==0&&(seed+i+10)%3!=0);}nWanted+=wanted[i];}
  assert(renderCallsByType[0]==nSell&&renderCallsByType[1]==nBuy&&renderCallsByType[2]==nWanted);
  if(bit(4)){Part* screenPart=lookup(menu,"UI_TRADING_MENU_SCREEN");assert(addedChildren[screenPart-parts]>0);}
  wchar_t text[24];swprintf(text,L"%u",100+(seed%200));assert(!wcscmp(gold->text.str(),bit(2)?text:L"Goods"));
  for(i=0;i<3;++i)for(unsigned j=0;j<3;++j)assert(offset<unsigned>(&trade,0x1d4+i*12+j*4)==renderTotals[i][j]);}
 assert(hair.words[1]==1&&tattoo.words[1]==1&&tradeDef.words[1]==1&&misc.words[1]==1&&textEntry.words[1]==1);
 for(i=0;i<11;++i){std::_Rb_tree_node_base* h=offset<std::_Rb_tree_node_base*>(&trade,maps[i]);freeRawTree(h->up);::operator delete(h);}
 for(Link* p=stockRoot->next;p!=stockRoot;){Link* next=p->next;::operator delete(p);p=next;}::operator delete(stockRoot);
}
template<class Function> static bool fixtureMember(Function member) { return member != 0; }
static bool fixtureServices() {
    reinterpret_cast<NInventory::CTCInventoryBase*>(&trade)->NInventory::CTCInventoryBase::OpenInventory();
    assert(physicalOpen==1); physicalOpen=0;
    CCharString cell("Coin"),copy(cell);
    CCharString before="Gold "+copy;
    CCharString after=cell+" price";
    assert(!(before!="Gold Coin") && !(after!="Coin price") && !(GFIntToCharString(7)!="7"));
    CWideString value,other(L"Price"),copied(other);
    value=copied;
    value+=L" ";
    value+=GFIntToWideString(7);
    CWideString title=value+CTCInventoryStats::GetXString();
    assert(!wcscmp(title.str(),L"Price 7 x"));
    return fixtureMember(&NUISystem::CManager::GetInstance) &&
           fixtureMember(&NUISystem::CManager::CreateComponent) &&
           fixtureMember(&NUISystem::CManager::OnOpenMenus) &&
           fixtureMember(&CPlayer::PeekPControlledCreature) &&
           fixtureMember(&CPlayer::GetPControlledCreature) &&
           fixtureMember(&CPlayerManager::GetMainPlayer) &&
           fixtureMember(&CTCBase::GetDefinitionManager) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetBuildingThing) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetAllItems) &&
           fixtureMember(&NInventory::CTCInventoryBase::OpenInventory) &&
           fixtureMember(&NInventory::CTCInventoryBase::SetInventoryAnimRenderBox) &&
           fixtureMember(&NInventory::CTCInventoryBase::SetNumberOfSelectedItemOwned) &&
           fixtureMember(&CTCShop::GetStockList) &&
           fixtureMember(&CTCShop::IsTitleShop) &&
           fixtureMember(&CTCShop::IsTattooShop) &&
           fixtureMember(&CTCShop::IsBarberShop) &&
           fixtureMember(&CTCShop::GetName) &&
           fixtureMember(&CTCShop::GetWantedItemsList) &&
           fixtureMember(&CTCInventoryItem::IsBuyable) &&
           fixtureMember(&CTCInventoryItem::GetHairCardDef) &&
           fixtureMember(&CTCInventoryItem::GetTattooCardDef) &&
           fixtureMember(&CTCInventoryItem::GetInventoryCategory) &&
           fixtureMember(&CTCInventoryItem::GetUIInventoryCategory) &&
           fixtureMember(&NGameText::CDataBank::GetTextBySymbol) &&
           fixtureMember(&NGameText::CDataBank::GetTextInfo) &&
           fixtureMember(&NGameText::CDataBank::GetPTextEntry) &&
           fixtureMember(&CTCInventoryTrade::ResetInventoryTradeItems) &&
           fixtureMember(&CTCInventoryTrade::AddItemOfTypeToInventory) &&
           fixtureMember(&CTCInventoryTrade::InitialiseSellableItems) &&
           fixtureMember(&CTCInventoryTrade::ConstructSpecialShopList) &&
           fixtureMember(&CTCInventoryTrade::AddSellItemToList) &&
           fixtureMember(&CTCInventoryTrade::AddBuyItemToList) &&
           fixtureMember(&CTCInventoryTrade::AddWantedItemToList) &&
           fixtureMember(&CTCInventoryTrade::ConstructSubtitles) &&
           fixtureMember(&CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilities) &&
           fixtureMember(&CThing::GetPlayer) &&
           fixtureMember(&CPlayerGui::GetPHeroInfoScreensManager) &&
           fixtureMember(&NHeroInformationScreens::CManager::GetCurrentScreen) &&
           fixtureMember(&NHeroInformationScreens::CManager::SelectScreenOfType) &&
           fixtureMember(&CGameDefinitionManager::Get) &&
           fixtureMember(&CDefinitionManager::GetGlobalIndexFromClassIndex) &&
           fixtureMember(&CDefinitionManager::GetDefGlobalIndexFromName) &&
           fixtureMember(&NGameText::CTextEntry::GetText);
}
int main(){assert(fixtureServices());char a[]={2,3,4};assert(std::__copy_trivial(a,a+2,a+1)==a+3 && a[1]==2 && a[2]==3);vtables();typeTable[14]=(unsigned)&getTitle;engineVT[76]=(unsigned)&setRendering;soundVT[46]=(unsigned)&setSound;secondVT[3]=(unsigned)&isTrade;screenVT[2]=(unsigned)&currentScreen;tradeVT[48]=(unsigned)&valid;tradeVT[75]=(unsigned)&isEnabled;tradeVT[32]=(unsigned)&closeIt;managerVT[26]=(unsigned)&setPlayer;managerVT[29]=(unsigned)&clearParams;managerVT[23]=(unsigned)&setTrade;for(unsigned i=0;i<8192;++i)scenario(i);puts("005a94bd_TEST PASS 8192 console trade inventories");}

