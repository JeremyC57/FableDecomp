// Behaviour test for 0x0053E9A0 NUISystem::CScrollingViewport::ProcessEvent (C32X port of Codex pass 32 test). It links the row object and
// calls ProcessEvent directly (a qualified, non-virtual call; the compiler passes the CObserver subobject as `this`, as the slot does).
// Port changes: Codex's linker symbol aliases are replaced by host models of CManager::GetInstance 0x0041E5F2 (returns the fixture
// manager) and CManager::GetUIScale 0x0041CF47 (returns the scale Codex's screen set-up gives for the case); the sub-check that ran the
// real CMouseCursor::GetPosition / GetSize rows is dropped (those are other rows, not linked here). Kept: all four events, the 7 x 7 point grid round the box, scroll direction, the listening-viewport
// result, the call trace, and the no-cursor path.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_GETEXTENTS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_PASS31_C2DBOXI_SETTL
#define FABLE_RETAIL_C2DBOXI_SETBR
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_MAP
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CManager.h"
#include "engine/C2DBoxI.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace NUISystem;
static unsigned manager[64];
static C2DVector uiScale;
// Host model of 0x0041E5F2 CManager::GetInstance: the fixture manager (the singleton already exists).
CManager* __fastcall CManager::GetInstance() {return reinterpret_cast<CManager*>(manager);}
// Host model of 0x0041CF47 CManager::GetUIScale: the scale the case set up.
C2DVector CManager::GetUIScale() const {if(this!=reinterpret_cast<const CManager*>(manager)) {printf("GetUIScale this\n");exit(1);} return uiScale;}
CScrollingViewport* CScrollingViewport::PViewportListeningToMouse;

static void *subject, *cursor;
static unsigned id, count;
static char trace[20];
static C2DVector origin, mouse;
static void check(bool yes) {
    if (!yes) { printf("failure, case %u, trace %s\n",id,trace); exit(1); }
}
static void record(void* actual, void* expected, char letter) {
    check(actual==expected && count+1<sizeof trace);
    trace[count++]=letter;
    trace[count]=0;
}
static C2DVector* __fastcall Target(void* self, void*, C2DVector* result) {
    record(self,subject,'T'); *result=origin; return result;
}
static C2DVector* __fastcall Zoom(void* self, void*, C2DVector* result) {
    record(self,subject,'Z'); *result=C2DVector(9,3); return result;
}
static C2DVector* __fastcall Position(void* self, void*, C2DVector* result) {
    record(self,cursor,'P'); *result=mouse; return result;
}
static C2DVector* __fastcall Size(void* self, void*, C2DVector* result) {
    record(self,cursor,'S'); *result=C2DVector(200,300); return result;
}
static void __fastcall Scroll(void* self, void*, bool up) {
    record(self,subject,up?'U':'D');
}
template<class T> static T& field(void* p,int off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+off);
}
int main() {
    unsigned view[128]={0},mouseObject[96]={0},previous[128]={0};
    void* primary[145]={0};void* observer[8]={0};void* cursorTable[32]={0};
    primary[122]=(void*)Target; primary[123]=(void*)Zoom; primary[143]=(void*)Scroll;
    cursorTable[16]=(void*)Position; cursorTable[23]=(void*)Size;
    subject=view; cursor=mouseObject;
    field<void*>(view,0)=primary; field<void*>(view,4)=observer; field<void*>(cursor,0)=cursorTable;
    CScrollingViewport* receiver=reinterpret_cast<CScrollingViewport*>(view);
    unsigned hits=0,misses=0,scrolled=0;
    for (unsigned flags=0;flags<32;++flags) for (int xy=0;xy<49;++xy) for(int event=0;event<4;++event) {
        id=(flags*49+xy)*4+event;
        // Codex's flag-driven screen set-up, now feeding the GetUIScale model (scale = dimension / 1024 x 768 when the engine
        // exists and the screen is smaller, else 1).
        bool engineExists=(flags&1)!=0, relative=(flags&2)!=0;
        float width=relative?((flags&4)?512.f:1536.f):768.f;
        float height=relative?((flags&8)?384.f:1152.f):576.f;
        bool scaled=engineExists && (width<1024 || height<768);
        float sx=scaled?width/1024.f:1.f,sy=scaled?height/768.f:1.f;
        uiScale=C2DVector(sx,sy);
        origin=C2DVector((flags&16)?-3.75f:8.25f, (flags&16)?4.75f:-8.25f);
        field<float>(view,0x178)=-1.5f; field<float>(view,0x17c)=3.f;
        field<float>(view,0x180)=6.5f; field<float>(view,0x184)=7.f;
        long left=long(origin.X-1.5f*sx),top=long(origin.Y+3.f*sy);
        long right=long(left+8.f*sx),bottom=long(top+4.f*sy);
        long xs[]={left-1,left,left+1,(left+right)/2,right-1,right,right+1};
        long ys[]={top-1,top,top+1,(top+bottom)/2,bottom-1,bottom,bottom+1};
        long x=xs[xy%7],y=ys[xy/7];
        mouse=C2DVector(float(x)+(x<0?-.25f:.25f),float(y)+(y<0?-.25f:.25f));
        bool inside=x>=left && x<right && y>=top && y<bottom;
        EEvent events[]={UI_EVENT_MOUSE_MOVEMENT,UI_EVENT_RIGHT_STICK_UP,UI_EVENT_RIGHT_STICK_DOWN,UI_EVENT_BACK};
        field<void*>(manager,0xb8)=event && (flags&1)?0:cursor;
        field<bool>(view,0x190)=(flags&16)!=0;
        CScrollingViewport* initial=reinterpret_cast<CScrollingViewport*>(previous);
        CScrollingViewport::SetPViewportListeningToMouse(initial);
        count=0;trace[0]=0;
        receiver->CScrollingViewport::ProcessEvent(events[event]);
        bool scroll=event==1||event==2;
        check(field<bool>(view,0x190)==(scroll||bool(flags&16)));
        check(CScrollingViewport::GetPViewportListeningToMouse()==(event?initial:(inside?reinterpret_cast<CScrollingViewport*>(view):0)));
        check(!strcmp(trace,event==0?"TZPPSPSP":event==1?"D":event==2?"U":""));
        if (!event) {
            field<void*>(manager,0xb8)=0;
            CScrollingViewport::SetPViewportListeningToMouse(initial);
            count=0;trace[0]=0;
            receiver->CScrollingViewport::ProcessEvent(events[event]);
            CScrollingViewport* result=CScrollingViewport::GetPViewportListeningToMouse();
            check(!strcmp(trace,"TZ") && (result==0 || result==reinterpret_cast<CScrollingViewport*>(view)));
            check(field<bool>(view,0x190)==bool(flags&16));
        }
        if(!event) {if(inside) ++hits; else ++misses;}
        if(scroll) ++scrolled;
    }
    check(hits && misses && scrolled);
    printf("%u cases, %u inside, %u outside, %u scroll events\n0053e9a0_TEST PASS\n",id+1,hits,misses,scrolled);
    return 0;
}