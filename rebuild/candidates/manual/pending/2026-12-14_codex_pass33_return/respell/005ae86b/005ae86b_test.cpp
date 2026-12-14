#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
class C2DVector { public: float x,y; };
class C3DVector { public: float x,y,z; };
struct InventoryImage {
    unsigned vtable;
    unsigned parent;
    unsigned status;
    void** first; void** last; void** limit;
    unsigned unused[2];
    void* categories;
    unsigned pad[13];
    bool open;
    unsigned data[3];
    void* definition;
    long globalIndex;
    long selected;
    unsigned pad2[5];
    bool dying;
    bool moving;
    float movement;
    unsigned pad3[15];
    float current[6],previous[6],x,lastX,y,lastY,z,lastZ,gainX,gainY,gainZ;
    unsigned tail[15];
    bool valid;
    unsigned gap[46];
    bool tradeOpen;
    void* mouse;
    unsigned pad4[2];
    float fadeTime;
};
struct Item {long type;unsigned data[4];};
struct Category {
    unsigned data[2];
    Item* first;Item* last;Item* end;
    unsigned def;
    InventoryImage* owner;
    long globalIndex,selected,highlight;
    bool active,display;
};
static InventoryImage state;
static Category categories[5];
static unsigned profile[80];
static C2DVector input;
static unsigned queries,captures,selections,forwarded,updates,axes,rotations,highlights;
static unsigned stage;
static long highlighted;
static bool expectedPause;
static bool nearValue(float a,float b){return fabs(a-b)<0.000002;}
static void checkOrder(unsigned required){assert(stage++==required);}
static void* component;
static unsigned int stringCount;
static int descriptions;
static long requested;
static int descriptionMode;
class CUserProfileManager {
public:
    static CUserProfileManager& __fastcall Get();
    void CaptureBackBufferForUIBackground();
    void CaptureBackBufferForUIBackgroundIfNonExistant();
};
class CMainGameComponent {
protected:
    static long ConstantFPS;
    static CMainGameComponent* PMainGameComponent;
public:
    static void set(CMainGameComponent* game,long fps) {PMainGameComponent=game; ConstantFPS=fps;}
};
long CMainGameComponent::ConstantFPS=1;
CMainGameComponent* CMainGameComponent::PMainGameComponent=0;
class CRightHandedSet {
public:
    void Rotate(const C3DVector&,float);
};
static float expectedAngles[3];
extern const C3DVector g_XAxis={1,0,0},g_YAxis={0,1,0},g_ZAxis={0,0,1};
class CCharString {
public:
    const char* text;
    CCharString(const char*,long);
    ~CCharString();
};
namespace std {
template<class T>class allocator {};
template<class T,class A=allocator<T> >class vector {public:void push_back(const T&);};
}
namespace NUISystem {class CComponent;}
class CWideString {public:
    void* data;
    CWideString() : data(0) {}
    CWideString(const CWideString& s) : data(s.data) {++descriptions;}
    const CWideString& operator=(const CWideString&);
    ~CWideString() {
        if(data && descriptionMode) {
            if(stage==2) checkOrder(2);
            --descriptions;
        }
    }
};
namespace NInventory {
class CTCInventoryBase {
public:
    virtual void GlobalUpdate(bool);
    virtual void GetItemDescription(CWideString&,long,bool) const;
    virtual void OpenInventory();
    void CaptureBackBufferToTexture();
    void UpdateInventoryAnim();
    void UpdateInventoryAnimXAxis();
    void UpdateInventoryAnimZAxis();
    void GetRightStickPosition(C2DVector&);
};
}
class CTCInventoryTrade {
    void ConstructActualInventoryPC();
public:
    static void checkSetup() {assert(&CTCInventoryTrade::ConstructActualInventoryPC);}
    virtual void GlobalUpdate(bool);
    virtual void OnItemSelected(long,bool&);
    virtual bool GetIsEnabled() const;
    virtual void OpenInventoryPC();
};
class CTCInventoryItem {
public:
    static CWideString __fastcall GetDetails(long);
};
class CASoundManager {};
CASoundManager* PSoundManager;
namespace NUISystem {
class CManager {
public:
    static CManager* __fastcall GetInstance();
    CComponent* CreateComponent(const CCharString&,bool);
};
}
static unsigned* engineVtable[77];
static unsigned* soundTable[47];
static unsigned* managerTable[27];
static unsigned* componentTable[44];
static void* engine=engineVtable;
static void* manager=managerTable;
static void* sound=soundTable;
static void* cursor=componentTable;
static unsigned game[12],display[13];
static void* store[2];
namespace NInventory { class CCategory {public:void SetAsSelected(bool);}; }

static unsigned sounds;
static void __fastcall render(void* self,void*,bool value) {
    assert(self==&engine && !value && captures==1);
    checkOrder(0);
}
static void __fastcall gain(void* self,void*,long category,float value,float delay) {
    const long categories[]={0x10,0x40,0x80};
    assert(self==&sound && !state.fadeTime && sounds<3 && categories[sounds]==category);
    assert(value==0 && delay==500 && stage==1);
    ++sounds;
}
static void __fastcall setTrade(void* self,void*,CTCInventoryTrade* trade) {
    assert(self==&manager && trade==reinterpret_cast<void*>(&state));
    checkOrder(2);
}
static void __fastcall setThing(void* self,void*,void* parent) {
    assert(self==&manager && parent==(void*)state.parent);
    checkOrder(3);
}
static void __fastcall initialise(void* self,void*) {
    assert(self==&cursor && state.mouse==self && !stringCount);
    checkOrder(8);
}
inline void NInventory::CTCInventoryBase::CaptureBackBufferToTexture() {
    assert(this==reinterpret_cast<void*>(&state) && !stage);
    ++captures;
}
inline NUISystem::CManager* __fastcall NUISystem::CManager::GetInstance() {
    assert(sounds==(PSoundManager?3u:0u));
    checkOrder(1);
    return reinterpret_cast<NUISystem::CManager*>(&manager);
}
inline void CTCInventoryTrade::ConstructActualInventoryPC() {
    assert(this==reinterpret_cast<void*>(&state));
    checkOrder(4);
}
inline CCharString::CCharString(const char* text_,long n):text(text_) {
    assert(n==-1 && !strcmp(text,"UI_MOUSE_POINTER"));
    checkOrder(5);
    ++stringCount;
}
inline NUISystem::CComponent* NUISystem::CManager::CreateComponent(const CCharString& name,bool flag) {
    assert(this==reinterpret_cast<void*>(&manager) && !strcmp(name.text,"UI_MOUSE_POINTER") && !flag);
    checkOrder(6);
    return reinterpret_cast<NUISystem::CComponent*>(&cursor);
}
inline CCharString::~CCharString() {
    assert(stringCount==1);
    checkOrder(7);
    --stringCount;
}
namespace std {
template<> inline void vector<NUISystem::CComponent*>::push_back(NUISystem::CComponent* const& value) {
    checkOrder(9);
    assert(this==reinterpret_cast<void*>(&state.first) && &value==reinterpret_cast<NUISystem::CComponent**>(&state.mouse));
    assert(value==reinterpret_cast<void*>(&cursor));
    *state.last++=value;
}
}
inline void NInventory::CTCInventoryBase::OpenInventory() {
    assert(this==reinterpret_cast<void*>(&state) && !state.tradeOpen && state.last==store+1);
    checkOrder(10);
}
static void checkOpen(unsigned i,CTCInventoryTrade* trade) {
    stage=captures=queries=sounds=stringCount=0;
    state.first=state.last=store;
    state.limit=store+2;
    state.fadeTime=2;
    state.parent=(unsigned)&profile[i%80];
    engineVtable[76]=(unsigned*)&render;
    soundTable[46]=(unsigned*)&gain;
    managerTable[23]=(unsigned*)&setTrade;
    managerTable[26]=(unsigned*)&setThing;
    componentTable[43]=(unsigned*)&initialise;
    PSoundManager=(i&1)?reinterpret_cast<CASoundManager*>(&sound):0;
    game[0x28/4]=unsigned(display);
    display[0x2c/4]=unsigned(&engine);
    CMainGameComponent::set(reinterpret_cast<CMainGameComponent*>(game),8);
    trade->CTCInventoryTrade::OpenInventoryPC();
    assert(captures==1 && state.tradeOpen && stage==11 && store[0]==&cursor && !state.fadeTime);
}
static void exercise() {
    NInventory::CTCInventoryBase* base=reinterpret_cast<NInventory::CTCInventoryBase*>(&state);
    CTCInventoryTrade* trade=reinterpret_cast<CTCInventoryTrade*>(&state);
    assert((char*)&state.open-(char*)&state==0x58 && (char*)&state.selected-(char*)&state==0x70);
    assert((char*)&state.movement-(char*)&state==0x8c && (char*)&state.current-(char*)&state==0xcc);
    assert((char*)&state.valid-(char*)&state==0x15c && (char*)&state.tradeOpen-(char*)&state==0x218);
    assert(sizeof(Category)==44 && sizeof(Item)==20);
    for(unsigned i=0;i<8192;++i) {
        memset(&state,0,sizeof state);
        captures=queries=selections=axes=rotations=forwarded=updates=0;
        checkOpen(i,trade);
    }
}
int main() {
    assert(&NUISystem::CManager::GetInstance);
    assert(&NUISystem::CManager::CreateComponent);
    assert(&std::vector<NUISystem::CComponent*>::push_back);
    assert(&NInventory::CTCInventoryBase::CaptureBackBufferToTexture);
    CTCInventoryTrade::checkSetup();
    stage=5;
    { CCharString warm("UI_MOUSE_POINTER",-1);stage=7; }
    stage=10;state.first=store;state.last=store+1;
    reinterpret_cast<NInventory::CTCInventoryBase*>(&state)->CTCInventoryBase::OpenInventory();
    exercise();
    puts("005ae86b_TEST PASS 8192");
}
