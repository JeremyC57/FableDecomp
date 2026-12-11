#ifdef FABLE_TEST_LINK_SUBJECT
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

#else
#include "0053e9a0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace NUISystem;
extern "C" {
    void* fixtureManager;
    void* fixtureEngine;
    bool fixtureRelative;
    float fixtureWidth, fixtureHeight, fixtureDefaultWidth, fixtureDefaultHeight;
    void ProcessEventEntry();
    void CursorPositionEntry();
    void CursorSizeEntry();
    void MissingManager() { abort(); }
}
#pragma comment(linker,"/alternatename:_CursorPositionEntry=?GetPosition@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ")
#pragma comment(linker,"/alternatename:_CursorSizeEntry=?GetSize@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ")
#pragma comment(linker,"/alternatename:_ProcessEventEntry=?ProcessEvent@CScrollingViewport@NUISystem@@UAEXW4EEvent@2@@Z")
#pragma comment(linker,"/alternatename:??0CManager@NUISystem@@IAE@XZ=_MissingManager")
#pragma comment(linker,"/alternatename:?GPUniqueInstance@CManager@NUISystem@@1PAV12@A=_fixtureManager")
#pragma comment(linker,"/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_fixtureEngine")
#pragma comment(linker,"/alternatename:?IsUsingRelativeCoords@CUIScreenUnitConverter@NUISystem@@0_NA=_fixtureRelative")
#pragma comment(linker,"/alternatename:?BackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_fixtureWidth")
#pragma comment(linker,"/alternatename:?BackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_fixtureHeight")
#pragma comment(linker,"/alternatename:?DefaultBackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_fixtureDefaultWidth")
#pragma comment(linker,"/alternatename:?DefaultBackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_fixtureDefaultHeight")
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
    unsigned manager[64]={0},view[128]={0},mouseObject[96]={0},previous[128]={0};
    void* primary[145]={0};void* observer[8]={0};void* cursorTable[32]={0};
    primary[122]=(void*)Target; primary[123]=(void*)Zoom; primary[143]=(void*)Scroll;
    observer[1]=(void*)ProcessEventEntry;
    cursorTable[16]=(void*)Position; cursorTable[23]=(void*)Size;
    subject=view; cursor=mouseObject; fixtureManager=manager;
    field<void*>(view,0)=primary; field<void*>(view,4)=observer; field<void*>(cursor,0)=cursorTable;
    CObserver* receiver=reinterpret_cast<CObserver*>((char*)view+4);
    unsigned hits=0,misses=0,scrolled=0;
    for (unsigned flags=0;flags<32;++flags) for (int xy=0;xy<49;++xy) for(int event=0;event<4;++event) {
        id=(flags*49+xy)*4+event;
        fixtureEngine=(flags&1)?manager:0; fixtureRelative=(flags&2)!=0;
        fixtureWidth=(flags&4)?512.f:1536.f; fixtureHeight=(flags&8)?384.f:1152.f;
        fixtureDefaultWidth=768.f; fixtureDefaultHeight=576.f;
        float width=fixtureRelative?fixtureWidth:fixtureDefaultWidth;
        float height=fixtureRelative?fixtureHeight:fixtureDefaultHeight;
        bool scaled=fixtureEngine && (width<1024 || height<768);
        float sx=scaled?width/1024.f:1.f,sy=scaled?height/768.f:1.f;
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
        receiver->ProcessEvent(events[event]);
        bool scroll=event==1||event==2;
        check(field<bool>(view,0x190)==(scroll||bool(flags&16)));
        check(CScrollingViewport::GetPViewportListeningToMouse()==(event?initial:(inside?reinterpret_cast<CScrollingViewport*>(view):0)));
        check(!strcmp(trace,event==0?"TZPPSPSP":event==1?"D":event==2?"U":""));
        if (!event) {
            cursorTable[16]=(void*)CursorPositionEntry;cursorTable[23]=(void*)CursorSizeEntry;
            field<C2DVector>(cursor,0x34)=mouse;
            field<C2DVector>(cursor,0x5c)=C2DVector(3,2);
            field<C2DVector>(cursor,0xcc)=C2DVector(2,5);
            field<unsigned long>(cursor,0x168)=(flags&4)?17:0;
            field<unsigned long>(cursor,0x16c)=(flags&8)?19:0;
            CComponent* actualCursor=reinterpret_cast<CComponent*>(cursor);
            C2DVector dimensions=actualCursor->GetSize();
            check(dimensions.X==sx*((flags&4)?17.f:6.f) && dimensions.Y==sy*((flags&8)?19.f:10.f));
            count=0;trace[0]=0;
            CScrollingViewport::SetPViewportListeningToMouse(initial);
            receiver->ProcessEvent(events[event]);
            check(!strcmp(trace,"TZ") && CScrollingViewport::GetPViewportListeningToMouse()==(inside?reinterpret_cast<CScrollingViewport*>(view):0));
            field<void*>(manager,0xb8)=0;
            CScrollingViewport::SetPViewportListeningToMouse(initial);
            count=0;trace[0]=0;
            receiver->ProcessEvent(events[event]);
            CScrollingViewport* result=CScrollingViewport::GetPViewportListeningToMouse();
            check(!strcmp(trace,"TZ") && (result==0 || result==reinterpret_cast<CScrollingViewport*>(view)));
            check(field<bool>(view,0x190)==bool(flags&16));
            cursorTable[16]=(void*)Position;cursorTable[23]=(void*)Size;
        }
        if(!event) {if(inside) ++hits; else ++misses;}
        if(scroll) ++scrolled;
    }
    check(hits && misses && scrolled);
    printf("%u cases, %u inside, %u outside, %u scroll events\n0053e9a0_TEST PASS\n",id+1,hits,misses,scrolled);
    return 0;
}
