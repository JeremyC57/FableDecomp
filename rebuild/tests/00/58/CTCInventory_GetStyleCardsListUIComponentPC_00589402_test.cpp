#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cwchar>
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#include "engine/EUIInventoryCategory.h"
#include "engine/NUISystem_EActionType.h"
class CCharString {public:const char* value;CCharString(const char*,long=-1);CCharString(const CCharString& x):value(x.value){}~CCharString();};
inline CCharString::CCharString(const char* x,long n):value(x){assert(n==-1);}
inline CCharString::~CCharString(){}
static wchar_t buffers[128][90];static unsigned used;
static wchar_t* buffer(){assert(used<128);wchar_t* p=buffers[used++];*p=0;return p;}
class CWideString {public:wchar_t* value;CWideString();CWideString(const wchar_t*);CWideString(const CWideString& x):value(buffer()){wcscpy(value,x.value);}~CWideString();const CWideString& operator=(const CWideString&);const CWideString& operator+=(const CWideString&);};
inline CWideString::CWideString():value(buffer()){}
inline CWideString::CWideString(const wchar_t* s):value(buffer()){wcscpy(value,s);}
inline CWideString::~CWideString(){}
inline const CWideString& CWideString::operator=(const CWideString& x){wcscpy(value,x.value);return *this;}
inline const CWideString& CWideString::operator+=(const CWideString& x){wcscat(value,x.value);return *this;}
inline CWideString __fastcall GFIntToWideString(long n){wchar_t p[24];swprintf(p,L"%ld",n);return CWideString(p);}
class CTCInventoryStats {public:static CWideString __fastcall GetXString();};
inline CWideString __fastcall CTCInventoryStats::GetXString(){return CWideString(L" x");}
namespace std {template<class A,class B>struct pair{A first;B second;};template<class T>class allocator{};
template<class T,class A=allocator<T> >class vector {public:T *first,*last,*limit;};}
template<class T>class CCountedPointer {public:T* data;void* info;CCountedPointer(T*);};
template<class T>CCountedPointer<T>::CCountedPointer(T* p):data(p),info(0){}
template<class T>class CDefPointer {public:T* p;CDefPointer(T* q=0):p(q){}CDefPointer(const CDefPointer& x):p(x.p){}~CDefPointer(){}};
class CDefClassBase{};class CHairCardDef{};class CTattooDef{public:bool IsInvalidCustomTattoo()const;};
static unsigned defs[4][25],manager,inventory,seed,expectedIndex,inventorySize,bookCalls,expCalls,categoryCalls,hairCalls,tattooCalls,invalidCalls,managerCalls,globalCalls;
static unsigned chosenGroup,subIndex=23,subCalls,subGets,subTable[15],body;
static bool subPresent,subResolved;
struct SourceDef {virtual const unsigned* sub(const CCharString& name){assert(!strcmp(name.value,"CAppearanceModifierDef"));++subCalls;return subPresent?&subIndex:0;}};static SourceDef definitionVirtual;
static bool book,expression,hair,tattoo,invalid,record;
static EUIInventoryCategory category;
class CDefinitionManager {protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);public:CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager{};
class CTCBase{protected:const CGameDefinitionManager& GetDefinitionManager()const;};
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager()const{++managerCalls;return *reinterpret_cast<const CGameDefinitionManager*>(&manager);}
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long id){assert(id==long(subIndex)&&this==reinterpret_cast<CDefinitionManager*>(&manager));++subGets;if(subResolved){++defs[3][1];return reinterpret_cast<CDefClassBase*>(defs[3]);}return CDefPointer<CDefClassBase>();}
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)const{
    assert(n==17);++globalCalls;if(record){++defs[2][1];return reinterpret_cast<CDefClassBase*>(defs[2]);}return CDefPointer<const CDefClassBase>();
}
class CTCInventoryItem {public:static bool __fastcall IsBook(long);static bool __fastcall IsExpression(long);static EUIInventoryCategory __fastcall GetUIInventoryCategory(long);static CDefPointer<const CHairCardDef> __fastcall GetHairCardDef(long);static CDefPointer<const CTattooDef> __fastcall GetTattooCardDef(long);static CWideString __fastcall GetDescription(long);};
inline bool __fastcall CTCInventoryItem::IsBook(long n){++bookCalls;return n!=long(expectedIndex)||book;}
inline bool __fastcall CTCInventoryItem::IsExpression(long n){assert(n==long(expectedIndex));++expCalls;return expression;}
inline EUIInventoryCategory __fastcall CTCInventoryItem::GetUIInventoryCategory(long n){assert(n==long(expectedIndex));++categoryCalls;return category;}
inline CDefPointer<const CHairCardDef> __fastcall CTCInventoryItem::GetHairCardDef(long n){assert(n==long(expectedIndex));++hairCalls;if(hair){++defs[0][1];return reinterpret_cast<CHairCardDef*>(defs[0]);}return CDefPointer<const CHairCardDef>();}
inline CDefPointer<const CTattooDef> __fastcall CTCInventoryItem::GetTattooCardDef(long n){assert(n==long(expectedIndex));++tattooCalls;if(tattoo){++defs[1][1];return reinterpret_cast<CTattooDef*>(defs[1]);}return CDefPointer<const CTattooDef>();}
inline bool CTattooDef::IsInvalidCustomTattoo()const{assert(this==reinterpret_cast<const CTattooDef*>(defs[1]));++invalidCalls;return invalid;}
inline CWideString __fastcall CTCInventoryItem::GetDescription(long id){assert(id==long(expectedIndex));return CWideString(L"tattoo");}
namespace NInventory {class CTCInventoryBase {public:void GetAllItems(std::vector<std::pair<long,long> >&)const;};
inline void CTCInventoryBase::GetAllItems(std::vector<std::pair<long,long> >& v)const{
    assert(!v.first);typedef std::pair<long,long> Pair;if(!inventorySize)return;
    v.first=(Pair*)::operator new(inventorySize*sizeof(Pair));v.last=v.limit=v.first+inventorySize;
    for(unsigned i=0;i<inventorySize;++i){v.first[i].first=(i==inventorySize/2)?expectedIndex:expectedIndex+1;v.first[i].second=3+i;}
}}
namespace NUISystem {
class CComponent{};class CActionParam{};
struct Node {Node* next;Node* prev;void* data;};
static Node* head(){Node* p=(Node*)malloc(sizeof(Node));p->next=p->prev=p;return p;}
class CAction{public:EActionType type;Node* params;Node* things;bool valid;CAction();void AddParam(CActionParam*,CCountedPointer<CAction>&);};
class CActionParamString {public:unsigned pad[2];void* val;CActionParamString(CWideString&);};
static CAction* actions[16];static unsigned actionCount,paramCalls;
inline CAction::CAction():type(UI_ACTION_TYPE_NONE),params(head()),things(head()),valid(true){assert(actionCount<16);actions[actionCount++]=this;}
inline void CAction::AddParam(CActionParam* p,CCountedPointer<CAction>& me){assert(me.data==this);++paramCalls;}
inline CActionParamString::CActionParamString(CWideString& w){assert(!wcscmp(w.value,L"PC_MODEL"));pad[0]=0;pad[1]=4;val=w.value;}
class CManager {public:static CManager* __fastcall GetInstance();CComponent* CreateComponent(const CCharString&,bool);CComponent* CreateMenuEntryComponent(const CWideString&,float,float,const CCharString&,float,const CCharString,float,CCharString);};
inline CManager* __fastcall CManager::GetInstance(){return reinterpret_cast<CManager*>(&manager);}
}
using namespace NUISystem;
template class CCountedPointer<CAction>;template class CCountedPointer<CComponent>;
class CTCInventory {public:void GetStyleCardsListUIComponentPC(long,long,long,CComponent*);};
struct Part {unsigned* slots;long index;CWideString text;bool changed,unavailable;unsigned componentData[10];};
static Part parts[18];static unsigned table[165],listTable[165],createCount,menuCount,nonScrolling,positioned,offsets,scrolling,selectCount,unselectCount,visibleCount,inactiveCount,attachments,renamed;
enum {ROOT,FRAME,ENTRY=2,BUTTON=5,TITLE=8,SUB=11,LIST=14,HEADING,ITEM,VIEW};
static unsigned mask,haveFrame;
static CComponent* part(unsigned i){return reinterpret_cast<CComponent*>(parts+i);}
static const char* menuNames[3]={"PC_MENU_ENTRY_HAIRCUTS","PC_MENU_ENTRY_FACIAL_HAIR","PC_MENU_ENTRY_TATTOOS"};
static const char* buttonNames[3]={"PC_HAIRCUTS_BUTTON","PC_FACIAL_HAIR_BUTTON","PC_TATTOOS_BUTTON"};
static const char* titleNames[3]={"PC_TEXT_HAIRCUTS","PC_TEXT_FACIAL_HAIR","PC_TEXT_TATTOOS"};
static const char* subNames[3]={"PC_HAIRCUTS_SUBTITLE","PC_FACIAL_HAIR_SUBTITLE","PC_TATTOOS_SUBTITLE"};
struct Behaviour {
    long index;
    virtual CComponent* find(CCharString name){const char* s=name.value;if(index==ROOT){if(!strcmp(s,"PC_UI_FRAME"))return haveFrame?part(FRAME):0;if(!strcmp(s,"PC_DESCRIPTION_VIEWPORT"))return part(VIEW);
        for(unsigned i=0;i<3;++i)if(!strcmp(s,menuNames[i]))return part(ENTRY+i);}
        if(index>=ENTRY&&index<ENTRY+3){unsigned i=index-ENTRY;if(!strcmp(s,buttonNames[i]))return part(BUTTON+i);if(!strcmp(s,subNames[i]))return mask&(1u<<i)?part(SUB+i):0;}
        if(index>=BUTTON&&index<BUTTON+3 && !strcmp(s,titleNames[index-BUTTON]))return part(TITLE+index-BUTTON);
        assert(false);return 0;}
    virtual void unavailable(){assert(index>=ENTRY&&index<ENTRY+3);parts[index].unavailable=true;}
    virtual const CWideString& get(){assert(index>=TITLE&&index<TITLE+3);return parts[index].text;}
    virtual void set(const CWideString& w,bool a,bool b){assert(a&&b&&index>=TITLE&&index<SUB+3);parts[index].text=w;parts[index].changed=true;}
    virtual void nonScroll(CCountedPointer<CComponent>& p){assert(index==LIST&&p.data==part(HEADING));++nonScrolling;}
    virtual void place(CComponent* p){assert(index==FRAME&&p==part(HEADING));++positioned;}
    virtual void init(unsigned long n){assert(index==LIST&&n==1);++offsets;}
    virtual void select(CCountedPointer<CAction>& p){assert(index==ITEM&&p.data);++selectCount;}
    virtual void unselect(CCountedPointer<CAction>& p){assert(index==ITEM&&p.data);++unselectCount;}
    virtual void visible(CCountedPointer<CAction>& p){assert(index==ITEM&&p.data);++visibleCount;}
    virtual void scroll(CCountedPointer<CComponent>& p){assert(index==LIST&&p.data==part(ITEM));++scrolling;}
    virtual void child(CCountedPointer<CComponent>& p){assert(index==long(ENTRY+chosenGroup)&&p.data==part(LIST));++attachments;}
    virtual void name(const CCharString& s){assert(index==long(ENTRY+chosenGroup)&&!strcmp(s.value,"STYLE_CARDS_LIST"));++renamed;}
    virtual void inactive(CCountedPointer<CAction>& p){assert(index==long(ENTRY+chosenGroup)&&p.data);++inactiveCount;}
    virtual void* destroy(unsigned flags){assert(index==ITEM&&flags==1);return this;}
};
static Behaviour behavior;
inline CComponent* CManager::CreateComponent(const CCharString& s,bool flag){assert(!flag);++createCount;if(!strcmp(s.value,"PC_SUB_LIST"))return part(LIST);const char* titles[]={"PC_HAIRCUTS_TITLE","PC_FACIAL_HAIR_TITLE","PC_TATTOOS_TITLE"};assert(chosenGroup<3&&!strcmp(s.value,titles[chosenGroup]));return part(HEADING);}
inline CComponent* CManager::CreateMenuEntryComponent(const CWideString& w,float a,float b,const CCharString& s,float c,const CCharString blank,float d,CCharString button){
    assert(!wcscmp(w.value,L"tattoo")&&a==0&&b==1&&c==0&&d==0&&!strcmp(s.value,"PC_MENU_ENTRY_TEMPLATE")&&!*blank.value&&!strcmp(button.value,"PC_BUTTON_BASTARD"));++menuCount;return part(ITEM);}
static void inspectActions(){
    EActionType expected[]={UI_ACTION_ADD_MESH_CHILD,UI_ACTION_REMOVE_MESH_CHILD,UI_ACTION_LOAD_ITEM_DESC,UI_ACTION_UNLOAD_ITEM_DESC,UI_ACTION_LOAD_ITEM_MENU_ENTRY_NAME,UI_ACTION_TYPE_DELETE};
    const unsigned sizes[]={2,0,2,0,2,1};
    for(unsigned i=0;i<6;++i){CAction* a=actions[i];assert(a->type==expected[i]&&a->valid);unsigned count=0;
        for(Node* n=a->params->next;n!=a->params;n=n->next,++count){assert(count<sizes[i]);
            if(i==5)assert(n->data==reinterpret_cast<char*>(part(ENTRY+chosenGroup))+0x18);
            else if(i==0&&count==1)assert(!wcscmp(static_cast<const wchar_t*>(reinterpret_cast<CActionParamString*>(n->data)->val),L"PC_MODEL"));
            else assert(reinterpret_cast<unsigned*>(n->data)[2]==(count?3+inventorySize/2:expectedIndex));}
        assert(count==sizes[i]);}
}
static void releaseActions(){
    for(unsigned i=0;i<actionCount;++i){CAction* a=actions[i];Node* h=a->params;Node* q=h->next;
        while(q!=h){Node* next=q->next;if(i!=5)::operator delete(q->data);free(q);q=next;}
        free(h);free(a->things);::operator delete(a);}
}
struct InventoryAccess : CTCBase { using CTCBase::GetDefinitionManager; };
struct DefinitionAccess : CDefinitionManager { using CDefinitionManager::GetPDefFromGlobalIndex; };
static void checkFixtures() {
    CCharString title("PC_SUB_LIST");CWideString w(L"PC_MODEL"),empty;
    empty=w;empty+=CWideString(L"!");
    assert(!wcscmp(empty.value,L"PC_MODEL!") && !wcscmp(GFIntToWideString(3).value,L"3") && !wcscmp(CTCInventoryStats::GetXString().value,L" x"));
    InventoryAccess access;DefinitionAccess& defsAccess=*reinterpret_cast<DefinitionAccess*>(&manager);
    assert(&access.GetDefinitionManager()==reinterpret_cast<CGameDefinitionManager*>(&manager));
    assert(!defsAccess.GetPDefFromGlobalIndex(subIndex).p && !static_cast<const DefinitionAccess&>(defsAccess).GetPDefFromGlobalIndex(17).p);
    assert(!CTCInventoryItem::IsBook(0) && !CTCInventoryItem::IsExpression(0));
    assert(CTCInventoryItem::GetUIInventoryCategory(0)==category && !CTCInventoryItem::GetHairCardDef(0).p && !CTCInventoryItem::GetTattooCardDef(0).p);
    assert(!reinterpret_cast<CTattooDef*>(defs[1])->IsInvalidCustomTattoo() && !wcscmp(CTCInventoryItem::GetDescription(0).value,L"tattoo"));
    NInventory::CTCInventoryBase inventoryBase;std::vector<std::pair<long,long> > items;items.first=items.last=items.limit=0;inventoryBase.GetAllItems(items);assert(!items.first);
    CActionParamString param(w); CAction* action=new CAction();CCountedPointer<CAction> counted(action);action->AddParam(reinterpret_cast<CActionParam*>(&param),counted);
    assert(paramCalls==1 && actionCount==1);releaseActions();actionCount=0;
    CManager* m=CManager::GetInstance();
    assert(m->CreateComponent(title,false)==part(LIST));
    assert(m->CreateMenuEntryComponent(CWideString(L"tattoo"),0,1,CCharString("PC_MENU_ENTRY_TEMPLATE"),0,CCharString(""),0,CCharString("PC_BUTTON_BASTARD"))==part(ITEM));
}
int main(){
    checkFixtures();
    unsigned* vt=*reinterpret_cast<unsigned**>(&behavior);
    table[0]=vt[14];table[3]=vt[0];table[92]=vt[1];table[142]=vt[2];table[144]=vt[3];
    table[145]=vt[4];table[124]=vt[5];table[156]=vt[6];table[67]=vt[7];table[152]=vt[8];table[153]=vt[9];
    table[60]=vt[11];table[83]=vt[12];table[70]=vt[13];memcpy(listTable,table,sizeof(table));listTable[152]=vt[10];
    subTable[14]=(*reinterpret_cast<unsigned**>(&definitionVirtual))[0];defs[2][0]=reinterpret_cast<unsigned>(subTable);defs[2][7]=reinterpret_cast<unsigned>(&manager);
    unsigned active=0,cases=0;
    for(seed=0;seed<16384;++seed){
        used=0;book=(seed&1)!=0;expression=(seed&2)!=0;hair=(seed&4)!=0;tattoo=(seed&8)!=0;invalid=(seed&16)!=0;record=(seed&32)!=0;
        category=EUIInventoryCategory(int((seed/64)%7)-1);mask=(seed/448)%8;haveFrame=(seed/33)&1;inventorySize=(seed/17)%5;expectedIndex=13+seed%19;defs[0][10]=17;
        unsigned bodyFlags[]={0,0x10,0x80,0x100,0x110,0x190};body=bodyFlags[(seed/7)%6];defs[3][0x40/4]=body;subPresent=(seed%5)!=0;subResolved=(seed%7)!=0;
        bool kept=inventorySize&&!book;bool classified=kept&&!expression;bool candidate=classified&&(int(category)<0||int(category)>3);
        chosenGroup=3;if(candidate&&!hair&&tattoo&&!invalid)chosenGroup=2;
        if(candidate&&hair&&record&&subPresent&&subResolved){if(body&0x180)chosenGroup=1;else if(body&0x10)chosenGroup=0;}
        bool show=chosenGroup<3;for(unsigned i=0;i<4;++i)defs[i][1]=11;
        subGets=subCalls=0;
        for(i=0;i<18;++i){parts[i].slots=i==LIST?listTable:table;parts[i].index=i;parts[i].text.value=buffer();wcscpy(parts[i].text.value,L"cards");parts[i].changed=parts[i].unavailable=false;}
        bookCalls=expCalls=categoryCalls=hairCalls=tattooCalls=invalidCalls=managerCalls=globalCalls=0;
        actionCount=paramCalls=createCount=menuCount=nonScrolling=positioned=offsets=scrolling=selectCount=unselectCount=visibleCount=inactiveCount=attachments=renamed=0;
        long total[3]={long(seed%21)-3,long(seed%51),long(seed%11)-6};
        reinterpret_cast<CTCInventory*>(&inventory)->GetStyleCardsListUIComponentPC(total[0],total[1],total[2],part(ROOT));
        assert(subCalls==unsigned(candidate&&hair&&record)&&subGets==unsigned(candidate&&hair&&record&&subPresent));
        assert(bookCalls==inventorySize&&expCalls==unsigned(kept)&&categoryCalls==unsigned(classified));
        assert(hairCalls==unsigned(candidate)&&tattooCalls==unsigned(candidate)&&invalidCalls==unsigned(candidate&&!hair&&tattoo));
        assert(managerCalls==unsigned(candidate&&hair)&&globalCalls==managerCalls);
        for(i=0;i<3;++i){wchar_t text[90];swprintf(text,L"cards x%ld",total[i]);assert(parts[TITLE+i].changed&&!wcscmp(parts[TITLE+i].text.value,text));
            assert(parts[SUB+i].changed==((mask&(1u<<i))!=0) && (!parts[SUB+i].changed||!wcscmp(parts[SUB+i].text.value,text)));
            assert(parts[ENTRY+i].unavailable==(i!=chosenGroup)&&defs[i][1]==11);}
        assert(actionCount==6*unsigned(show)&&createCount==2*unsigned(show)&&menuCount==unsigned(show)&&nonScrolling==unsigned(show)&&positioned==unsigned(show&&haveFrame)&&offsets==unsigned(show)&&scrolling==unsigned(show));
        assert(selectCount==2*unsigned(show)&&unselectCount==2*unsigned(show)&&visibleCount==unsigned(show)&&inactiveCount==unsigned(show)&&attachments==unsigned(show)&&renamed==unsigned(show));
        assert(defs[3][1]==11); if(show){assert(paramCalls==8);inspectActions();++active;}releaseActions();++cases;
    }
    printf("%u native inventory classification and PC title/subtitle cases, %u full haircut, facial-hair or tattoo action lists\n00589402_TEST PASS\n",cases,active);return 0;
}

