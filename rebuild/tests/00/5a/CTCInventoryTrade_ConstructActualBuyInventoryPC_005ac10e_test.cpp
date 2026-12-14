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
template<class T,class A=allocator<T> >class vector{public:T* first;T* last;T* cap;};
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
 V& operator[](K const& k) {
    Value value={k,V()};typename Tree::It it=tree.insert_unique(typename Tree::It(tree.header),value);
    return static_cast<Node<Value>*>(it.n)->value.second;
 }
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
template long& LongMap::operator[](const long&);
template long& CountMap::operator[](CComponent* const&);
template CList*& ListMap::operator[](CComponent* const&);
template std::pair<CWideString,long>& LabelMap::operator[](CComponent* const&);
struct RefBlock{long count;void (__fastcall* release)(void*);void* owner;};
template<class T>class CCountedPointer{public:T* data;void* info;};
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
static Part* lookup(const char* s){if(!strcmp(s,"PC_MENU_ENTRY_TRADE_BUY"))return buy;if(!strcmp(s,"PC_UI_INACTIVE_FRAME"))return frame;if(!strcmp(s,"PC_DESCRIPTION_VIEWPORT"))return view;if(!strcmp(s,"PC_GOLD_AMOUNT_TRADE_SCREEN"))return bit(2)?gold:0;
 for(unsigned i=0;i<3;++i){if(!strcmp(s,groupKeys[i]))return groups[i];if(!strcmp(s,textKeys[i]))return titles[i];}assert(false);return 0;}
struct Interface{
 virtual CComponent* find(CCharString n){return (CComponent*)lookup(n.str());}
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
 virtual void setName(const CCharString& s){const char* keys[]={"Clothes_Subtitle","Weapons_Subtitle","Items_Subtitle"};for(unsigned i=0;i<3;++i)if(!strcmp(keys[i],s.str())){++names[i];return;}assert(false);}
 virtual void* destroy(unsigned x){assert(x==1);return this;}
};
static Interface api;
static void vtables(){unsigned* v=*(unsigned**)&api;baseTable[0]=v[13];baseTable[3]=v[0];baseTable[9]=v[8];baseTable[43]=v[1];baseTable[48]=v[2];baseTable[53]=v[3];baseTable[59]=baseTable[60]=v[4];baseTable[124]=v[5];baseTable[142]=v[9];baseTable[144]=v[10];baseTable[83]=v[12];baseTable[84]=v[11];memcpy(listTable,baseTable,sizeof baseTable);listTable[146]=v[4];listTable[156]=v[7];memcpy(viewTable,baseTable,sizeof baseTable);viewTable[142]=v[6];}
namespace NUISystem {
class CManager{public:static CManager* __fastcall GetInstance();CComponent* CreateComponent(const CCharString&,bool);};
inline CManager* __fastcall CManager::GetInstance(){static CManager m;return &m;}
inline CComponent* CManager::CreateComponent(const CCharString& s,bool flag){assert(!flag);if(!strcmp(s.str(),"PC_TRADING_GOODS_LIST"))return (CComponent*)menu;return (CComponent*)create(s.str(),!strcmp(s.str(),"PC_SUB_LIST"));}
}
class CDefClassBase{};class CHairCardDef{};class CTattooDef{};class CThing{};class CThingPlayerCreature{};class CPlayer {public:const CThingPlayerCreature* PeekPControlledCreature()const;};
class CPlayerManager{public:const CPlayer& GetMainPlayer()const;};
class CDefinitionManager {protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);public:CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager{};class CTCBase {friend bool fixtureServices();protected:const CGameDefinitionManager& GetDefinitionManager()const;};
class CMainGameComponent{protected:static CMainGameComponent* PMainGameComponent;};
namespace NInventory {class CTCInventoryBase {public:CThing* GetBuildingThing()const;void GetAllItems(std::vector<std::pair<long,long> >&)const;};}
namespace NGameText {class CDataBank{public:const CWideString GetTextBySymbol(const CCharString&)const;};}
class CTCInventoryItem {public:static bool __fastcall IsBuyable(long);static CDefPointer<const CHairCardDef> __fastcall GetHairCardDef(long);static CDefPointer<const CTattooDef> __fastcall GetTattooCardDef(long);};
class CTCShop{public:const LongMap GetStockList()const;bool IsTitleShop()const;bool IsTattooShop()const;bool IsBarberShop()const;long GetMaxStock(long)const;};
class CTCInventoryTrade {friend bool fixtureServices();public:enum EItem_Menu_Type{CLOTHES,WEAPON,ITEM};void run(){ConstructActualBuyInventoryPC();}void ResetInventoryTradeItems();void AttachToFrame(CComponent*);bool AddBuyItemToListPC(CComponent*,long,long,CList*,CViewport*,bool);
private:void ConstructActualBuyInventoryPC();bool AddItemOfTypeToInventory(long,long);CComponent* GetMenuBranchFromDefIndexPC(long,CComponent*,EItem_Menu_Type&);void ConstructSubtitlesPC(CComponent*,LabelMap&,CComponent*);std::pair<unsigned long,unsigned long> RefreshEntriesAmountsAndAvailabilitiesPC(CComponent*,ListMap&);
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
inline void NInventory::CTCInventoryBase::GetAllItems(std::vector<std::pair<long,long> >& v)const{assert(this==(CTCInventoryBase*)&inventory);unsigned n=0;for(unsigned i=0;i<6;++i)n+=own[i]!=0;if(!n)return;
 v.first=(std::pair<long,long>*)::operator new(n*sizeof(*v.first));v.last=v.first;v.cap=v.first+n;for(i=0;i<6;++i)if(own[i]){v.last->first=10+i;v.last->second=own[i];++v.last;}}
static unsigned* __fastcall getTitle(Blob* self,void*,const CCharString& s){unsigned k=self-itemDefs;assert(k<6&&!strcmp(s.str(),"CHeroTitleDef"));return hasTitle(k)?subInfo+k:0;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)const{assert(n>=10&&n<16);++itemDefs[n-10].words[1];return (CDefClassBase*)(itemDefs+n-10);}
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
inline void CTCInventoryTrade::AttachToFrame(CComponent* p){assert((Part*)p==buy);++attachCalls;}
inline bool CTCInventoryTrade::AddItemOfTypeToInventory(long id,long qty){assert(id>=10&&id<16&&qty>0);++added[id-10];addedQty[id-10]=qty;return true;}
inline CComponent* CTCInventoryTrade::GetMenuBranchFromDefIndexPC(long id,CComponent* ui,EItem_Menu_Type& type){assert(ui==(CComponent*)menu&&id>=10&&id<16);type=(EItem_Menu_Type)((id-10+seed/19)%3);return (CComponent*)categories[type];}
inline bool CTCInventoryTrade::AddBuyItemToListPC(CComponent* f,long id,long qty,CList* list,CViewport* v,bool b){assert((Part*)f==frame&&(Part*)v==view&&b&&list&&id>=10&&id<16);unsigned k=id-10;unsigned c=(k+seed/19)%3;assert(listSizes[(Part*)list-parts]==unsigned(assignedGroups[c]));assert(qty==0?outOfStock[k]:expectedStock[k]==qty);++shown[k];return (seed+k)%4!=1;}
inline void CTCInventoryTrade::ConstructSubtitlesPC(CComponent* ui,LabelMap& m,CComponent* f){assert((Part*)ui==menu&&(Part*)f==frame&&(char*)&m==(char*)&trade+0x1b0);++subtitleCalls;}
inline std::pair<unsigned long,unsigned long> CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilitiesPC(CComponent* ui,ListMap& m){assert((Part*)ui==menu&&(char*)&m==(char*)&trade+0x18c);++refreshCalls;std::pair<unsigned long,unsigned long> p={0,0};return p;}
struct Component {unsigned key;Blob* ptr;};
static void prepareThing(Blob& thing,Component* slots,unsigned count){std::vector<Component>& list=offset<std::vector<Component> >(&thing,0x44);list.first=slots;list.cap=list.last=slots+count;for(unsigned i=0;i<count;++i)thing.words[8+slots[i].key/32]|=1u<<(slots[i].key%32);}
static void freeRawTree(std::_Rb_tree_node_base* n){if(n){freeRawTree(n->left);freeRawTree(n->right);::operator delete(n);}}
struct Link {Link* next,*prev;long n;};
static void scenario(unsigned state){
 seed=state;used=childAdds=frameAdds=viewAdds=initCount=stateCalls=resetCalls=attachCalls=refreshCalls=subtitleCalls=0;
 memset(addedChildren,0,sizeof addedChildren);memset(listSizes,0,sizeof listSizes);memset(names,0,sizeof names);memset(&trade,0,sizeof trade);
 top=create("root",1);menu=create("PC_TRADING_GOODS_LIST",1);frame=create("frame");view=create("viewport",2);buy=create("BUY");gold=create("gold");
 unsigned extra=0,groupRows=0;for(unsigned i=0;i<3;++i){categories[i]=create(entryKeys[i]);groups[i]=create(groupKeys[i],1);titles[i]=create(textKeys[i]);if((seed>>(i+3))&1){attach(menu,categories[i]);++extra;}unsigned groupCount=(seed/7+i)%3;groupRows+=groupCount;for(unsigned j=0;j<groupCount;++j)attach(groups[i],create("item"));}
 if(bit(6)){attach(menu,create("UNKNOWN_ENTRY"));++extra;}
 unsigned maps[]={0x144,0x18c,0x1a4,0x1b0,0x200};for(i=0;i<5;++i)offset<std::_Rb_tree_node_base*>(&trade,maps[i])=std::makeHeader();
 Link* stockRoot=(Link*)::operator new(sizeof(Link));stockRoot->next=stockRoot->prev=stockRoot;offset<Link*>(&trade,0x140)=stockRoot;
 offset<Part*>(&trade,0x220)=top;offset<CPlayerManager*>(&mainGame,0x1c)=&players;offset<Blob*>(&mainGame,0x14)=&textBank;offset<long>(&heroStats,0x3c)=100+(seed%257);
 Component buildingComponents[]={{83,&shop}};Component playerComponents[]={{4,&heroStats},{17,&inventory}};prepareThing(building,buildingComponents,1);prepareThing(playerThing,playerComponents,2);
 memset(assignedGroups,0,sizeof assignedGroups);memset(added,0,sizeof added);memset(shown,0,sizeof shown);memset(expectedTotals,0,sizeof expectedTotals);long allStock=0;
 for(i=0;i<6;++i){itemDefs[i].words[0]=(unsigned)typeTable;itemDefs[i].words[7]=(unsigned)&definitions;itemDefs[i].words[1]=subDefs[i].words[1]=1;subInfo[i]=30+i;
  stock[i]=bit(0)?int((seed/7+i*3)%6)-2:-1;own[i]=bit(1)&&(seed+i)%4!=1?1+(seed+i)%5:0;
  expectedStock[i]=stock[i];if(own[i]&&((isHair(i)&&shopType()==3)||(isTat(i)&&shopType()==2)||(hasTitle(i)&&shopType()==1)))expectedStock[i]=1;
  outOfStock[i]=expectedStock[i]==0&&!isHair(i)&&!isTat(i)&&(seed+10+i)%3!=0;
  if(outOfStock[i]||(expectedStock[i]>0&&buyable(i)&&!isHair(i)&&!isTat(i)))++assignedGroups[(i+seed/19)%3];
  if(expectedStock[i]>0&&buyable(i)){allStock+=expectedStock[i];if(!isHair(i)&&!isTat(i)&&(seed+i)%4!=1)expectedTotals[(i+seed/19)%3]+=expectedStock[i];}
 }
 hair.words[1]=tattoo.words[1]=1;((CTCInventoryTrade*)&trade)->run();
 assert(resetCalls==1&&attachCalls==1&&subtitleCalls==1&&refreshCalls==unsigned(shopType()==0)&&initCount==1&&stateCalls==1);
 assert(offset<Part*>(&trade,0x224)==menu&&offset<long>(&trade,0x168)==allStock&&offset<long>(&trade,0x170)==11);
 std::vector<CComponent*>& history=offset<std::vector<CComponent*> >(&trade,0x0c);assert(history.last-history.first==1&&(Part*)history.first[0]==menu);::operator delete(history.first);
 for(i=0;i<6;++i){bool in=expectedStock[i]>0&&buyable(i);assert(added[i]==long(in)&&(!in||addedQty[i]==expectedStock[i]));assert(shown[i]==long(outOfStock[i]||(in&&!isHair(i)&&!isTat(i))));assert(itemDefs[i].words[1]==1&&subDefs[i].words[1]==1);}
 for(i=0;i<3;++i){assert(offset<long>(&trade,0x1e0+4*i)==expectedTotals[i]);assert(names[i]==((seed>>(i+3))&1));}
 unsigned countShown=0;for(i=0;i<3;++i)countShown+=assignedGroups[i];
 assert(viewAdds==extra+groupRows&&frameAdds==2+2*extra+groupRows);
 Link* check=stockRoot->next;for(i=0;i<6;++i)if(outOfStock[i]){assert(check!=stockRoot&&check->n==long(10+i));check=check->next;}assert(check==stockRoot);
 for(i=0;i<3;++i){wchar_t label[48];if(countShown)swprintf(label,L"Goods x%ld",expectedTotals[i]);else wcscpy(label,L"Goods");assert(!wcscmp(label,titles[i]->text.str()));}
 assert(hair.words[1]==1&&tattoo.words[1]==1);wchar_t cash[24];swprintf(cash,L"%u",100+(seed%257));assert(!wcscmp(gold->text.str(),bit(2)?cash:L"Goods"));
 for(i=0;i<5;++i){std::_Rb_tree_node_base* h=offset<std::_Rb_tree_node_base*>(&trade,maps[i]);freeRawTree(h->up);::operator delete(h);}
 for(Link* p=stockRoot->next;p!=stockRoot;){Link* next=p->next;::operator delete(p);p=next;}::operator delete(stockRoot);
}
template<class Function> static bool fixtureMember(Function member) { return member != 0; }
static bool fixtureServices() {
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
           fixtureMember(&CPlayer::PeekPControlledCreature) &&
           fixtureMember(&CPlayerManager::GetMainPlayer) &&
           fixtureMember(&CTCBase::GetDefinitionManager) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetBuildingThing) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetAllItems) &&
           fixtureMember(&CTCShop::GetStockList) &&
           fixtureMember(&CTCShop::IsTitleShop) &&
           fixtureMember(&CTCShop::IsTattooShop) &&
           fixtureMember(&CTCShop::IsBarberShop) &&
           fixtureMember(&CTCInventoryItem::IsBuyable) &&
           fixtureMember(&CTCInventoryItem::GetHairCardDef) &&
           fixtureMember(&CTCInventoryItem::GetTattooCardDef) &&
           fixtureMember(&NGameText::CDataBank::GetTextBySymbol) &&
           fixtureMember(&CTCInventoryTrade::ResetInventoryTradeItems) &&
           fixtureMember(&CTCInventoryTrade::AttachToFrame) &&
           fixtureMember(&CTCInventoryTrade::AddItemOfTypeToInventory) &&
           fixtureMember(&CTCInventoryTrade::GetMenuBranchFromDefIndexPC) &&
           fixtureMember(&CTCInventoryTrade::AddBuyItemToListPC) &&
           fixtureMember(&CTCInventoryTrade::ConstructSubtitlesPC) &&
           fixtureMember(&CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilitiesPC);
}
int main(){assert(fixtureServices());char a[]={2,3,4};assert(std::__copy_trivial(a,a+2,a+1)==a+3 && a[1]==2 && a[2]==3);vtables();typeTable[14]=(unsigned)&getTitle;for(unsigned i=0;i<8192;++i)scenario(i);puts("005ac10e_TEST PASS 8192 PC trade inventories");}

