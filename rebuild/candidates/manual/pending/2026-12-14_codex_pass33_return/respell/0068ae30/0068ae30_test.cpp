#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_INPUTPROCESS_GETMOUSEMOVEMENT
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_SETMOUSEMOVEMENT
#define FABLE_RETAIL_CMANAGER_SCROLLMENU
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_INPUT_PAN_MAP_PASS33
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCINVENTORYMAP_STATGETINTERFACETYPE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/NUISystem_enums.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CInputProcessInventoryMapScreen.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameEvent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryMap.h"

float __cdecl floor(float value);

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get(){return reinterpret_cast<T*>(bytes);}
};
template<class T> static T& field(void* p,unsigned off){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+off);}
struct TestUi {
    virtual void SetEvent(NUISystem::EEvent v){assert(count<16);events[count++]=v;}
    virtual void unused1(){std::abort();}
    virtual void unused2(){std::abort();}
    virtual void unused3(){std::abort();}
    virtual void unused4(){std::abort();}
    virtual void unused5(){std::abort();}
    virtual void unused6(){std::abort();}
    virtual void unused7(){std::abort();}
    virtual void unused8(){std::abort();}
    virtual void unused9(){std::abort();}
    virtual void unused10(){std::abort();}
    virtual void unused11(){std::abort();}
    virtual void SetKeyPressed(unsigned short k){key=k;}
    virtual void unused13(){std::abort();}
    virtual void unused14(){std::abort();}
    virtual void unused15(){std::abort();}
    virtual void unused16(){std::abort();}
    virtual void unused17(){std::abort();}
    virtual void unused18(){std::abort();}
    virtual void unused19(){std::abort();}
    virtual void unused20(){std::abort();}
    virtual void unused21(){std::abort();}
    virtual void unused22(){std::abort();}
    virtual void unused23(){std::abort();}
    virtual void unused24(){std::abort();}
    virtual void unused25(){std::abort();}
    virtual void unused26(){std::abort();}
    virtual void unused27(){std::abort();}
    virtual void unused28(){std::abort();}
    virtual void unused29(){std::abort();}
    virtual void unused30(){std::abort();}
    virtual void unused31(){std::abort();}
    virtual void unused32(){std::abort();}
    virtual void unused33(){std::abort();}
    virtual void unused34(){std::abort();}
    virtual void unused35(){std::abort();}
    virtual void unused36(){std::abort();}
    virtual void unused37(){std::abort();}
    virtual void SetRightStickForce(C2DVector& v){zoom=v;++zooms;}
    unsigned char fields[sizeof(NUISystem::CManager)-4];
    C2DVector zoom;
    long zooms,events[16],count,key,scroll,scrolls;
    void clear(){
        std::memset(fields,0,sizeof(fields));
        count=zooms=scroll=scrolls=0;
        key=-1;
    }
};
#ifdef FABLE_TEST_EXTERNAL_UI
extern TestUi testUi;
#else
TestUi testUi;
NUISystem::CManager* __fastcall NUISystem::CManager::GetInstance()
{
    return reinterpret_cast<NUISystem::CManager*>(&testUi);
}
#endif

static Image<CMainGameComponent> component;
static Image<CInputProcessInventoryMapScreen> processor;
static Image<CTCInventoryMap> inventory;
static Image<CPlayer> player;
static Image<CPlayerManager> players;
static Image<CThingPlayerCreature> hero;
static Image<CInputEvent> event;
static Image<CProcessedInput> result;
CMainGameComponent* CMainGameComponent::PMainGameComponent=component.get();
static unsigned mode,action,performed,closed,panned;
static float dx,dy;
static long playerIndex;
bool CInputProcessGameBase::IsEventButtonPressed(const CInputEvent& e) const{assert(&e==event.get());return mode==1;}
bool CInputProcessGameBase::IsEventButtonReleased(const CInputEvent& e) const{assert(&e==event.get());return mode==2;}
bool CInputProcessGameBase::IsEventButtonHeld(const CInputEvent& e) const{assert(&e==event.get());return mode==3;}
bool CInputProcessGameBase::IsEventGameAction(EGameAction a,const CInputEvent& e) const{
    assert(&e==event.get());return unsigned(a)==action;
}
void CTCInventoryMap::PanMap(C2DVector v){
    assert(this==inventory.get());dx=v.X;dy=v.Y;++panned;
}
long CPlayerManager::GetMainPlayerNumber()const{assert(this==players.get());return playerIndex;}
CThingPlayerCreature* CPlayer::GetPControlledCreature()const{assert(this==player.get());return hero.get();}
void CMainGameComponent::AddGameEvent(const CGameEvent& e){
    assert(this==component.get() && e.Type==27 && e.Player==playerIndex);
    assert(e.EndPos==0 && e.Valid && !e.Replacement);++closed;
}
void NUISystem::CManager::ScrollMenu(long amount){testUi.scroll=amount;++testUi.scrolls;}
void CProcessedInput::SetAsPerformedEvent(){assert(this==result.get());++performed;}
#ifndef FABLE_TEST_NATIVE_INPUT
float CInputEvent::GetMouseWheelMovement()const{
    float value;std::memcpy(&value,Data.Raw+0x14,sizeof(value));return value;
}
#endif
static long expectedEvent(){
    static const long press[][2]={{25,26},{76,5},{88,6},{89,7},{37,0},{38,1},{39,5},{40,4}};
    static const long released[][2]={{25,28},{76,29}};
    static const long held[][2]={{25,31},{76,32},{88,6},{89,7},{102,13},{103,12}};
    const long (*p)[2]=mode==1?press:(mode==2?released:held);
    if(mode==0)return action==71?25:-1;
    unsigned n=mode==1?8:(mode==2?2:6);
    for(unsigned i=0;i<n;++i)if(unsigned(p[i][0])==action)return p[i][1];
    return -1;
}
#ifdef FABLE_TEST_NATIVE_INPUT
int mapCases()
#else
int main()
#endif
{
    typedef std::pair<ETCInterfaceType,CTCBase*> Entry;
    Entry entries[3];
    entries[0].first=static_cast<ETCInterfaceType>(1);
    entries[1].first=TCI_INVENTORY_MAP;
    entries[1].second=reinterpret_cast<CTCBase*>(inventory.get());
    entries[2].first=static_cast<ETCInterfaceType>(60);
    field<Entry*>(hero.bytes,0x44)=entries;
    field<Entry*>(hero.bytes,0x48)=field<Entry*>(hero.bytes,0x4c)=entries+3;
    field<CPlayer*>(processor.bytes,0x18)=player.get();
    field<CPlayerManager*>(component.bytes,0x1c)=players.get();
    unsigned cases=0;
    for(unsigned active=0;active<2;++active)for(mode=0;mode<4;++mode)
    for(action=0;action<128;++action)for(int i=-8;i<=8;++i){
        field<unsigned long>(hero.bytes,0x20)=active?1ul<<27:0;
        playerIndex=i;
        float x=float(7*i),y=float(-11*i),wheel=float(60*i);
        field<float>(event.bytes,0x0c)=x;field<float>(event.bytes,0x10)=y;field<float>(event.bytes,0x14)=wheel;
        testUi.clear();performed=panned=closed=0;
        processor.get()->CInputProcessInventoryMapScreen::ProcessInput(*event.get(),*result.get());
        bool close=mode==2 && action==72;
        bool pan=mode==3 && action>=104 && action<=107;
        bool zoom=mode==3 && (action==102 || action==103);
        bool scroll=mode==0 && action==101;
        int e=expectedEvent();
        assert(closed==unsigned(close) && performed==unsigned(close || pan || scroll || e>=0));
        assert(testUi.count==(e>=0?1:0) && (e<0 || testUi.events[0]==e));
        assert(testUi.zooms==int(zoom));
        if(zoom)assert(testUi.zoom.X==(action==103?1.f:-1.f) && testUi.zoom.Y==testUi.zoom.X);
        assert(panned==unsigned(active && pan));
        if(panned){
            assert(dx==(action==104?-1.f:(action==105?1.f:0.f)));
            assert(dy==(action==107?-1.f:(action==106?1.f:0.f)));
        }
        assert(testUi.scrolls==int(scroll));
        if(scroll){
            // The released calculation passes a binary32 product to floor.
            float ticks=wheel*(1.f/120.f);
            long truncated=static_cast<long>(ticks);
            long expected=truncated>ticks?truncated-1:truncated;
            assert(testUi.scroll==expected);
        }
        if(mode==0 && action==71)assert(field<float>(&testUi,0xb0)==x && field<float>(&testUi,0xb4)==y);
        ++cases;
    }
    std::printf("0068ae30_TEST PASS %u input routes, close requests, map state, zoom, wheel and untouched cases\n",cases);
    return 0;
}
