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
namespace NUISystem {class CList{};class CComponent{};class CActionParam{};}
namespace std {
template<class T> class allocator{};template<class T> struct less{};template<class A,class B>struct pair{A first;B second;};
template<class T,class Alloc=allocator<T> >class vector {public:T* first;T* last;T* cap;T* erase(T*);};
template<class T>struct _Select1st{};
struct _Rb_tree_node_base {unsigned color;_Rb_tree_node_base* up,*left,*right;};template<class T>struct _Nonconst_traits{};template<class T,class G>struct _Rb_tree_iterator{_Rb_tree_node_base* p;_Rb_tree_iterator(_Rb_tree_node_base* x):p(x){}_Rb_tree_iterator(const _Rb_tree_iterator& x):p(x.p){}};
template<class K,class V,class G,class C,class A>class _Rb_tree {public:_Rb_tree_node_base* header;unsigned size;void clear();static void checkInsertFixture(){assert(&_Rb_tree::_M_insert != 0);} private:_Rb_tree_iterator<V,_Nonconst_traits<V> > _M_insert(_Rb_tree_node_base*,_Rb_tree_node_base*,const V&,_Rb_tree_node_base*);};
template<class K,class V,class C=less<K>,class A=allocator<pair<const K,V> > >class map {public:V& operator[](const K&);};
}
struct TempMap {void* tag;unsigned used;unsigned flag;};
struct EntryMap {void* instance;int keys[32];NUISystem::CComponent* values[32];unsigned count,clears;};
static EntryMap mapState[2];
static EntryMap& bucket(void* p){for(unsigned i=0;i<2;++i)if(mapState[i].instance==p)return mapState[i];assert(false);return mapState[0];}
namespace std {
typedef pair<const long,NUISystem::CComponent*> UiPair;
template<> inline void _Rb_tree<long,UiPair,_Select1st<UiPair>,less<long>,allocator<UiPair> >::clear(){EntryMap& m=bucket(this);m.count=0;++m.clears;}
template<> inline NUISystem::CComponent*& map<long,NUISystem::CComponent*>::operator[](const long& key){EntryMap& m=bucket(this);for(unsigned i=0;i<m.count;++i)if(m.keys[i]==key)return m.values[i];assert(m.count<32);m.keys[m.count]=key;m.values[m.count]=0;return m.values[m.count++];}
}
struct RefBlock {long refs;void (__fastcall* release)(void*);void* original;};
static unsigned newRefs,freedRefs;static void __fastcall releaseObject(void* p){assert(p);++freedRefs;}
template<class T>class CCountedPointer {public:T* data;void* info;CCountedPointer(T*);};
template<class T>CCountedPointer<T>::CCountedPointer(T* p):data(p),info(0){if(p){RefBlock* block=new RefBlock;block->refs=1;block->release=releaseObject;block->original=p;info=block;++newRefs;}}
template<class T>class CDefPointer {public:T* p;CDefPointer(T* x=0):p(x){}CDefPointer(const CDefPointer& h):p(h.p){}~CDefPointer(){}};
struct Blob {unsigned words[192];};
namespace NUISystem {
struct Link {Link* next,*previous;void* data;};
static Link* emptyList(){Link* p=(Link*)malloc(sizeof(Link));p->next=p->previous=p;p->data=0;return p;}
class CAction {public:EActionType type;Link* params;Link* things;bool valid;CAction();void AddParam(CActionParam*);void AddParam(CActionParam*,CCountedPointer<CAction>&);};
static CAction* actions[160];static unsigned actCount;
inline CAction::CAction():type(UI_ACTION_TYPE_NONE),params(emptyList()),things(emptyList()),valid(true){assert(actCount<160);actions[actCount++]=this;}
inline void CAction::AddParam(CActionParam* p){Link* l=(Link*)malloc(sizeof(Link));l->data=p;l->previous=params->previous;l->next=params;l->previous->next=params->previous=l;}
inline void CAction::AddParam(CActionParam* p,CCountedPointer<CAction>& owner){assert(owner.data==this);AddParam(p);}
class CManager{public:static CManager* __fastcall GetInstance();CComponent* CreateComponent(const CCharString&,bool);CComponent* CreateMenuEntryComponent(const CWideString&,float,float,const CCharString&,float,const CCharString,float,CCharString);};
}
using namespace NUISystem;
template class CCountedPointer<CComponent>;template class CCountedPointer<CAction>;
struct Part {unsigned* vt;const char* key;int role;unsigned placeholder[8];CWideString text;};
static Part parts[240];static unsigned countParts;
static unsigned table[165],listTable[165],spriteTable[165],viewportTable[165],seed;
static Part* top,*frame,*viewport,*primaryList,*containers[3],*assignedSprite[3];static int currentSlot;
static CComponent* component(Part* p){return reinterpret_cast<CComponent*>(p);}
static Part* part(CComponent* p){return reinterpret_cast<Part*>(p);}
static Part* create(const char* name,int role=0){
 assert(countParts<240);Part* p=parts+countParts++;p->key=narrow(name)->text;p->role=role;p->text=CWideString(L"Expressions");p->vt=role==1?listTable:role==2?spriteTable:role==3?viewportTable:table;return p;
}
enum {E_FIND,E_CHILD,E_NSCROLL,E_SCROLL,E_PLACE,E_FAKE,E_TEXT,E_NAME,E_INIT,E_UNAVAILABLE,E_GRAPHIC,E_ACT,E_SELECT,E_INACTIVE,E_DROP,E_NOWHERE,E_THING,E_DEFAULT,E_DELETE};
struct Event {int kind;Part* source;void* target;long number;Wide* text;};
static Event events[1800];static unsigned eventCount;
static void logEvent(int k,void* s,void* t=0,long n=0,Wide* w=0){assert(eventCount<1800);Event& e=events[eventCount++];e.kind=k;e.source=(Part*)s;e.target=t;e.number=n;e.text=w;}
static bool bit(unsigned k){return (seed&(1u<<k))!=0;}
struct UiMethods {
 virtual CComponent* find(CCharString name){
    Part* p=(Part*)this;const char* s=name.str();
    if(!strcmp(s,"PC_UI_FRAME"))return component(bit(1)?frame:0);
    if(!strcmp(s,"PC_DESCRIPTION_VIEWPORT"))return component(viewport);
    if(!strncmp(s,"PC_EXPRESSION_ITEM_CONTAINMENT_",31)){int slot=atoi(s+31)-1;assert(slot>=0&&slot<3);currentSlot=slot;return component((seed>>(3+slot))&1?containers[slot]:0);}
    if(!strcmp(s,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE")) {
        if(!strcmp(p->key,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER"))return component(bit(7)?assignedSprite[currentSlot]:0);
        assert(!strcmp(p->key,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON"));return component(create("item-sprite",2));
    }
    if(!strcmp(s,"PC_UI_MENU_ENTRY_ITEM_ACTION_NOT_USE"))return component(create("NOT_USE"));
    if(!strcmp(s,"UI_ACTION_ICON"))return component(bit(5)?create("ACTION_ICON"):0);
    assert(false);return 0;
 }
 virtual void child(CCountedPointer<CComponent>& p){logEvent(E_CHILD,this,p.data);}
 virtual void nonScroll(CCountedPointer<CComponent>& p){logEvent(E_NSCROLL,this,p.data);}
 virtual void scroll(CCountedPointer<CComponent>& p){logEvent(E_SCROLL,this,p.data);}
 virtual void place(CComponent* p){logEvent(E_PLACE,this,p);}
 virtual void fake(CComponent* p){logEvent(E_FAKE,this,p);}
 virtual const CWideString& get(){return ((Part*)this)->text;}
 virtual void set(const CWideString& s,bool a,bool b){assert(a&&b);((Part*)this)->text=s;logEvent(E_TEXT,this,0,0,s.b);}
 virtual void name(const CCharString& s){logEvent(E_NAME,this,(void*)s.str());}
 virtual void init(unsigned long n){logEvent(E_INIT,this,0,n);}
 virtual void unavailable(){logEvent(E_UNAVAILABLE,this);}
 virtual void graphic(unsigned long n){logEvent(E_GRAPHIC,this,0,n);}
 virtual int type(){return bit(8)?0:1;}
 virtual void action(CCountedPointer<CAction>& a){logEvent(E_ACT,this,a.data);}
 virtual void selected(CCountedPointer<CAction>& a){logEvent(E_SELECT,this,a.data);}
 virtual void inactive(CCountedPointer<CAction>& a){logEvent(E_INACTIVE,this,a.data);}
 virtual void dropped(CCountedPointer<CAction>& a){logEvent(E_DROP,this,a.data);}
 virtual void nowhere(CCountedPointer<CAction>& a){logEvent(E_NOWHERE,this,a.data);}
 virtual void thing(long x){logEvent(E_THING,this,0,x);}
 virtual void setDefault(long n){assert(!n);logEvent(E_DEFAULT,this);}
 struct Deletion {int method;Link* root;~Deletion(){::operator delete(root);}}; virtual void deletion(Deletion d){assert(d.method==1&&d.root);logEvent(E_DELETE,this);}
 virtual void* destroy(unsigned flag){assert(flag==1);return this;}
};
static UiMethods baseMethods;
static void vtables(){
 unsigned* v=*(unsigned**)&baseMethods;
 table[0]=v[21];table[62]=v[20];table[3]=v[0];table[59]=v[1];table[60]=v[1];table[124]=v[4];table[142]=v[6];table[144]=v[7];table[83]=v[8];table[92]=v[10];table[65]=v[12];table[66]=v[13];table[67]=v[14];table[70]=v[15];table[74]=v[16];table[75]=v[17];table[150]=v[18];
 memcpy(listTable,table,sizeof table);listTable[145]=v[2];listTable[152]=v[3];listTable[156]=v[9];listTable[157]=listTable[158]=v[19];
 memcpy(spriteTable,table,sizeof table);spriteTable[145]=v[11];memcpy(viewportTable,table,sizeof table);viewportTable[142]=v[5];
}
inline CManager* __fastcall CManager::GetInstance(){static CManager ui;return &ui;}
inline CComponent* CManager::CreateComponent(const CCharString& name,bool f){assert(!f);const char* k=name.str();
 bool list=!strncmp(k,"PC_UI_LIST_ITEMS_ACTIONS",24)||!strcmp(k,"PC_SUB_LIST")||!strcmp(k,"PC_LIST_ITEMS_ACTIONS");bool sprite=!strcmp(k,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_FADED")||!strcmp(k,"PC_ICON_INDEPENDANT");
 Part* p=create(k,list?1:sprite?2:0);if(list&&!primaryList)primaryList=p;return component(p);}
inline CComponent* CManager::CreateMenuEntryComponent(const CWideString& text,float a,float b,const CCharString& skin,float c,const CCharString blank,float d,CCharString button){
 assert(a==0&&b==1&&c==0&&d==0&&!strcmp(skin.str(),"PC_MENU_ENTRY_BRANCH_TEMPLATE")&&!*blank.str()&&!strcmp(button.str(),"PC_BUTTON_BASTARD"));
 Part* p=create("ENTRY");p->text=text;return component(p);
}
namespace std {
template<size_t N>class bitset{public:bool test(unsigned)const;};
template<> inline bool bitset<274>::test(unsigned n)const{assert(n==8);return (*(unsigned*)this&(1u<<n))!=0;}
template<> inline pair<long,long>* vector<pair<long,long> >::erase(pair<long,long>* p){assert(p>=first&&p<last);memmove(p,p+1,(--last-p)*sizeof(*p));return p;}
typedef pair<const long,long> IntPair;
struct DataNode:_Rb_tree_node_base {long key,count;};
typedef _Rb_tree<long,IntPair,_Select1st<IntPair>,less<long>,allocator<IntPair> > IntTree;
template<> inline _Rb_tree_iterator<IntPair,_Nonconst_traits<IntPair> > IntTree::_M_insert(_Rb_tree_node_base* x,_Rb_tree_node_base* y,const IntPair& p,_Rb_tree_node_base* hint){
 DataNode* n=(DataNode*)malloc(sizeof(DataNode));n->color=1;n->up=y;n->left=n->right=0;n->key=p.first;n->count=p.second;
 if(y==header){header->up=header->left=header->right=n;}
 else if(x||(!hint&&p.first<((DataNode*)y)->key)){y->left=n;if(y==header->left)header->left=n;}
 else{y->right=n;if(y==header->right)header->right=n;}++size;
 _Rb_tree_iterator<IntPair,_Nonconst_traits<IntPair> > iter(n);return iter;
}
static void clearNode(_Rb_tree_node_base* n){if(n){clearNode(n->left);clearNode(n->right);free(n);}}
template<> inline void IntTree::clear(){clearNode(header->up);header->left=header->right=header;header->up=0;size=0;}
}
class CDefClassBase{};class CHairCardDef{};class CTattooDef{};class CGameDefinitionManager;
class CDefinitionManager {protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);public:CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager{};
class CMainGameComponent {protected:static CMainGameComponent* PMainGameComponent;public:const CGameDefinitionManager& PeekDefinitionManager()const;};
namespace NGameText {class CDataBank {public:const CWideString GetTextBySymbol(const CCharString&)const;};}
namespace NInventory {class CTCInventoryBase {public:void GetAllItems(std::vector<std::pair<long,long> >&)const;};}
enum EUIInventoryCategory{INV_TROPHY,INV_POTION,INV_GIFT,INV_PRODUCE,INV_OTHER};
class CTCInventoryItem {public:static bool __fastcall IsBook(long);static bool __fastcall IsExpression(long);static CDefPointer<const CHairCardDef> __fastcall GetHairCardDef(long);static CDefPointer<const CTattooDef> __fastcall GetTattooCardDef(long);static EUIInventoryCategory __fastcall GetUIInventoryCategory(long);};
class CTCInventory {public:CComponent* GetItemsListUIComponentPC(CComponent*);long GetQuickAccessItemGraphicIndex(long)const;
 void ContructItemListsPC(std::map<long,long>&,CList*,CComponent*,CCountedPointer<CComponent>&);
 static void checkDescriptionFixture(){assert(&CTCInventory::CreateMenuDescPC != 0);} private:CCountedPointer<CComponent> CreateMenuDescPC(const CCharString&);
};
static Blob inventory,mannequin,mainGame,textbank,items[6],subs[6],hair,tattoo,targeting,target;static CGameDefinitionManager manager;
static unsigned typeTable[20],targetTable[160],subInfo[6],slotCount,itemCount,expected[5][6],bookCalls[6],catCalls[6],descCount,renderedCats;
static long ids[12],amounts[12],assigned[3];static bool categoryUsed[5];static const char* categoryNames[]={"TROPHIES","POTIONS","GIFTS","PRODUCE","OTHER"};
static unsigned kind(unsigned n){return (seed/7+n*3)%13;}
static unsigned category(unsigned n){return (seed/13+n)%7;}
CMainGameComponent* CMainGameComponent::PMainGameComponent=(CMainGameComponent*)&mainGame;
inline const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager()const{assert(this==(CMainGameComponent*)&mainGame);return manager;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)const{assert(n>=10&&n<16);if(kind(n-10)==7)return 0;++items[n-10].words[1];return (CDefClassBase*)(items+n-10);}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n){assert(n>=30&&n<36&&kind(n-30)==1);++subs[n-30].words[1];return (CDefClassBase*)(subs+n-30);}
static unsigned* __fastcall getSub(Blob* self,void*,const CCharString& s){assert(!strcmp(s.str(),"CAbilityDef"));unsigned n=self-items;assert(n<6);return kind(n)==1?subInfo+n:0;}
static Blob* __fastcall getTarget(Blob* self,void*){assert(self==&targeting);return bit(3)?&target:0;}
inline bool __fastcall CTCInventoryItem::IsBook(long n){assert(n>=10&&n<16);++bookCalls[n-10];return kind(n-10)==0;}
inline bool __fastcall CTCInventoryItem::IsExpression(long n){return kind(n-10)==2;}
inline CDefPointer<const CHairCardDef> __fastcall CTCInventoryItem::GetHairCardDef(long n){if(kind(n-10)!=3)return 0;++hair.words[1];return (CHairCardDef*)&hair;}
inline CDefPointer<const CTattooDef> __fastcall CTCInventoryItem::GetTattooCardDef(long n){if(kind(n-10)!=4)return 0;++tattoo.words[1];return (CTattooDef*)&tattoo;}
inline EUIInventoryCategory __fastcall CTCInventoryItem::GetUIInventoryCategory(long n){++catCalls[n-10];return (EUIInventoryCategory)category(n-10);}
inline long CTCInventory::GetQuickAccessItemGraphicIndex(long n)const{assert(this==(CTCInventory*)&inventory&&n>=0&&n<long(slotCount)&&assigned[n]);return 70+n;}
inline void NInventory::CTCInventoryBase::GetAllItems(std::vector<std::pair<long,long> >& v)const{assert(this==(CTCInventoryBase*)&inventory&&!v.first);if(!itemCount)return;v.first=(std::pair<long,long>*)::operator new(itemCount*sizeof(*v.first));v.last=v.cap=v.first+itemCount;for(unsigned i=0;i<itemCount;++i){v.first[i].first=ids[i];v.first[i].second=amounts[i];}}
inline const CWideString NGameText::CDataBank::GetTextBySymbol(const CCharString& s)const{assert(this==(CDataBank*)&textbank);wchar_t label[128];unsigned i=0;for(;s.str()[i];++i)label[i]=s.str()[i];label[i]=0;return CWideString(label);}
inline CCountedPointer<CComponent> CTCInventory::CreateMenuDescPC(const CCharString& s){assert(this==(CTCInventory*)&inventory&&descCount<5);Part* p=create(s.str());++descCount;return component(p);}
static void readMap(std::_Rb_tree_node_base* root,unsigned* out){if(root){std::DataNode* n=(std::DataNode*)root;assert(n->key>=10&&n->key<16&&!out[n->key-10]);out[n->key-10]=n->count;readMap(n->left,out);readMap(n->right,out);}}
inline void CTCInventory::ContructItemListsPC(std::map<long,long>& merged,CList* l,CComponent* owner,CCountedPointer<CComponent>& a){assert(owner==component(top)&&this==(CTCInventory*)&inventory&&l&&a.data&&a.info&&descCount);unsigned c=descCount-1;assert(!categoryUsed[c]);categoryUsed[c]=true;++renderedCats;std::IntTree& tree=(std::IntTree&)merged;unsigned values[6]={0};readMap(tree.header->up,values);assert(!memcmp(expected[c],values,sizeof values));unsigned keys=0;for(unsigned k=0;k<6;++k)keys+=values[k]!=0;assert(tree.size==keys);}
static unsigned countEvent(int k,Part* source=0){unsigned n=0;for(unsigned i=0;i<eventCount;++i)if(events[i].kind==k&&(!source||events[i].source==source))++n;return n;}
static bool attached(int k,Part* p,Part* child){for(unsigned i=0;i<eventCount;++i)if(events[i].kind==k && events[i].source==p && events[i].target==child)return true;return false;}
static unsigned findTemplate(const char* key){unsigned n=0;for(unsigned i=0;i<countParts;++i)n+=!strcmp(parts[i].key,key);return n;}
static void releaseActions(){for(unsigned i=0;i<actCount;++i){CAction* a=actions[i];for(Link* p=a->params->next;p!=a->params;){Link* next=p->next;unsigned addr=(unsigned)p->data;if(addr<(unsigned)parts || addr>=(unsigned)(parts+240))::operator delete(p->data);free(p);p=next;}free(a->params);free(a->things);::operator delete(a);}}
static Part* child(Part* parent,const char* name){
 for(unsigned i=0;i<eventCount;++i){Event& e=events[i];if(e.kind==E_CHILD&&e.source==parent&&!strcmp(((Part*)e.target)->key,name))return (Part*)e.target;}
 return 0;
}
static void verifyActions(){
 for(unsigned i=0;i<eventCount;++i){Event& e=events[i];if(e.kind<E_ACT||e.kind>E_NOWHERE)continue;
  CAction* a=(CAction*)e.target;Link* first=a->params->next;Link* last=a->params->previous;Part* p=e.source;
  assert(first!=a->params&&a->valid);unsigned slot;
  if(e.kind==E_DROP){for(slot=0;slot<slotCount;++slot)if(last->data==(char*)containers[slot]+0x18)break;
   assert(slot<slotCount&&first->next->next==last&&attached(E_CHILD,containers[slot],p));
   assert(a->type==UI_ACTION_TYPE_SET_EXPRESSION_ITEM_TO_ASSIGN_SWAPPING_PC&&offset<long>(first->data,8)==assigned[slot]&&offset<unsigned>(first->next->data,8)==slot);continue;
  }
  assert(first->next==last);Part* source=(Part*)((char*)first->data-0x18);long n=offset<long>(last->data,8);
  if(e.kind==E_ACT||e.kind==E_NOWHERE){for(slot=0;slot<slotCount;++slot)if(source==containers[slot])break;assert(slot<slotCount&&n==long(slot));
   assert(e.kind==E_ACT?(a->type==UI_ACTION_TYPE_ASSIGN_SPELL_TO_ITEM_SLOT_PC&&p==source):(a->type==UI_ACTION_TYPE_UNASSIGN_EXPRESSION_ITEM_PC&&attached(E_CHILD,source,p)));continue;
  }
  assert(a->type==(e.kind==E_INACTIVE?UI_ACTION_TYPE_IGNORE_EVENT:UI_ACTION_TYPE_OBSERVE_EVENT));
  assert(n==25||(n==30&&p==primaryList&&!strcmp(source->key,"slot")));
  if(p!=primaryList)assert(!strcmp(source->key,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON"));
 }
}
struct Component {int id;Blob* data;};
static void scenario(unsigned state){
 seed=state;eventCount=actCount=countParts=descCount=renderedCats=newRefs=freedRefs=0;primaryList=0;
 top=create("root",1);frame=create("frame");viewport=create("viewport",3);
 for(unsigned i=0;i<3;++i){containers[i]=create("slot");assignedSprite[i]=create("slot-sprite",2);}
 memset(&mannequin,0,sizeof mannequin);memset(&target,bit(6)?0xff:0,sizeof target);
 offset<Blob*>(&inventory,4)=&mannequin;offset<Blob*>(&mainGame,0x14)=&textbank;
 Component components[2]={{8,&targeting},{17,&inventory}};std::vector<Component>& parts=offset<std::vector<Component> >(&mannequin,0x44);parts.first=components;parts.last=parts.cap=components+2;
 if(bit(0))mannequin.words[8]=1u<<8;targeting.words[0]=(unsigned)targetTable;
 mapState[0].instance=(char*)&inventory+0x1fc;mapState[1].instance=(char*)&inventory+0x208;
 for(i=0;i<2;++i){mapState[i].count=mapState[i].clears=0;}
 memset(categoryUsed,0,sizeof categoryUsed);memset(bookCalls,0,sizeof bookCalls);memset(catCalls,0,sizeof catCalls);memset(expected,0,sizeof expected);unsigned occurrences[6]={0};
 itemCount=(seed/3)%13;slotCount=(seed/9)%4;std::vector<long>& quick=offset<std::vector<long> >(&inventory,0x148);quick.first=assigned;quick.last=quick.cap=quick.first+slotCount;
 for(i=0;i<slotCount;++i)assigned[i]=((seed>>(6+i))&1)?10+i:0;
 hair.words[1]=tattoo.words[1]=1;
 for(i=0;i<6;++i){items[i].words[0]=(unsigned)typeTable;items[i].words[1]=subs[i].words[1]=1;items[i].words[7]=(unsigned)&manager;subInfo[i]=30+i;}
 for(i=0;i<itemCount;++i){unsigned k=((seed>>4)+i*5)%6;++occurrences[k];ids[i]=10+k;amounts[i]=1+(seed+i*7)%11;unsigned c=category(k);if(kind(k)>=5)expected[c<4?c:4][k]+=amounts[i];}
 CComponent* result=((CTCInventory*)&inventory)->GetItemsListUIComponentPC(component(top));
 assert(result==component(primaryList)&&result&&descCount==5&&mapState[0].clears==1&&mapState[1].clears==1&&newRefs==freedRefs);
 assert(hair.words[1]==1&&tattoo.words[1]==1);for(i=0;i<6;++i){assert(items[i].words[1]==1&&subs[i].words[1]==1);assert(bookCalls[i]==occurrences[i]&&catCalls[i]==(kind(i)>=5?occurrences[i]:0));}
 unsigned c=0;for(i=0;i<eventCount;++i){Event& e=events[i];if(e.kind!=E_SCROLL||e.source!=primaryList)continue;assert(c<5);Part* card=(Part*)e.target;unsigned sum=0;for(unsigned k=0;k<6;++k)sum+=expected[c][k];wchar_t caption[80];swprintf(caption,L"TEXT_GUI_MENU_%S",categoryNames[c]);if(sum)swprintf(caption+wcslen(caption),L" x%u",sum);assert(!wcscmp(caption,card->text.str())&&!wcscmp(caption,child(card,"PC_SUBTITLE")->text.str())&&countEvent(E_UNAVAILABLE,card)==unsigned(!sum)&&categoryUsed[c]==(sum!=0));++c;}
 assert(c==5&&countEvent(E_FAKE,viewport)==5&&countEvent(E_DEFAULT)==renderedCats&&countEvent(E_INIT)==1+renderedCats);
 bool disabledGift=categoryUsed[2]&&bit(0)&&(!bit(3)||bit(6));
 assert(findTemplate("PC_UI_LIST_ITEMS_ACTIONS_CANT_USE")==unsigned(disabledGift));
 assert(countEvent(E_DELETE)==unsigned(disabledGift&&bit(5)));
 assert(findTemplate("PC_UI_LIST_ITEMS_ACTIONS")==renderedCats-unsigned(disabledGift));
 unsigned open=0,filled=0;for(i=0;i<slotCount;++i)if((seed>>(3+i))&1){++open;filled+=assigned[i]!=0;}
 assert(actCount==3*open+3*filled);verifyActions();releaseActions();
}
static void checkFixtures(){
 CCharString title("sample"),copy(title);assert(!(copy!="sample"));
 assert(!(title+"2"!="sample2") && !("1"+title!="1sample") && !(GFIntToCharString(17)!="17"));
 CWideString value(L"menu"),second(value),right;right=second;right+=L"-";right+=second;
 assert(!wcscmp(right.str(),L"menu-menu")&&!wcscmp(CTCInventoryStats::GetXString().str(),L" x")&&!wcscmp(GFIntToWideString(4).str(),L"4"));
 CAction action;CActionParam param;CCountedPointer<CAction> owner(&action);action.AddParam(&param,owner);
 assert(action.params->next->data==&param);free(action.params->next);free(action.params);free(action.things);delete static_cast<RefBlock*>(owner.info);actCount=0;
 CManager* ui=CManager::GetInstance();
 assert(ui->CreateComponent(title,false) && ui->CreateMenuEntryComponent(value,0,1,CCharString("PC_MENU_ENTRY_BRANCH_TEMPLATE"),0,CCharString(""),0,CCharString("PC_BUTTON_BASTARD")));
 typedef std::_Rb_tree<long,std::UiPair,std::_Select1st<std::UiPair>,std::less<long>,std::allocator<std::UiPair> > UiTree;
 UiTree tree;mapState[0].instance=&tree;tree.clear();
 std::map<long,CComponent*> map;mapState[0].instance=&map;map[4]=component(parts);assert(map[4]==component(parts));mapState[0].instance=0;
 std::vector<std::pair<long,long> > empty;empty.first=empty.last=empty.cap=0;reinterpret_cast<NInventory::CTCInventoryBase*>(&inventory)->GetAllItems(empty);assert(!empty.first);
 assert(!wcscmp(reinterpret_cast<NGameText::CDataBank*>(&textbank)->GetTextBySymbol(title).str(),L"sample"));
 slotCount=1;assigned[0]=10;assert(reinterpret_cast<CTCInventory*>(&inventory)->GetQuickAccessItemGraphicIndex(0)==70);
 assert(&reinterpret_cast<CMainGameComponent*>(&mainGame)->PeekDefinitionManager()==&manager);
 assert(CTCInventoryItem::IsBook(10) && !CTCInventoryItem::IsExpression(10));
 assert(!CTCInventoryItem::GetTattooCardDef(10).p && !CTCInventoryItem::GetHairCardDef(10).p && CTCInventoryItem::GetUIInventoryCategory(10)==INV_TROPHY);
 unsigned mask=1u<<8;assert(reinterpret_cast<std::bitset<274>*>(&mask)->test(8));
 std::pair<long,long> pair={6,8};empty.first=&pair;empty.last=empty.cap=&pair+1;assert(empty.erase(&pair)==&pair && empty.last==&pair);
 std::_Rb_tree_node_base sentinel;sentinel.up=0;std::IntTree ints;ints.header=&sentinel;ints.clear();ints.checkInsertFixture();
 assert(&CTCInventory::ContructItemListsPC!=0);CTCInventory::checkDescriptionFixture();
}
int main(){checkFixtures();vtables();typeTable[14]=(unsigned)&getSub;targetTable[33]=(unsigned)&getTarget;for(unsigned i=0;i<8192;++i)scenario(i);puts("00590f0b_TEST PASS 8192 inventory menu cases");}
