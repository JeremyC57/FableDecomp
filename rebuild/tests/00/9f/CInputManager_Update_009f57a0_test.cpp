#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PASS31_INPUT_EVENT_DATA_DFLT
#define FABLE_RETAIL_SCOPED_PTR_RESET
// 009f57a0 CInputManager::Update
// Inline-budget: the mouse and keyboard scan sites call the event copy routine; the joystick and character sites expand it.
#define FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY
#define FABLE_RETAIL_PASS31_CINPUTMANAGER_UPDATE_HELPERS
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
// Leaf: ?Update@CInputManager@@UAEXXZ
// Flags: /d2inlT70
#define FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CMOUSE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "boost/scoped_ptr.h"
#include "engine/CInputEventPackage.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CCountedPointer.h"
#include "engine/CInkeyBuffer.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
#include "engine/CKeyboard.h"
#include "engine/CJoystick.h"
#include "engine/CInputManager.h"
#include "engine/GFGetTime.h"
void CInputManager::Update()
{
    CInputEventScanInfo info;
    CInputEvent event;
    ++NoUpdates;
    if (Loading) {
        LoadEventPackage();
        return;
    }
    if (PMouse.get())
        PMouse->Update();
    if (PKeyboard.get())
        PKeyboard->Update();
    long no_joysticks = PJoysticks.size();
    long c1;
    for (c1 = 0; c1 < no_joysticks; ++c1)
        PJoysticks[c1]->Update();
    EmptyEventStore();
    bool have_event;
    if (PMouse.get()) {
        for (have_event=PMouse->EventScanStart(info, event); have_event; have_event=PMouse->EventScanNext(info, event)) {
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
            AddEventToStore(event);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        PMouse->EventScanEnd(info);
    }
    if (PKeyboard.get()) {
        for (have_event=PKeyboard->EventScanStart(info, event); have_event; have_event=PKeyboard->EventScanNext(info, event)) {
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
            AddEventToStore(event);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        PKeyboard->EventScanEnd(info);
    }
    for (c1 = 0; c1 < no_joysticks; ++c1) {
        if (PJoysticks[c1].Get()) {
            for (have_event=PJoysticks[c1]->EventScanStart(&info, &event); have_event; have_event=PJoysticks[c1]->EventScanNext(&info, &event)) {
                AddEventToStore(event);
            }
            PJoysticks[c1]->EventScanEnd(&info);
        }
    }
    wchar_t character;
    bool pressed;
    while (GInkeyBuffer.GetChar(&character, &pressed) == true) {
        if (pressed == true)
            event.SetAsCharPressed(character, GFGetTime());
        else
            event.SetAsCharReleased(character, GFGetTime());
        AddEventToStore(event);
    }
    if (Saving)
        SaveEventPackage();
}

#include "engine/CFileInformation.h"
static int errors,updates[3],scans[3],counts[3],keyCount,keyIndex,keyMask,saves,loads,ticks;
static CInputManager* selectedManager;
static C2DVector zeroPos(0,0);

CInputEvent::CInputEvent(): DeviceType(), DeviceNumber(0), Type(), CurrentTime(0), StartTime(0) {
    memset(&Data,0,sizeof(Data));
}
CInputEvent::~CInputEvent() {}
void CInputEvent::SetAsCharPressed(wchar_t c,double t) { Data.Char=c; CurrentTime=(float)t; DeviceNumber=51; }
void CInputEvent::SetAsCharReleased(wchar_t c,double t) { Data.Char=c; CurrentTime=(float)t; DeviceNumber=52; }
CInkeyBuffer GInkeyBuffer;
bool CInkeyBuffer::GetChar(wchar_t* c,bool* pressed) {
    if (keyIndex==keyCount) return false;
    *c=(wchar_t)(0x120+keyIndex); *pressed=(keyMask & (1<<keyIndex))!=0; ++keyIndex; return true;
}
double FABLE_FASTCALL GFGetTime() { return ++ticks + 0.5; }
CInitBaseClass::CInitBaseClass() {}
CInitBaseClass::~CInitBaseClass() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CInputManager::~CInputManager() {}
bool CInputManager::SetExclusiveMode(bool) { return false; }
void CInputManager::SetEventsFromEventPackage(const CInputEventPackage& pkg) {
    if (this!=selectedManager || pkg.TimeStamp!=TimeStamp) ++errors;
    ++loads;
}
unsigned long CInputManager::CalculateInternalChecksum() const { return 47; }
void CInputManager::SaveEventPackage() { ++saves; }
CInputEventPackage::CInputEventPackage(CAFile&) : TimeStamp(0) {}
bool scanStart(int id,CInputEventScanInfo& info,CInputEvent& event) {
    if(info.Started) ++errors;
    info.Started=true; info.Index=0; event.DeviceNumber=10*id; return counts[id]>0;
}
bool scanNext(int id,CInputEventScanInfo& info,CInputEvent& event) {
    if(!info.Started) ++errors;
    ++info.Index; event.DeviceNumber=10*id+info.Index; return info.Index<counts[id];
}
void scanEnd(int id,CInputEventScanInfo& info) {
    if(!info.Started) ++errors;
    info.Started=false; ++scans[id];
}
bool CMouse::EventScanStart(CInputEventScanInfo& info,CInputEvent& event) const { return scanStart(0,info,event); }
bool CMouse::EventScanNext(CInputEventScanInfo& info,CInputEvent& event) const { return scanNext(0,info,event); }
void CMouse::EventScanEnd(CInputEventScanInfo& info) const { scanEnd(0,info); }
CMouse::CMouse(CInputManager&,bool) {}
CMouse::~CMouse() {}
void CMouse::SetHasInputFocus(bool) {}
class TestMouse : public CMouse {
public:
    TestMouse(CInputManager& m):CMouse(m,false) {}
    virtual void GetPos(C2DVector*) const {  }
    virtual const C2DVector& PeekPos() const { return zeroPos; }
    virtual C2DVector PeekScreenPos() const { return zeroPos; }
    virtual void SetPos(const C2DVector*)  {  }
    virtual void Update()  { ++updates[0]; }
    virtual bool SetExclusiveMode(bool)  { return 0; }
    virtual void SetInputOn(bool)  {  }
    virtual void SetRecentringOn(bool)  {  }
    virtual bool IsRecentringOn() const { return 0; }
    virtual void SetDrawCursor(bool)  {  }
    virtual bool IsDrawingCursor() const { return 0; }
    virtual void SetMouseFiltering(bool)  {  }
    virtual void SetMouseCursor(const CSurface&)  {  }
    virtual bool IsLMBDown() const { return 0; }
    virtual bool IsMMBDown() const { return 0; }
    virtual bool IsRMBDown() const { return 0; }
};
bool CKeyboard::EventScanStart(CInputEventScanInfo& info,CInputEvent& event) const { return scanStart(1,info,event); }
bool CKeyboard::EventScanNext(CInputEventScanInfo& info,CInputEvent& event) const { return scanNext(1,info,event); }
void CKeyboard::EventScanEnd(CInputEventScanInfo& info) const { scanEnd(1,info); }
CKeyboard::CKeyboard(CInputManager&,bool) {}
CKeyboard::~CKeyboard() {}
void CKeyboard::SetHasInputFocus(bool) {}
class TestKeyboard : public CKeyboard {
public:
    TestKeyboard(CInputManager& m):CKeyboard(m,false) {}
    virtual bool Update()  { ++updates[1]; return true; }
    virtual bool SetExclusiveMode(bool)  { return 0; }
};

bool CKeyboard::GetKeyName(EInputKey,CWideString&) const { return false; }
CJoystick::~CJoystick() {}
static CCountedPointer<CJoystick>* disconnected;
void CJoystick::Update() {
    ++updates[2];
    if (disconnected) {
        *disconnected = CCountedPointer<CJoystick>();
        disconnected = 0;
    }
}
void CJoystick::Clear() {}
bool CJoystick::SetExclusiveMode(bool) { return true; }
void CJoystick::SetHasInputFocus(bool) {}
void CJoystick::UpdateInsertionsAndRemovals(unsigned long,unsigned long) {}
bool CJoystick::EventScanStart(CInputEventScanInfo* i,CInputEvent* e) const { return scanStart(2,*i,*e); }
bool CJoystick::EventScanNext(CInputEventScanInfo* i,CInputEvent* e) const { return scanNext(2,*i,*e); }
void CJoystick::EventScanEnd(CInputEventScanInfo* i) const { scanEnd(2,*i); }
class TestJoystick : public CJoystick { public:
    virtual float GetXAxis()  { return 0; }
    virtual float GetYAxis()  { return 0; }
    virtual float GetXAxis2()  { return 0; }
    virtual float GetYAxis2()  { return 0; }
    virtual void SetAxes(const class C2DVector& axes)  {  }
    virtual long GetJoystickDeviceNumber() const { return 0; }
    virtual CActiveRumble* GetRumbleWithID(long id)  { return 0; }
    virtual const CActiveRumble* PeekRumbleWithID(long id) const { return 0; }
    virtual void AddRumble(long id, const CInitRumble& rumble, bool replace)  {  }
    virtual void ClearAllRumbles()  {  }
};
class InputFixture : public CInputManager {
public:
    void run(int load,int devices,int events,int keys,bool save,bool unplug=false) {
        selectedManager=this;
        Loading=load!=0; Saving=save; NoUpdates=10; NoStoredEvents=0;
        TimeStamp=9; CurrentFilePackageIndex=0; Checksum.Checksum4=55;
        CInputEventPackage pkg(PackageFile);
        pkg.TimeStamp=load==1?9:0;
        LoadedEventPackages.push_back(pkg);
        for (int j=0;j<3;++j) { counts[j]=events; scans[j]=updates[j]=0; }
        saves=loads=ticks=keyIndex=0; keyCount=keys; keyMask=1;
        if (devices&1) PMouse.reset(new TestMouse(*this));
        if (devices&2) PKeyboard.reset(new TestKeyboard(*this));
        CCountedPointer<CJoystick> empty;
        PJoysticks.push_back(empty);
        if (devices&4) { CCountedPointer<CJoystick> p(new TestJoystick); PJoysticks.push_back(p); }
        CInputEvent old; old.DeviceNumber=99; ProcessedEvents.push_back(old); EventStore.push_back(old);
        // Native updates each joystick before testing scan availability; a missing entry is only reachable in the scan pass.
        if (!Loading) PJoysticks.erase(PJoysticks.begin());
        CCountedPointer<CJoystick> keepAlive;
        if (unplug) { keepAlive=PJoysticks[0]; disconnected=&PJoysticks[0]; }
        Update();
        if(NoUpdates!=11 || saves!=(!load&&save) || loads!=(load==1)) ++errors;
        if(load) {
            if(CurrentFilePackageIndex!=(load==1?1:0) || Checksum.Checksum4!=(load==1?47:55) || EventStore.size()!=1 || ProcessedEvents.size()!=1 || ticks) ++errors;
            return;
        }
        if (ProcessedEvents.size()!=0) ++errors;
        unsigned at=0;
        for(int k=0;k<3;++k) {
            int has=(devices>>k)&1;
            if(updates[k]!=has) ++errors;
            if(unplug && k==2) has=0;
            if(scans[k]!=has) ++errors;
            if(has) for(int n=0;n<events;++n,++at)
                if(at>=EventStore.size() || EventStore[at].DeviceNumber!=10*k+n) ++errors;
        }
        for(int i=0;i<keys;++i,++at)
            if(at>=EventStore.size() || EventStore[at].Data.Char!=0x120+i || EventStore[at].DeviceNumber!=(i==0?51:52) || EventStore[at].CurrentTime!=i+1.5f) ++errors;
        if(EventStore.size()!=at || NoStoredEvents!=(long)at || ticks!=keys) ++errors;
    }
};
int main() {
    for(int load=0;load<3;++load) for(int mask=0;mask<8;++mask)
        for(int events=0;events<=2;++events) for(int keys=0;keys<=2;++keys) for(int save=0;save<=1;++save) {
            InputFixture fixture;
            fixture.run(load,mask,events,keys,save!=0);
        }
    { InputFixture unplugged; unplugged.run(0,7,2,2,true,true); }
    if(errors) return 1;
    puts("009f57a0_TEST PASS"); return 0;
}
void CDiskFileWin32::Open(const CWideString&,FileAccessType,unsigned long) {}
void CDiskFileWin32::Close() {}
void CDiskFileWin32::Read(void*,long,CASuspendableProcess*) {}
void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*) {}
void CDiskFileWin32::SetPosition(long) {}
void CDiskFileWin32::MovePosition(long) {}
void CDiskFileWin32::SetLength(long) {}
bool CDiskFileWin32::IsOpen() const { return false; }
CWideString CDiskFileWin32::GetPathname() const { return CWideString(); }
CAFile* CDiskFileWin32::Clone() const { return 0; }
bool CAFile::IsIOFinished() const { return true; }
long CAFile::GetAlignment() const { return 1; }
CFileInformation CAFile::GetFileInformation() { return CFileInformation(); }
CFileInformation CDiskFileWin32::GetFileInformation() { return CFileInformation(); }
CFileInformation::CFileInformation() {}
CWideString::CWideString() {}
CWideString::~CWideString() {}
// R54-2 (agent BEH55): engine/CDiskFileWin32.h now declares GetPosition out of line (retail slot 7 = 0x0099ABD0), so this test,
// which emits the CDiskFileWin32 vtable, defines it as the header-inline body it used before (the cached Position).
long CDiskFileWin32::GetPosition() const { return Position; }
