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
inline CUserProfileManager& __fastcall CUserProfileManager::Get() {
    ++queries;
    return *reinterpret_cast<CUserProfileManager*>(profile);
}
inline void CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant() {
    assert(this==reinterpret_cast<CUserProfileManager*>(profile) && queries==1);
    ++captures;
}
inline void NInventory::CCategory::SetAsSelected(bool active) {
    assert(this==reinterpret_cast<NInventory::CCategory*>(categories+state.selected));
    assert(active && !state.moving);
    ++selections;
}
inline void NInventory::CTCInventoryBase::UpdateInventoryAnim() {
    assert(this==reinterpret_cast<void*>(&state) && captures==1);
    ++updates;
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
        state.categories=categories;
        state.open=(i&64)!=0;
        state.moving=(i&128)!=0;
        state.movement=(i&256)?1.0f:(i&512)?0.5f:1.5f;
        state.selected=i%5;
        bool select=state.open && state.moving && state.movement==1.0f;
        bool stillMoving=state.moving && !select;
        base->CTCInventoryBase::GlobalUpdate((i&1024)!=0);
        assert(updates==unsigned(state.open) && captures==unsigned(state.open));
        assert(selections==unsigned(select));
        assert(state.moving==stillMoving && queries==unsigned(state.open));
    }
}
int main() {
    assert(&CUserProfileManager::Get);
    assert(&CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant);
    assert(&NInventory::CCategory::SetAsSelected);
    assert(&NInventory::CTCInventoryBase::UpdateInventoryAnim);
    exercise();
    puts("005bdd39_TEST PASS 8192");
}
