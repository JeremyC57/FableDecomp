#ifdef FABLE_TEST_WITH_INPUT_ALL_SLOTS
#define FABLE_TEST_WITH_INPUT_EVENT_OWNERS
#endif
#ifdef FABLE_TEST_WITH_INPUT_SERVICES
#define FABLE_TEST_WITH_INPUT_EVENT_OWNERS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RESETASSIGNEDINPUTS
#endif
#ifndef FABLE_SCHEME_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CEnginePrimitivePrepareInfo;
#include "fable_assert.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CControlsDef.h"
#include "engine/CUserProfileManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGlobalDef.h"
#include "engine/CInputTypeKeyboardKeyEvent.h"
#include "engine/CInputTypeMouseButtonEvent.h"
#include "engine/CInputTypeMouseMovementEvent.h"
#include "engine/CInputTypeMouseWheelMovementEvent.h"
#include "engine/CInputTypeMouseWheelMovementUpEvent.h"
#include "engine/CInputTypeMouseWheelMovementDownEvent.h"
#include "engine/CInputTypeXboxPadButtonEvent.h"
#include "engine/CInputTypeXboxPadLeftStickEvent.h"
#include "engine/CInputTypeXboxPadRightStickEvent.h"

#include <assert.h>
#include <excpt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Memory {unsigned long words[640];};
struct RawRef {const CInputTypeBase* data;void* info;};
struct RawEntry {EGameAction action;RawRef ref;};
template<class T> struct Bounds {T* first;T* last;T* limit;};
template<class T> static T& at(void* o,unsigned offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(o)+offset);}
static Memory player,component,manager,profile,globalDef,controlsDef;
static CActionInputControl defaultInput[14],userInput[14];static Bounds<CActionInputControl> chosen;
static bool definitionPresent=true;
static unsigned config,runCount,queries,profileReads,managerReads,deleted,priorAllocated,sortCalls;
static void verify(bool ok,unsigned line){if(!ok){printf("case %u config %u line %u\n",runCount,config,line);exit(1);}}
#define CHECK(x) verify((x),__LINE__)
#ifdef FABLE_TEST_WITH_INPUT_EVENT_OWNERS
#define INPUT_KIND_FIXTURE(Class,Kind)
#define INPUT_METHOD_FIXTURE
#else
#define INPUT_KIND_FIXTURE(Class,Kind) inline NControlSystem::EInputType Class::GetType()const{return NControlSystem::Kind;}
#define INPUT_METHOD_FIXTURE inline
#endif
#ifndef FABLE_TEST_WITH_INPUT_ALL_SLOTS
#define EVENT_FIXTURE(Class,Kind) \
INPUT_KIND_FIXTURE(Class,Kind) \
INPUT_METHOD_FIXTURE bool Class::operator==(const CInputTypeBase& x)const{return this==&x;} \
INPUT_METHOD_FIXTURE bool Class::IsEventOfThisType(const CInputEvent&)const{abort();return false;} \
INPUT_METHOD_FIXTURE C2DVector Class::GetControlDirection(const CInputEvent&)const{abort();return C2DVector(0,0);} \
INPUT_METHOD_FIXTURE bool Class::IsEventOfThisTypeInQueue(EInputButtonEventType,long,float&)const{abort();return false;} \
INPUT_METHOD_FIXTURE bool Class::IsInputTypeWithButton(EXboxControllerButton)const{abort();return false;} \
INPUT_METHOD_FIXTURE bool Class::IsInputTypeWithMouseButton(EMouseButtonControl)const{abort();return false;}
EVENT_FIXTURE(CInputTypeKeyboardKeyEvent,INPUT_TYPE_KEYBOARD_KEY)
EVENT_FIXTURE(CInputTypeMouseButtonEvent,INPUT_TYPE_MOUSE_BUTTON)
EVENT_FIXTURE(CInputTypeXboxPadButtonEvent,INPUT_TYPE_XBOX_PAD_BUTTON)
EVENT_FIXTURE(CInputTypeXboxPadLeftStickEvent,INPUT_TYPE_XBOX_PAD_LEFT_STICK)
EVENT_FIXTURE(CInputTypeXboxPadRightStickEvent,INPUT_TYPE_XBOX_PAD_RIGHT_STICK)
EVENT_FIXTURE(CInputTypeMouseMovementEvent,INPUT_TYPE_MOUSE_MOVEMENT)
EVENT_FIXTURE(CInputTypeMouseWheelMovementEvent,INPUT_TYPE_MOUSE_WHEEL_MOVEMENT)
EVENT_FIXTURE(CInputTypeMouseWheelMovementUpEvent,INPUT_TYPE_MOUSE_WHEEL_MOVEMENT_UP)
EVENT_FIXTURE(CInputTypeMouseWheelMovementDownEvent,INPUT_TYPE_MOUSE_WHEEL_MOVEMENT_DOWN)
#endif
#ifndef FABLE_TEST_WITH_INPUT_EVENT_OWNERS
inline CInputTypeMouseButtonEvent::CInputTypeMouseButtonEvent(EMouseButtonControl b,const C2DVector& xy):Button(b),ControlDirection(xy){}
template<class T>static void verifyInputClass(const T& model,NControlSystem::EInputType type){
    T copy(model);const CInputTypeBase& event=copy;CHECK(event.GetType()==type && (event==copy));
}
static void verifyEventFixtures(){
    C2DVector direction(1,-2);
    verifyInputClass(CInputTypeKeyboardKeyEvent(static_cast<EInputKey>(0),direction),NControlSystem::INPUT_TYPE_KEYBOARD_KEY);
    verifyInputClass(CInputTypeMouseButtonEvent(static_cast<EMouseButtonControl>(0),direction),NControlSystem::INPUT_TYPE_MOUSE_BUTTON);
    verifyInputClass(CInputTypeXboxPadButtonEvent(static_cast<EXboxControllerButton>(0)),NControlSystem::INPUT_TYPE_XBOX_PAD_BUTTON);
    verifyInputClass(CInputTypeXboxPadLeftStickEvent(),NControlSystem::INPUT_TYPE_XBOX_PAD_LEFT_STICK);
    verifyInputClass(CInputTypeXboxPadRightStickEvent(),NControlSystem::INPUT_TYPE_XBOX_PAD_RIGHT_STICK);
    verifyInputClass(CInputTypeMouseMovementEvent(),NControlSystem::INPUT_TYPE_MOUSE_MOVEMENT);
    verifyInputClass(CInputTypeMouseWheelMovementEvent(),NControlSystem::INPUT_TYPE_MOUSE_WHEEL_MOVEMENT);
    verifyInputClass(CInputTypeMouseWheelMovementUpEvent(),NControlSystem::INPUT_TYPE_MOUSE_WHEEL_MOVEMENT_UP);
    verifyInputClass(CInputTypeMouseWheelMovementDownEvent(),NControlSystem::INPUT_TYPE_MOUSE_WHEEL_MOVEMENT_DOWN);
}
#endif
#if !defined(FABLE_TEST_WITH_INPUT_EVENT_OWNERS) && !defined(FABLE_TEST_WITH_INPUT_SERVICES)
#define INPUT_SERVICE_FIXTURE inline
#else
#define INPUT_SERVICE_FIXTURE
#endif
#ifdef FABLE_TEST_WITH_INPUT_NATIVE_MANAGERS
static void* watchedInputs[64];
static void observeInput(void* p){
    for(unsigned i=0;i<64;++i)if(watchedInputs[i]==p)return;
    for(unsigned i=0;i<64;++i)if(!watchedInputs[i]){watchedInputs[i]=p;return;}
    abort();
}
void operator delete(void* p){
    for(unsigned i=0;p && i<64;++i)if(watchedInputs[i]==p){++deleted;watchedInputs[i]=0;break;}
    free(p);
}
void attachInputManagers(void*,void*);
struct DefinitionEntry {void* metadata[3];void* definition;};
static DefinitionEntry activeDefinition;
static DefinitionEntry* activeIndices[4]={&activeDefinition,&activeDefinition,&activeDefinition,&activeDefinition};
void recordInputDefinition(const void* from,unsigned long id){
    CHECK(from==&manager && id>0 && id<4);++queries;activeDefinition.definition=definitionPresent?&controlsDef:0;
}
#else
template<> INPUT_SERVICE_FIXTURE void FABLE_FASTCALL CCountedPointer<const CInputTypeBase>::DeleteData(void* p){CHECK(p!=0);++deleted;delete static_cast<const CInputTypeBase*>(p);}
#endif
typedef std::pair<EGameAction,CCountedPointer<const CInputTypeBase> > ActionEntry;
typedef CKeyPairCompareLess<EGameAction,CCountedPointer<const CInputTypeBase> > ActionOrder;
#ifndef FABLE_TEST_WITH_INPUT_SERVICES
template<> INPUT_SERVICE_FIXTURE void FABLE_FASTCALL std::sort<ActionEntry*,ActionOrder>(ActionEntry* first,ActionEntry* last,ActionOrder order){
    ++sortCalls;for(ActionEntry* a=first;a!=last;++a)for(ActionEntry* b=a;b!=first&&order(*b,b[-1]);--b){ActionEntry temp(b[-1]);b[-1]=*b;*b=temp;}
}
#endif
#ifndef FABLE_TEST_WITH_INPUT_NATIVE_MANAGERS
INPUT_SERVICE_FIXTURE CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get(){return *reinterpret_cast<CGameDefinitionManager*>(&manager);}
INPUT_SERVICE_FIXTURE const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager() const{CHECK(this==reinterpret_cast<const CMainGameComponent*>(&component));++managerReads;return *reinterpret_cast<CGameDefinitionManager*>(&manager);}
INPUT_SERVICE_FIXTURE CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long ix) const{CHECK(this==reinterpret_cast<CDefinitionManager*>(&manager)&&ix>0);++queries;CDefPointer<const CDefClassBase> result;if(definitionPresent){++at<unsigned>(&controlsDef,4);at<void*>(&result,0)=&controlsDef;}return result;}
#endif
#ifndef FABLE_TEST_WITH_INPUT_SERVICES
INPUT_SERVICE_FIXTURE CUserProfileManager& FABLE_FASTCALL CUserProfileManager::Get(){return *reinterpret_cast<CUserProfileManager*>(&profile);}
INPUT_SERVICE_FIXTURE const std::vector<CActionInputControl>& CUserProfileManager::GetAssignedInputsPassive(){CHECK(this==reinterpret_cast<CUserProfileManager*>(&profile));++profileReads;return *reinterpret_cast<std::vector<CActionInputControl>*>(&chosen);}
#else
#ifndef FABLE_TEST_WITH_INPUT_NATIVE_MANAGERS
INPUT_SERVICE_FIXTURE CUserProfileManager& FABLE_FASTCALL CUserProfileManager::Get(){++profileReads;return *reinterpret_cast<CUserProfileManager*>(&profile);}
#endif
void CUserProfileManager::ResetAssignedInputs(){CHECK(this==reinterpret_cast<CUserProfileManager*>(&profile) && chosen.first==chosen.last);}
static void setNativeProfileRange(){at<Bounds<CActionInputControl> >(&profile,0x54)=chosen;}
#endif
#ifndef FABLE_TEST_WITH_INPUT_EVENT_OWNERS
static void checkStandaloneServices() {
    CHECK(&CGameDefinitionManager::Get()==reinterpret_cast<CGameDefinitionManager*>(&manager));
    const CGameDefinitionManager& m=reinterpret_cast<CMainGameComponent*>(&component)->PeekDefinitionManager();
    CHECK(&m==reinterpret_cast<CGameDefinitionManager*>(&manager));
    definitionPresent=false;
    CDefPointer<const CDefClassBase> result=m.GetPDefFromGlobalIndex(1);
    CHECK(at<void*>(&result,0)==0);
    definitionPresent=true;
    CHECK(&CUserProfileManager::Get().GetAssignedInputsPassive()==reinterpret_cast<std::vector<CActionInputControl>*>(&chosen));
    ActionEntry empty[1];
    std::sort(empty,empty,ActionOrder());
    CCountedPointer<const CInputTypeBase>::DeleteData(new CInputTypeMouseMovementEvent);
}
#endif
static unsigned expectedType(const CActionInputControl& v){
    switch(v.ControllerType){case CONTROLLER_KEYBOARD:return 0;case CONTROLLER_XBOX_PAD: return v.XboxButton==XBOX_PAD_LEFT_ANALOGUE_STICK?3:v.XboxButton==XBOX_PAD_RIGHT_ANALOGUE_STICK?4:2;
    case CONTROLLER_MOUSE: if(v.MouseButton==MOUSE_MOVEMENT)return 5;if(v.MouseButton==MOUSE_WHEEL_MOVEMENT)return 6;if(v.MouseButton==MOUSE_WHEEL_MOVEMENT_UP)return 7;if(v.MouseButton==MOUSE_WHEEL_MOVEMENT_DOWN)return 8;return 1;default:return 99;}
}
static unsigned target(const CActionInputControl& v){return v.GameAction==GAME_ACTION_ASSIGNABLE_SPECIAL_MOVE?0:v.GameAction==GAME_ACTION_QUICK_ACCESS_ITEM?1:v.GameAction==GAME_ACTION_CONTEXT_SENSITIVE_ITEM?2:3;}
static void configure(CActionInputControl& x,unsigned kind,unsigned destination,unsigned i){
    const EGameAction actions[]={GAME_ACTION_ASSIGNABLE_SPECIAL_MOVE,GAME_ACTION_QUICK_ACCESS_ITEM,GAME_ACTION_CONTEXT_SENSITIVE_ITEM,static_cast<EGameAction>(40+i),GAME_ACTION_NULL};x.GameAction=actions[destination];
    x.ControllerType=kind==0?CONTROLLER_KEYBOARD:(kind>=2&&kind<=4)?CONTROLLER_XBOX_PAD:kind==9?static_cast<EControllerType>(0):CONTROLLER_MOUSE;
    x.KeyboardKey=static_cast<EInputKey>(3+i);x.XboxButton=kind==3?XBOX_PAD_LEFT_ANALOGUE_STICK:kind==4?XBOX_PAD_RIGHT_ANALOGUE_STICK:static_cast<EXboxControllerButton>(3);
    x.MouseButton=kind==5?MOUSE_MOVEMENT:kind==6?MOUSE_WHEEL_MOVEMENT:kind==7?MOUSE_WHEEL_MOVEMENT_UP:kind==8?MOUSE_WHEEL_MOVEMENT_DOWN:static_cast<EMouseButtonControl>(1);
    x.ControlDirection=C2DVector(float(i+1),float(-int(i+1)));
}
#ifdef FABLE_TEST_WITH_INPUT_ALL_SLOTS
static unsigned slotCalls[9];
static void exerciseNativeSlots(const CInputTypeBase& input,unsigned kind) {
    long rawEvent[13]={0};
    rawEvent[10]=127;
    const CInputEvent& event=*reinterpret_cast<const CInputEvent*>(rawEvent);
    CHECK(input==input);
    CHECK(!input.IsEventOfThisType(event));
    C2DVector direction=input.GetControlDirection(event);
    CHECK(direction.X>=-1024 && direction.X<=1024 && direction.Y>=-1024 && direction.Y<=1024);
    float value=-13;
    CHECK(!input.IsEventOfThisTypeInQueue(static_cast<EInputButtonEventType>(1),0,value));
    CHECK(!input.IsInputTypeWithButton(static_cast<EXboxControllerButton>(-1)));
    CHECK(!input.IsInputTypeWithMouseButton(static_cast<EMouseButtonControl>(-1)));
    ++slotCalls[kind];
}
#endif
static void inspect(const RawRef& p,const CActionInputControl& item){CHECK(p.data&&p.info);const unsigned kind=expectedType(item);CHECK(unsigned(p.data->GetType())==kind);
#ifdef FABLE_TEST_WITH_INPUT_ALL_SLOTS
    exerciseNativeSlots(*p.data,kind);
#ifdef FABLE_TEST_WITH_INPUT_NATIVE_MANAGERS
    observeInput(const_cast<CInputTypeBase*>(p.data));
#endif
#endif

    if(kind==0||kind==1||kind==2){void* obj=const_cast<CInputTypeBase*>(p.data);CHECK(at<long>(obj,4)==(kind==0?long(item.KeyboardKey):kind==1?long(item.MouseButton):long(item.XboxButton)));
        if(kind!=2){CHECK(at<float>(obj,8)==item.ControlDirection.X&&at<float>(obj,12)==item.ControlDirection.Y);}}
}
static void run(unsigned value,long ix){config=value;unsigned defaults=(value>>5)%14,overrides=(value&1)?(value>>9)%14:0;
    definitionPresent=(value&32)!=0 || !overrides;at<void*>(&manager,0xd0)=(value&16)?&globalDef:0;
    for(unsigned i=0;i<14;++i){configure(defaultInput[i],(value+i)%10,(value/6+i)%5,i);configure(userInput[i],(value/4+i+2)%10,(value/17+i)%5,i);}
    Bounds<CActionInputControl>& defaultsVector=at<Bounds<CActionInputControl> >(&controlsDef,offsetof(CControlsDef,Controls));defaultsVector.first=defaultInput;defaultsVector.last=defaultInput+defaults;defaultsVector.limit=defaultInput+14;
    chosen.first=userInput;chosen.last=userInput+overrides;chosen.limit=userInput+14;
    at<long>(&globalDef,offsetof(CGlobalDef,ControlSchemePC))=(value&8)?ix:ix+1;
#ifdef FABLE_TEST_WITH_INPUT_SERVICES
    setNativeProfileRange();
#endif
    queries=profileReads=managerReads=deleted=sortCalls=0;long before=at<long>(&player,0x7a4);
    reinterpret_cast<CGamePlayerInterface*>(&player)->SetControlScheme(ix);++runCount;
    if(ix<=0){CHECK(at<long>(&player,0x7a4)==before&&!queries&&!profileReads&&!managerReads&&!deleted&&!sortCalls);return;}
    #ifdef FABLE_TEST_WITH_INPUT_NATIVE_MANAGERS
    CHECK(&CGameDefinitionManager::Get()==reinterpret_cast<CGameDefinitionManager*>(&manager));
    CHECK(&CUserProfileManager::Get()==reinterpret_cast<CUserProfileManager*>(&profile));
#else
    CHECK(profileReads==1&&managerReads==1);
#endif
    CHECK(queries==1&&at<long>(&player,0x7a4)==ix&&at<void*>(&player,0x7a0)==(definitionPresent?&controlsDef:0));
    CHECK(deleted==priorAllocated);const CActionInputControl* items=overrides?userInput:defaultInput;unsigned count=overrides?overrides:defaults,expectedCounts[4]={0,0,0,0};
    for(unsigned j=0;j<count;++j){const CActionInputControl& v=items[j];if(v.GameAction==GAME_ACTION_NULL||expectedType(v)>8)continue;unsigned to=target(v);if(to<3){Bounds<RawRef>& b=at<Bounds<RawRef> >(&player,0x7b8+to*12);inspect(b.first[expectedCounts[to]],v);}++expectedCounts[to];}
    priorAllocated=0;for(unsigned dest=0;dest<4;++dest){priorAllocated+=expectedCounts[dest];if(dest<3){Bounds<RawRef>& b=at<Bounds<RawRef> >(&player,0x7b8+dest*12);CHECK(unsigned(b.last-b.first)==expectedCounts[dest]);}}
    Bounds<RawEntry>& controls=at<Bounds<RawEntry> >(&player,0x7a8);CHECK(unsigned(controls.last-controls.first)==expectedCounts[3]);for(RawEntry* e=controls.first;e!=controls.last;++e){if(e!=controls.first)CHECK(e[-1].action<e->action);bool found=false;for(unsigned j=0;j<count;++j)if(items[j].GameAction==e->action){inspect(e->ref,items[j]);found=true;break;}CHECK(found);}
    CHECK(at<unsigned>(&controlsDef,4)==17u+unsigned(definitionPresent)&&at<unsigned>(&globalDef,4)==17);
}
struct NativeFault {unsigned code,flags;void* nested;void* instruction;unsigned count;unsigned parameters[15];};
struct ExceptionInfo {NativeFault* record;void* context;};
static bool expectedRead(const ExceptionInfo* info){const NativeFault& f=*info->record;return f.code==0xc0000005u&&f.count>=2&&f.parameters[0]==0 && (f.parameters[1]==0x3c||f.parameters[1]==0x40);}
static bool missing(){__try {reinterpret_cast<CGamePlayerInterface*>(&player)->SetControlScheme(1);return false;}__except(expectedRead(reinterpret_cast<const ExceptionInfo*>(GetExceptionInformation()))){return true;}}
int main(int argc,char**){
#ifndef FABLE_TEST_WITH_INPUT_EVENT_OWNERS
    verifyEventFixtures();checkStandaloneServices();
#endif
#ifdef FABLE_TEST_WITH_INPUT_NATIVE_MANAGERS
    attachInputManagers(&manager,&profile);at<void*>(&manager,0xa4)=activeIndices;
#endif
    at<void*>(&player,0x6f8)=&component;at<void*>(&manager,0xd0)=&globalDef;at<unsigned>(&controlsDef,4)=at<unsigned>(&globalDef,4)=17;
    if(argc>1){at<void*>(&manager,0xd0)=0;definitionPresent=false;for(unsigned i=0;i<256;++i){chosen.first=chosen.last=userInput+i%14; 
#ifdef FABLE_TEST_WITH_INPUT_SERVICES
  setNativeProfileRange();
#endif
  CHECK(missing());}
        puts("256 missing control definitions without profile overrides raised the original null-vector read\n00446ef0_TEST PASS");return 0;}
    unsigned prng=721;for(unsigned i=0;i<8192;++i){prng=1664525u*prng+1013904223u;run(prng,i%17==0?-1:i%17==1?0:long(1+i%3));}
    run(0,1);CHECK(!priorAllocated);
#ifdef FABLE_TEST_WITH_INPUT_ALL_SLOTS
    unsigned totalCalls=0;for(unsigned k=0;k<9;++k){CHECK(slotCalls[k]>0);totalCalls+=slotCalls[k];}
    printf("%u live event objects exercised through all seven native methods\n",totalCalls);
#endif
    printf("%u native input-scheme replacements, control dispatch, counted lifetime and sorted-map cases\n00446ef0_TEST PASS\n",runCount);return 0;
}

#else
// Model fixture for every switch arm and destination in SetControlScheme.
#include <cstdio>
#include <cstdlib>
#include <vector>
namespace SchemeTest {
void check(bool ok) { if (!ok) std::abort(); }
#define FABLE_RETAIL_ASSERT(x) ((void)0)
#include "engine/EGameAction.h"
enum {CONTROLLER_NONE,CONTROLLER_XBOX_PAD,CONTROLLER_KEYBOARD,CONTROLLER_MOUSE};
enum {MOUSE_MOVEMENT=4,MOUSE_WHEEL_MOVEMENT,MOUSE_WHEEL_MOVEMENT_UP,MOUSE_WHEEL_MOVEMENT_DOWN};
enum {XBOX_PAD_LEFT_ANALOGUE_STICK=17,XBOX_PAD_RIGHT_ANALOGUE_STICK};
struct CInputTypeBase {
    int type,arg,direction;
    CInputTypeBase(int t,int a=0,int d=0):type(t),arg(a),direction(d){}
};
struct CInputTypeKeyboardKeyEvent:CInputTypeBase {CInputTypeKeyboardKeyEvent(int a,int d):CInputTypeBase(1,a,d){}};
struct CInputTypeMouseButtonEvent:CInputTypeBase {CInputTypeMouseButtonEvent(int a,int d):CInputTypeBase(6,a,d){}};
struct CInputTypeXboxPadButtonEvent:CInputTypeBase {CInputTypeXboxPadButtonEvent(int a):CInputTypeBase(9,a){}};
struct CInputTypeMouseMovementEvent:CInputTypeBase {CInputTypeMouseMovementEvent():CInputTypeBase(2){}};
struct CInputTypeMouseWheelMovementEvent:CInputTypeBase {CInputTypeMouseWheelMovementEvent():CInputTypeBase(3){}};
struct CInputTypeMouseWheelMovementUpEvent:CInputTypeBase {CInputTypeMouseWheelMovementUpEvent():CInputTypeBase(4){}};
struct CInputTypeMouseWheelMovementDownEvent:CInputTypeBase {CInputTypeMouseWheelMovementDownEvent():CInputTypeBase(5){}};
struct CInputTypeXboxPadLeftStickEvent:CInputTypeBase {CInputTypeXboxPadLeftStickEvent():CInputTypeBase(7){}};
struct CInputTypeXboxPadRightStickEvent:CInputTypeBase {CInputTypeXboxPadRightStickEvent():CInputTypeBase(8){}};
template<class T> struct CCountedPointer {
    bool empty; CInputTypeBase data;
    CCountedPointer():empty(true),data(0){}
    void Reset(T* p) {data=*p;empty=false;::operator delete(const_cast<CInputTypeBase*>(p));}
    bool IsNull()const{return empty;}
};
template<class T> struct CDefPointer {
    const T* object; CDefPointer(const T* p=0):object(p){} const T* operator->()const{return object;}
};
struct CActionInputControl {int GameAction,ControllerType,KeyboardKey,MouseButton,XboxButton,ControlDirection;};
struct CControlsDef {std::vector<CActionInputControl> Controls;}; struct CGlobalDef {long ControlSchemePC;};
CControlsDef defs;CGlobalDef globals;unsigned requests;
struct CDefinitionManager {
    bool GetDef(long i,CDefPointer<const CControlsDef>* v)const{++requests;v->object=&defs;return i==1;}
    CDefPointer<const CGlobalDef> GetPGlobalDef()const{return &globals;}
};
struct CGameDefinitionManager:CDefinitionManager{static CGameDefinitionManager& Get(){static CGameDefinitionManager x;return x;}};
struct CUserProfileManager {
    std::vector<CActionInputControl> inputs;
    static CUserProfileManager& Get(){static CUserProfileManager x;return x;}
    const std::vector<CActionInputControl>& GetAssignedInputsPassive()const{return inputs;}
};
typedef CCountedPointer<const CInputTypeBase> Event;
struct ButtonMap:std::vector<Event>{
    int action;bool updated;
    void Insert(int a,const Event& e){action=a;push_back(e);}
    void Update(){updated=true;}
};
struct ComponentType{const CDefinitionManager& PeekDefinitionManager()const{return CGameDefinitionManager::Get();}};
struct CGamePlayerInterface {
    std::vector<Event> AssignableSpecialMoveButtons,QuickAccessItemButtons,ContextSensitiveItemButtons;
    ButtonMap Controls;CDefPointer<const CControlsDef> PControlsDef;long ControlsDefIndex;ComponentType Component;
    void SetControlScheme(long);
};
#define FABLE_MODEL_00446EF0
#include "00446ef0.cpp"
void run(int index,int action,int controller,int key,int user){
    CGamePlayerInterface row;row.Controls.updated=false;row.Controls.action=0;row.ControlsDefIndex=-100;
    row.Controls.resize(2);row.AssignableSpecialMoveButtons.resize(2);row.QuickAccessItemButtons.resize(2);row.ContextSensitiveItemButtons.resize(2);
    CActionInputControl inp={action,controller,23,key,key,11},nil={0,0,0,0,0,0};
    defs.Controls.assign(1,user?nil:inp);CUserProfileManager::Get().inputs.clear();
    if(user)CUserProfileManager::Get().inputs.push_back(inp);
    globals.ControlSchemePC=1;requests=0;row.SetControlScheme(index);
    std::vector<Event>* lists[]={&row.Controls,&row.AssignableSpecialMoveButtons,&row.QuickAccessItemButtons,&row.ContextSensitiveItemButtons};
    if(index<=0){check(!requests && !row.Controls.updated && row.ControlsDefIndex==-100 && !row.PControlsDef.object);for(int i=0;i<4;++i)check(lists[i]->size()==2);return;}
    check(requests==1 && row.Controls.updated && row.ControlsDefIndex==index && row.PControlsDef.object==&defs);
    int target=action==54?1:action==55?2:action==56?3:0;
    for(int i=0;i<4;++i)check(lists[i]->size()==unsigned(action&&controller>0&&i==target));
    if(!action||!controller)return;
    CInputTypeBase event=(*lists[target])[0].data;
    int type=controller==2?1:controller==3?(key>=4&&key<=7?key-2:6):(key==17?7:key==18?8:9);
    check(event.type==type&&event.arg==(type==1?23:(type==6||type==9?key:0))&&event.direction==((type==1||type==6)?11:0));
    if(!target)check(row.Controls.action==action);
}
}
int main(){
    const int actions[]={0,54,55,56,3,41};
    const int keys[]={0,4,5,6,7,17,18,21};
    unsigned cases=0;
    for(int i=-1;i<=2;++i)for(int a=0;a<6;++a)for(int c=0;c<4;++c)for(int k=0;k<8;++k)for(int u=0;u<2;++u){
        SchemeTest::run(i,actions[a],c,keys[k],u);++cases;
    }
    std::printf("%u model-only cases\n00446ef0_TEST PASS\n",cases);return 0;
}

#endif
