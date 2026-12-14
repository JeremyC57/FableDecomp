#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
class CCharString {
public:
    const char* text;
    CCharString(const char*,long);
    ~CCharString();
};

static unsigned calls,seq[32];
static void event(unsigned kind) { assert(calls<32);seq[calls++]=kind; }
template<class T> static unsigned addr(T p){return reinterpret_cast<unsigned>(p);}
static unsigned owner[160],actor[25],ui[1],engine[1],display[12],component[11],sound[1],managerSlots[27],engineSlots[77],soundSlots[47],slots[88];
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;
};
CMainGameComponent* CMainGameComponent::PMainGameComponent=reinterpret_cast<CMainGameComponent*>(component);
class CASoundManager;
CASoundManager* PSoundManager;
class CUserProfileManager {
public:
    static CUserProfileManager& __fastcall Get();
    void CaptureBackBufferForUIBackground();
};
static CUserProfileManager user;
CUserProfileManager& CUserProfileManager::Get() {return user;}
void CUserProfileManager::CaptureBackBufferForUIBackground() { assert(this==&user);event(3); }
namespace NUISystem {
class CComponent;
class CManager {
public:
    static CManager* __fastcall GetInstance();
    static void __fastcall OnOpenMenus();
    CComponent* CreateComponent(const CCharString&,bool);
};
CManager* CManager::GetInstance(){return reinterpret_cast<CManager*>(ui);}
void CManager::OnOpenMenus(){event(1);}
}
static void __fastcall player(unsigned* self,void*,unsigned* thing)
{
    assert(self==ui && thing==actor);event(2);
}
static void __fastcall render(unsigned* self,void*,bool enable)
{
    assert(self==engine && !enable);event(4);
}
static void __fastcall fade(unsigned* self,void*,long channel,float level,float duration)
{
    assert(self==sound && level==0.0f && duration==500.0f);event(channel);
}
static void init(unsigned i)
{
    memset(owner,0x78,sizeof owner);calls=0;
    owner[0]=addr(slots);owner[1]=addr(actor);
    component[10]=addr(display);display[11]=addr(engine);
    ui[0]=addr(managerSlots);engine[0]=addr(engineSlots);sound[0]=addr(soundSlots);
    managerSlots[26]=addr(player);engineSlots[76]=addr(render);soundSlots[46]=addr(fade);
    PSoundManager=(i&1)?reinterpret_cast<CASoundManager*>(sound):0;
}

CCharString::CCharString(const char* value,long n):text(value) { assert(n==-1 && !strcmp(text,"UI_MOUSE_POINTER"));event(18); }
CCharString::~CCharString() { event(20); }
static unsigned mapSlots[4],previousSlots[4],previous[1],viewSlots[49],screen[1],cursor[1],sample,queries;
namespace NHeroInformationScreens {
enum EScreenType { INVENTORY_MAP_SCREEN=8 };
class CBase;
class CManager {
public:
    const CBase* GetCurrentScreen();
    void SelectScreenOfType(EScreenType);
};
static CManager manager;
const CBase* CManager::GetCurrentScreen() {assert(this==&manager);event(7);return reinterpret_cast<CBase*>(previous);}
void CManager::SelectScreenOfType(EScreenType type) { assert(this==&manager && type==INVENTORY_MAP_SCREEN);event(11); }
}
class CPlayerGui {
public:
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;
};
static CPlayerGui gui;
NHeroInformationScreens::CManager* CPlayerGui::GetPHeroInfoScreensManager() const {assert(this==&gui);event(6);return &NHeroInformationScreens::manager;}
template<class T> class CCountedPointer {public:T* item;};
template<class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
};
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass={&gui};
namespace NInventory {
class CTCInventoryBase {
public:
    virtual void OpenInventory();
};
void CTCInventoryBase::OpenInventory() { assert(addr(this)==addr(owner));event(12); }
}
class CTCInventoryMap {
    void FindTeleports();
public:
    NUISystem::CComponent* ConstructPCMapList(bool,bool*);
    virtual void OpenInventory();
};
void CTCInventoryMap::FindTeleports() {
    assert(addr(this)==addr(owner) && owner[0x234/4]==0x78787801);
    event(10);
}
NUISystem::CComponent* CTCInventoryMap::ConstructPCMapList(bool a,bool* out) {
    assert(addr(this)==addr(owner) && !a && !out);event(15);
    return (sample&4)?reinterpret_cast<NUISystem::CComponent*>(screen):0;
}
NUISystem::CComponent* NUISystem::CManager::CreateComponent(const CCharString& name,bool flag){
    assert(addr(this)==addr(ui) && !flag && !strcmp(name.text,"UI_MOUSE_POINTER"));event(19);
    return reinterpret_cast<NUISystem::CComponent*>(cursor);
}
static void __fastcall activate(unsigned* self,void*,unsigned* thing){assert(self==ui && thing==owner);event(13);}
static void __fastcall select(unsigned* self,void*,long state){assert(self==owner && !state);event(9);}
static void __fastcall close(unsigned* self,void*){assert(self==owner);event(17);}
static void __fastcall initialise(unsigned* self,void*){assert(self==screen || self==cursor);event(self==cursor?21:22);}
static void __fastcall change(unsigned* self,void*,unsigned state){assert(self==screen && state==5);event(23);}
static bool __fastcall inventory(unsigned* self,void*){ assert(self==owner+0x130/4);++queries;return (sample&2)!=0; }
static int __fastcall type(unsigned* self,void*) {
    if(self==previous){event(8);return sample%11;}
    assert(self==owner+0x130/4);event(5);return 8;
}
int main()
{
    for(sample=0;sample<8192;++sample) {
        init(sample);queries=0;
        slots[32]=addr(close);slots[46]=addr(select);managerSlots[16]=addr(activate);
        owner[0x130/4]=addr(mapSlots);mapSlots[2]=addr(type);mapSlots[3]=addr(inventory);
        previous[0]=addr(previousSlots);previousSlots[2]=addr(type);
        cursor[0]=screen[0]=addr(viewSlots);viewSlots[43]=addr(initialise);viewSlots[48]=addr(change);
        unsigned n=(sample>>4)%13,capacity=n+((sample>>8)%4);
        unsigned* entries=capacity?static_cast<unsigned*>(malloc(capacity*4)):0;
        for(unsigned i=0;i<n;++i) entries[i]=i+sample;
        owner[3]=addr(entries);owner[4]=owner[3]+4*n;owner[5]=owner[3]+4*capacity;
        reinterpret_cast<CTCInventoryMap*>(owner)->CTCInventoryMap::OpenInventory();
        assert(queries==3);
        unsigned k=0;
        if(!(sample&2)) {
            unsigned prefix[]={3,2,6,7,8,9,10,5,6,11};
            assert(!memcmp(seq,prefix,sizeof prefix));k=10;
            assert(owner[0x244/4]==sample%11 && !owner[0x140/4] && owner[0x234/4]==0x78787801);
        } else assert(owner[0x244/4]==~0u && owner[0x140/4]==0x78787878 && owner[0x234/4]==0x78787878);
        assert(seq[k++]==12 && seq[k++]==13);
        entries=reinterpret_cast<unsigned*>(owner[3]);
        for(i=0;i<n;++i) assert(entries[i]==i+sample);
        if(!(sample&2)) {
            if(PSoundManager) assert(seq[k++]==16 && seq[k++]==64 && seq[k++]==128);
            assert(seq[k++]==1 && seq[k++]==4 && seq[k++]==15);
            if(sample&4) {
                for(unsigned j=18;j<=23;++j) assert(seq[k++]==j);
                assert(entries[n]==addr(cursor) && entries[n+1]==addr(screen));n+=2;
            } else assert(seq[k++]==17);
        }
        assert(calls==k && owner[4]==owner[3]+4*n && owner[4]<=owner[5]);
        free(entries);
    }
    puts("006116e0_TEST PASS 8192 menu paths, component growth and screen state cases");
    return 0;
}
