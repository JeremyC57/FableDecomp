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

inline CWideString __fastcall CTCInventoryItem::GetDetails(long index) {
    assert(index==requested);
    checkOrder(0);
    CWideString result;
    result.data=(void*)&requested;
    ++descriptions;
    return result;
}
inline const CWideString& CWideString::operator=(const CWideString& right) {
    assert(right.data==&requested && descriptions==1);
    checkOrder(1);
    data=right.data;
    return *this;
}
static void checkDescription(unsigned i,NInventory::CTCInventoryBase* base) {
    descriptionMode=1;
    stage=0;
    {
        CWideString out;
        out.data=0;
        requested=long(i)-4096;
        base->CTCInventoryBase::GetItemDescription(out,requested,(i&1)!=0);
        assert(stage==3 && descriptions==0 && out.data==&requested);
        out.data=0;
    }
    descriptionMode=0;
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
        checkDescription(i,base);
    }
}
int main() {
    assert(&CTCInventoryItem::GetDetails);
    assert(&CWideString::operator=);
    { CWideString warm; }
    exercise();
    puts("005bc6b3_TEST PASS 8192");
}
