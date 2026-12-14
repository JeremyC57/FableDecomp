#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_TEST_ACCESS_FRONTEND_INPUT_PASS33
#define FABLE_RETAIL_PASS31_INPUT_EVENT_DATA_DFLT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_RUN
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_CINPUTEVENT_GETCHAR
#define FABLE_RETAIL_CINPUTMANAGER_EVENTSCANEND
#define FABLE_RETAIL_CINPUTMANAGER_CLEAREVENTS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_SETMOUSEMOVEMENT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_FRONTEND_JOYSTICK_PASS33
#define FABLE_RETAIL_FRONTEND_INPUT_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CInputManager.h"
#include "engine/CConsole.h"
#include "engine/CGameJoystickManager.h"
#include "engine/NUISystem_enums.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CNewFrontendGameComponent.h"

extern CInputManager* GPInputManager;
extern const float DELTA_NOTIONAL_ZERO;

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

static Image<CNewFrontendGameComponent> screen;
struct FrontendInputFixture {
    static void submit(){screen.get()->Input();}
};
static Image<CConsole> console;
static CGameJoystickManager joystick;
static CInputEvent queue[4];
static long updates,clears,starts,stops,resets,consoleKeys;
static float elapsed;
struct InputSource {
    virtual void unused0(){std::abort();}
    virtual void unused1(){std::abort();}
    virtual void Update(){++updates;}
    unsigned char fields[sizeof(CInputManager)-4];
};
static InputSource source;
#ifndef FABLE_TEST_EXTERNAL_INPUT_STORAGE
CInputManager* GPInputManager;
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
#endif
void CInputManager::ClearEvents(){++clears;}
template<> CConsole& __fastcall CTBaseSingleton<CConsole>::Get(){++consoleKeys;return *console.get();}
CGameJoystickManager& __fastcall CGameJoystickManager::Get(){return joystick;}
void CStopWatch::StartZero(){m_bIsRunning=true;++starts;}
void CStopWatch::Stop(){m_bIsRunning=false;++stops;}
void CStopWatch::Reset(){++resets;}
float CStopWatch::GetElapsedSeconds()const{return elapsed;}

#ifndef FABLE_TEST_NATIVE_INPUT
CInputEvent::CInputEvent(){}
CInputEvent::~CInputEvent(){}
EInputEventType CInputEvent::GetType() const{return Type;}
EInputKey CInputEvent::GetKey() const{return Data.Key;}
unsigned short CInputEvent::GetChar() const{return Data.Char;}
long CInputEvent::GetDeviceNumber() const{return DeviceNumber;}
long CInputEvent::GetJoystickButton() const{return Data.JoystickButton;}
C2DVector CInputEvent::GetJoystickPosition() const{return Data.JoystickPos;}
float CInputEvent::GetMouseWheelMovement() const{return Data.MouseMovement.Z;}
bool CConsole::ProcessInput(const CInputEvent&){return false;}
long CGameJoystickManager::GetMainPlayerJoystickDeviceNumber() const{return MainPlayerJoystickDeviceNumber;}
bool CGameJoystickManager::HasExplicitMainPlayerJoystickDeviceNumber() const{return MainPlayerJoystickDeviceNumberSet;}
bool CInputManager::EventScanStart(CInputEventScanInfo& s,CInputEvent& e) const{
    ++field<long>(&source,0x20);s.Started=true;s.Index=0;
    if(!field<long>(&source,0x1c))return false;
    std::memcpy(&e,queue,sizeof(e));return true;
}
bool CInputManager::EventScanNext(CInputEventScanInfo& s,CInputEvent& e) const{
    if(++s.Index>=field<long>(&source,0x1c))return false;
    std::memcpy(&e,queue+s.Index,sizeof(e));return true;
}
void CInputManager::EventScanEnd(CInputEventScanInfo& s) const{
    assert(s.Started);s.Started=false;
    --field<long>(&source,0x20);
}
#endif
static unsigned cases;
static void setup(int type){
    std::memset(screen.bytes,0,sizeof(screen.bytes));
    std::memset(queue,0,sizeof(queue));
    queue[0].Type=static_cast<EInputEventType>(type);
    queue[0].DeviceNumber=4;
    joystick.MainPlayerJoystickDeviceNumber=4;
    joystick.MainPlayerJoystickDeviceNumberSet=false;
    field<bool>(screen.bytes,0x28)=true;
    field<long>(screen.bytes,0x140)=-1;
    clears=updates=starts=stops=resets=consoleKeys=0;
    elapsed=0;testUi.clear();
}
static void submit(long count=1){
    GPInputManager=reinterpret_cast<CInputManager*>(&source);
    field<CInputEvent*>(&source,0x10)=queue;
    field<CInputEvent*>(&source,0x14)=queue+count;
    field<CInputEvent*>(&source,0x18)=queue+4;
    field<long>(&source,0x1c)=count;
    field<long>(&source,0x20)=0;
    FrontendInputFixture::submit();
    assert(!field<long>(&source,0x20));
    ++cases;
}
static void events(int a=-1,int b=-1,int c=-1){
    int expected[]={a,b,c};long n=0;
    while(n<3 && expected[n]!=-1){assert(testUi.events[n]==expected[n]);++n;}
    assert(testUi.count==n);
}
#ifdef FABLE_TEST_NATIVE_INPUT
int frontendCases()
#else
int main()
#endif
{
    setup(1);field<bool>(screen.bytes,0x138)=true;submit();
    assert(clears==1 && updates==0 && starts==0 && stops==0);events();
    setup(0);submit(0);assert(stops==1 && !clears && updates==1);
    for(int i=-2048;i<=2048;++i){
        setup(14);float z=float(i)*0.0001f;
        queue[0].Data.MouseMovement.Z=z;submit();
        events(i>1?36:(i< -1?37:-1));
    }
    const int codes[]={4,6,7,10,13,15,22,23,24,25,26,27};
    const int output[]={26,28,35,27,25,34,38,39,40,41,42,-1};
    for(int i=0;i<12;++i){
        setup(codes[i]);queue[0].Data.Char=0xcdef;
        queue[0].Data.MouseMovement=C3DVector(-8,16,3);submit();
        events(output[i]);
        if(codes[i]==13)assert(field<float>(&testUi,0xb0)==-8 && field<float>(&testUi,0xb4)==16);
        if(codes[i]==15)assert(testUi.key==0xcdef);
    }
    for(unsigned key=0;key<256;++key){
        setup(1);queue[0].Data.Key=static_cast<EInputKey>(key);submit();
        assert(consoleKeys==1 && testUi.key==long(key));
        switch(key){
        case 0x6f:events(33,2,20);break;
        case 0x70:events(33,3,21);break;
        case 0x6d:events(33,0);break;
        case 0x72:events(33,1);break;
        case 0x1e:events(33,4);break;
        case 0x30:events(33,5);break;
        case 0x15:events(33,22);break;
        default:events(33);break;
        }
    }
    for(int x=-4;x<=4;++x)for(int y=-4;y<=4;++y)for(int enabled=0;enabled<2;++enabled){
        setup(17);field<bool>(screen.bytes,0x28)=enabled!=0;
        queue[0].Data.JoystickPos=C2DVector(x/8.f,y/8.f);submit();
        if(!enabled)events();
        else if(x< -2)events(2,20);
        else if(x>2)events(3,21);
        else if(y< -2)events(0);
        else if(y>2)events(1);
        else events();
    }
    const int pad[]={-1,23,22,-1,4,5,-1,-1,-1,-1,-1,4,5,0,1,2,3,-1};
    for(int b=0;b<18;++b)for(int flags=0;flags<8;++flags){
        setup(19);queue[0].Data.JoystickButton=static_cast<unsigned char>(b);
        field<bool>(screen.bytes,0x28)=(flags&1)!=0;
        joystick.MainPlayerJoystickDeviceNumberSet=(flags&2)!=0;
        joystick.MainPlayerJoystickDeviceNumber=(flags&4)?4:6;
        submit();bool accepted=(flags&1) && (!(flags&2) || (flags&4));
        assert(field<long>(screen.bytes,0x140)==(accepted?4:-1));
        int e=accepted?pad[b]:-1;
        events(e,e==2?20:(e==3?21:-1));
        if(accepted && b>=13 && b<=16){
            assert(field<unsigned long>(screen.bytes,0xfc)==(16u<<(b-13)));
            queue[0].Type=static_cast<EInputEventType>(21);testUi.clear();submit();
            assert(!field<unsigned long>(screen.bytes,0xfc));events();
        }
    }
    for(int i=0;i<4;++i){
        setup(21);field<unsigned long>(screen.bytes,0xfc)=0x1000u<<i;submit();events(8+i);
    }
    setup(1);queue[0].Data.Key=static_cast<EInputKey>(0x1e);submit();
    assert(starts==1 && resets==1 && field<float>(screen.bytes,0xf8)==0.333f);
    elapsed=0.1f;testUi.clear();submit();events(33);assert(starts==1 && resets==2);
    elapsed=0.333f;testUi.clear();submit();events(33,4);
    assert(starts==2 && field<float>(screen.bytes,0xf8)==0.085f);
    setup(19);queue[0].Data.JoystickButton=12;
    queue[1].Type=static_cast<EInputEventType>(19);queue[1].Data.JoystickButton=11;
    submit(2);events(4);
    std::printf("0042e3ee_TEST PASS %u queued input, pointer, stick, button, device and repeat cases\n",cases);
    return 0;
}
