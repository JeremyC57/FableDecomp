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
template<class T,class Alloc=allocator<T> >class vector {public:T* first;T* last;T* cap;};
template<class T>struct _Select1st{};
template<class K,class V,class G,class C,class A>class _Rb_tree {public:void clear();};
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
enum {E_FIND,E_CHILD,E_NSCROLL,E_SCROLL,E_PLACE,E_FAKE,E_TEXT,E_NAME,E_INIT,E_UNAVAILABLE,E_GRAPHIC,E_ACT,E_SELECT,E_INACTIVE,E_DROP,E_NOWHERE,E_THING};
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
 virtual void* destroy(unsigned flag){assert(flag==1);return this;}
};
static UiMethods baseMethods;
static void vtables(){
 unsigned* v=*(unsigned**)&baseMethods;
 table[0]=v[19];table[3]=v[0];table[59]=v[1];table[60]=v[1];table[124]=v[4];table[142]=v[6];table[144]=v[7];table[83]=v[8];table[92]=v[10];table[65]=v[12];table[66]=v[13];table[67]=v[14];table[70]=v[15];table[74]=v[16];table[75]=v[17];table[150]=v[18];
 memcpy(listTable,table,sizeof table);listTable[145]=v[2];listTable[152]=v[3];listTable[156]=v[9];
 memcpy(spriteTable,table,sizeof table);spriteTable[145]=v[11];memcpy(viewportTable,table,sizeof table);viewportTable[142]=v[5];
}
inline CManager* __fastcall CManager::GetInstance(){static CManager ui;return &ui;}
inline CComponent* CManager::CreateComponent(const CCharString& name,bool f){assert(!f);const char* k=name.str();
 bool list=!strcmp(k,"PC_SUB_LIST")||!strcmp(k,"PC_LIST_ITEMS_ACTIONS");bool sprite=!strcmp(k,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_FADED")||!strcmp(k,"PC_ICON_INDEPENDANT");
 Part* p=create(k,list?1:sprite?2:0);if(list&&!primaryList)primaryList=p;return component(p);}
inline CComponent* CManager::CreateMenuEntryComponent(const CWideString& text,float a,float b,const CCharString& skin,float c,const CCharString blank,float d,CCharString button){
 assert(a==0&&b==1&&c==0&&d==0&&!strcmp(skin.str(),"PC_MENU_ENTRY_BRANCH_TEMPLATE")&&!*blank.str()&&!strcmp(button.str(),"PC_BUTTON_BASTARD"));
 Part* p=create("ENTRY");p->text=text;return component(p);
}
class CDefClassBase{};
class CDefinitionManager {protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);public:long GetGlobalIndexFromClassIndex(const CCharString&,long)const;CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager {public:static CGameDefinitionManager& __fastcall Get();};
class CMainGameComponent {};
class CTCBase {protected:const CGameDefinitionManager& GetDefinitionManager()const;const CMainGameComponent& PeekComponent()const;};
class CTCInventory {public:long GetQuickAccessItemGraphicIndex(long)const;};
class CTCInventoryAbilities {public:CComponent* ConstructPCExpressionsList(CComponent*);};
namespace NInventory {class CTCInventoryBase {public:void GetAllItems(std::vector<std::pair<long,long> >&)const;};}
namespace NGameText {class CDataBank {public:const CWideString GetTextBySymbol(const CCharString&)const;};}
#pragma pack(push,1)
class CEngineGraphic {public:unsigned bank;float step,x;bool alpha;unsigned char type;CEngineGraphic():bank(0),step(0),x(0),alpha(false),type(0){}};
#pragma pack(pop)
class CTCInventoryItem {public:static CWideString __fastcall GetDescription(long);static CWideString __fastcall GetDetails(long);static CEngineGraphic __fastcall GetEngineGraphic(long);};
static Blob abilities,inventory,mannequin,mainGame,textbank,misc,items[6],subs[6],defs[6];
static CGameDefinitionManager manager;
static unsigned itemCount,slotCount,subcheck[6][2],typeTable[15],callBase[6],callSub[6],callExpr[6];static int assigned[3],categories[6];static bool hasSub[6],hasDef[6];
inline CGameDefinitionManager& __fastcall CGameDefinitionManager::Get(){return manager;}
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager()const{return manager;}
inline const CMainGameComponent& CTCBase::PeekComponent()const{assert(this==(CTCBase*)&abilities);return *(CMainGameComponent*)&mainGame;}
inline long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString& s,long n)const{assert(!strcmp(s.str(),"UI_MISC_THINGS_DEF")&&n==1);return 7;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)const{
 Blob* result=0;if(n==7)result=&misc;
 else if(n>=10&&n<16){++callBase[n-10];result=items+n-10;}
 else {assert(n>=40&&n<46);++callExpr[n-40];if(hasDef[n-40])result=defs+n-40;}
 if(result)++result->words[1];return (CDefClassBase*)result;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n){
 assert(n>=30&&n<36&&hasSub[n-30]);++callSub[n-30];++subs[n-30].words[1];return (CDefClassBase*)(subs+n-30);
}
static unsigned* __fastcall getSub(Blob* self,void*,const CCharString& name){
 assert(!strcmp(name.str(),"CExpressionSubDef"));unsigned k=self-items;assert(k<itemCount);return hasSub[k]?subcheck[k]:0;
}
inline void NInventory::CTCInventoryBase::GetAllItems(std::vector<std::pair<long,long> >& v)const{
 assert(this==(CTCInventoryBase*)&inventory&&!v.first);if(!itemCount)return;
 v.first=(std::pair<long,long>*)::operator new(itemCount*sizeof(*v.first));v.last=v.cap=v.first+itemCount;
 for(unsigned i=0;i<itemCount;++i){v.first[i].first=10+i;v.first[i].second=3+i;}
}
inline long CTCInventory::GetQuickAccessItemGraphicIndex(long n)const{assert(this==(CTCInventory*)&inventory&&n>=0&&n<long(slotCount)&&assigned[n]);return 70+n;}
static CWideString label(const wchar_t* type,long n){wchar_t text[96];swprintf(text,L"%s %ld",type,n);return CWideString(text);}
inline CWideString __fastcall CTCInventoryItem::GetDescription(long n){assert(n>=10&&n<16);return label(L"Name",n);}
inline CWideString __fastcall CTCInventoryItem::GetDetails(long n){assert(n>=10&&n<16);return label(L"Detail",n);}
inline CEngineGraphic __fastcall CTCInventoryItem::GetEngineGraphic(long n){assert(n>=10&&n<16);CEngineGraphic g;g.bank=(n+seed)%3?n+80:0;return g;}
inline const CWideString NGameText::CDataBank::GetTextBySymbol(const CCharString& s)const{
 assert(this==(CDataBank*)&textbank);wchar_t label[128];unsigned i=0;for(;s.str()[i];++i)label[i]=s.str()[i];label[i]=0;return CWideString(label);
}
static unsigned countEvent(int k,Part* source=0){unsigned n=0;for(unsigned i=0;i<eventCount;++i)if(events[i].kind==k&&(!source||events[i].source==source))++n;return n;}
static bool attached(int k,Part* p,Part* child){for(unsigned i=0;i<eventCount;++i)if(events[i].kind==k && events[i].source==p && events[i].target==child)return true;return false;}
static unsigned findTemplate(const char* key){unsigned n=0;for(unsigned i=0;i<countParts;++i)n+=!strcmp(parts[i].key,key);return n;}
static void releaseActions(){for(unsigned i=0;i<actCount;++i){CAction* a=actions[i];for(Link* p=a->params->next;p!=a->params;){Link* next=p->next;unsigned addr=(unsigned)p->data;if(addr<(unsigned)parts || addr>=(unsigned)(parts+240))::operator delete(p->data);free(p);p=next;}free(a->params);free(a->things);::operator delete(a);}}
static Part* child(Part* parent,const char* name){
 for(unsigned i=0;i<eventCount;++i){Event& e=events[i];if(e.kind==E_CHILD&&e.source==parent&&!strcmp(((Part*)e.target)->key,name))return (Part*)e.target;}
 return 0;
}
static void verifyCategories(unsigned* counts){
 const wchar_t* tags[]={L"TEXT_GUI_MENU_SOCIAL",L"TEXT_GUI_MENU_RENOWN",L"TEXT_GUI_MENU_ALIGNMENT",L"TEXT_GUI_MENU_STEALTH"};
 unsigned category=0;
 for(unsigned i=0;i<eventCount;++i){Event& e=events[i];if(e.kind!=E_SCROLL||e.source!=primaryList)continue;
  assert(category<4);Part* card=(Part*)e.target;wchar_t title[80];wcscpy(title,tags[category]);
  if(counts[category])swprintf(title+wcslen(title),L" x%u",counts[category]);
  assert(!wcscmp(card->text.str(),title)&&!wcscmp(child(card,"PC_SUBTITLE")->text.str(),title));
  assert(countEvent(E_UNAVAILABLE,card)==unsigned(!counts[category]));assert((child(card,"PC_SUB_LIST")!=0)==(counts[category]!=0));++category;
 }
 assert(category==4);
}
static void verifyActions(){
 for(unsigned i=0;i<eventCount;++i){Event& e=events[i];if(e.kind<E_ACT||e.kind>E_NOWHERE)continue;
  CAction* a=(CAction*)e.target;Link* first=a->params->next;Link* last=a->params->previous;Part* p=e.source;
  assert(first!=a->params&&a->valid);unsigned slot;
  if(e.kind==E_DROP&&!strcmp(p->key,"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON")){
   unsigned id=offset<unsigned>(first->data,8);assert(a->type==UI_ACTION_TYPE_SET_EXPRESSION_ITEM_TO_ASSIGN_PC&&first==last);
   bool matches=false;for(unsigned j=0;j<mapState[0].count;++j)if(mapState[0].keys[j]==long(id))matches=child(part(mapState[0].values[j]),"PC_EXPRESSION_ITEM_ASSIGNMENT_ICON")==p;
   assert(matches);continue;
  }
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
struct Component {int key;Blob* data;};
static void scenario(unsigned state){
 seed=state;newRefs=freedRefs=0;eventCount=actCount=countParts=0;primaryList=0;
 top=create("root",1);frame=create("frame");viewport=create("viewport",3);
 for(unsigned i=0;i<3;++i){containers[i]=create("slot");assignedSprite[i]=create("slot-sprite",2);}
 memset(&mannequin,0,sizeof mannequin);offset<Blob*>(&abilities,4)=&mannequin;offset<Blob*>(&mainGame,0x14)=&textbank;
 Component components[2]={{17,&inventory},{99,&abilities}};
 std::vector<Component>& map=offset<std::vector<Component> >(&mannequin,0x44);map.first=components;map.last=map.cap=components+2;
 if(bit(0))mannequin.words[8]|=1u<<17;
 mapState[0].instance=(char*)&inventory+0x1fc;mapState[1].instance=(char*)&inventory+0x208;
 for(i=0;i<2;++i){mapState[i].count=1;mapState[i].keys[0]=99;mapState[i].clears=0;}
 itemCount=(seed/16)%7;slotCount=(seed/9)%4;
 std::vector<long>& quick=offset<std::vector<long> >(&inventory,0x148);quick.first=(long*)assigned;quick.last=quick.cap=quick.first+slotCount;
 for(i=0;i<slotCount;++i)assigned[i]=((seed>>(6+i))&1)?10+i:0;
 misc.words[1]=1;unsigned cats[4]={0},kept=0;std::memset(callBase,0,sizeof callBase);std::memset(callSub,0,sizeof callSub);std::memset(callExpr,0,sizeof callExpr);
 for(i=0;i<itemCount;++i){hasSub[i]=(seed+3*i)%5!=0;hasDef[i]=(seed/3+2*i)%7!=0;categories[i]=int((seed/5+i)%6)-1;
  items[i].words[1]=subs[i].words[1]=defs[i].words[1]=1;items[i].words[0]=(unsigned)typeTable;items[i].words[7]=(unsigned)&manager;subcheck[i][0]=30+i;subs[i].words[10]=40+i;defs[i].words[0x8c/4]=categories[i];
  if(bit(0)&&hasSub[i]&&hasDef[i]){++kept;++cats[categories[i]>=0&&categories[i]<4?categories[i]:0];}
 }
 CComponent* result=((CTCInventoryAbilities*)&abilities)->ConstructPCExpressionsList(component(top));
 assert(result==component(primaryList)&&(result!=0)==bit(0)&&misc.words[1]==1);
 if(!bit(0)){assert(!actCount&&!eventCount&&!mapState[0].clears&&!mapState[1].clears);return;}
 assert(mapState[0].clears==1&&mapState[1].clears==1&&mapState[0].count==kept&&!mapState[1].count);
 unsigned nonempty=0;for(i=0;i<4;++i)nonempty+=cats[i]!=0;
 assert(countEvent(E_SCROLL)==4+kept&&countEvent(E_UNAVAILABLE)==4-nonempty&&countEvent(E_THING)==kept);
 assert(findTemplate("PC_LIST_ITEMS_ACTIONS")==nonempty&&findTemplate("PC_DESCRIPTION_INDEPENDANT")==kept&&findTemplate("PC_SUBTITLE_INDEPENDANT")==kept);
 assert(countEvent(E_FAKE,viewport)==4+kept && countEvent(E_INIT)==1+nonempty);
 assert((countEvent(E_PLACE,frame)!=0)==bit(1));
 for(i=0;i<itemCount;++i){assert(callBase[i]==1&&callSub[i]==unsigned(hasSub[i])&&callExpr[i]==unsigned(hasSub[i]));assert(items[i].words[1]==1&&subs[i].words[1]==1&&defs[i].words[1]==1);}
 unsigned open=0,filled=0;
 for(i=0;i<slotCount;++i)if((seed>>(3+i))&1){++open;filled+=assigned[i]!=0;assert(countEvent(E_ACT,containers[i])==1);}
 assert(actCount==3*open+3*filled+3*kept);
 assert(countEvent(E_SELECT,primaryList)==2*open+filled && countEvent(E_NOWHERE)==filled&&countEvent(E_DROP)==filled+kept&&countEvent(E_INACTIVE)==kept);
 for(i=0;i<mapState[0].count;++i){unsigned k=mapState[0].keys[i]-10;assert(k<itemCount&&hasSub[k]&&hasDef[k]);wchar_t expected[40];swprintf(expected,L"Name %u",10+k);assert(!wcscmp(part(mapState[0].values[i])->text.str(),expected));}
 verifyCategories(cats);verifyActions();assert(newRefs==freedRefs);releaseActions();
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
 struct AbilityAccess:CTCBase {using CTCBase::GetDefinitionManager;using CTCBase::PeekComponent;};
 AbilityAccess* access=reinterpret_cast<AbilityAccess*>(&abilities);assert(&access->PeekComponent()==reinterpret_cast<CMainGameComponent*>(&mainGame));
 assert(&access->GetDefinitionManager()==&CGameDefinitionManager::Get() && manager.GetGlobalIndexFromClassIndex(CCharString("UI_MISC_THINGS_DEF"),1)==7);
 assert(!wcscmp(CTCInventoryItem::GetDescription(10).str(),L"Name 10")&&!wcscmp(CTCInventoryItem::GetDetails(10).str(),L"Detail 10"));
 assert(CTCInventoryItem::GetEngineGraphic(10).bank==90);
}
int main(){checkFixtures();vtables();typeTable[14]=(unsigned)&getSub;for(unsigned i=0;i<8192;++i)scenario(i);puts("005f59c7_TEST PASS 8192 expression menu cases");}

