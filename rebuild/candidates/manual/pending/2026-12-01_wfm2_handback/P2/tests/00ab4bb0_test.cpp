// Leaf: ?GetNonExclusiveModeDeviceMouseEvent@CMouseDX@@IAE_NPAVCMouseEvent@@@Z
#define FABLE_RETAIL_NONEXCLUSIVE_MOUSE_EVENT_PASS30
#define FABLE_RETAIL_CMOUSE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_MOUSE
#define FABLE_RETAIL_WIN32_MOUSE
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_FRONTEND
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/C2DExtentsI.h"
#include "engine/CMouseDX.h"
#include "engine/CSystemManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"

#include "engine/CMouseEvent.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
// Only the Win32 imports and out-of-line engine services are modeled.
namespace {
struct MouseInputs {
    long cursorX, cursorY, originX, originY, clientWidth, clientHeight;
    long width, height;
    unsigned long tick;
    unsigned buttons, reads, cursorCalls, mapCalls, rectCalls, clocks, dimensionCalls;
};
MouseInputs io;
unsigned long systemStorage[256], displayStorage[256];
const int windowToken=81;
void require(bool valid) { if(!valid) { puts("00ab4bb0_TEST FAIL"); exit(1); } }
void* sysBytes(unsigned offset) { return reinterpret_cast<char*>(systemStorage)+offset; }
void putPtr(unsigned offset,const void* p) { memcpy(sysBytes(offset),&p,sizeof(p)); }
long& wheel() { return *static_cast<long*>(sysBytes(0xe4)); }
class MouseAccess : public CMouseDX {
public:
    using CMouseDX::GetNonExclusiveModeDeviceMouseEvent;
    void setHistory(float x,float y,float px,float py,unsigned old) {
        NonExclusiveOldMouseX=x; NonExclusiveOldMouseY=y; Pos.X=px; Pos.Y=py;
        NonExclusiveOldButton0Pressed=(old&1)!=0; NonExclusiveOldButton1Pressed=(old&2)!=0;
        NonExclusiveOldButton2Pressed=(old&4)!=0; NonExclusiveOldButton3Pressed=(old&8)!=0; NonExclusiveOldButton4Pressed=(old&16)!=0;
    }
    void validate(float x,float y,float px,float py,unsigned old) const {
        require(NonExclusiveOldMouseX==x && NonExclusiveOldMouseY==y && Pos.X==px && Pos.Y==py);
        unsigned state=(NonExclusiveOldButton0Pressed?1:0)|(NonExclusiveOldButton1Pressed?2:0)|(NonExclusiveOldButton2Pressed?4:0)|
                       (NonExclusiveOldButton3Pressed?8:0)|(NonExclusiveOldButton4Pressed?16:0); require(state==old);
    }
};
unsigned long stateStorage[(sizeof(MouseAccess)+3)/4];
}
extern "C" int __stdcall mouseTestCursor(POINT* p) {
    ++io.cursorCalls; p->x=io.cursorX; p->y=io.cursorY; return 1;
}
extern "C" int __stdcall mouseTestClient(HWND h,POINT* p) {
    require(h==reinterpret_cast<const void*>(&windowToken) && p->x==0 && p->y==0);
    ++io.mapCalls; p->x+=io.originX; p->y+=io.originY; return 1;
}
extern "C" int __stdcall mouseTestRect(HWND h,RECT* r) {
    require(h==reinterpret_cast<const void*>(&windowToken)); ++io.rectCalls;
    r->left=r->top=0; r->right=io.clientWidth; r->bottom=io.clientHeight; return 1;
}
extern "C" unsigned long __stdcall mouseTestClock() { ++io.clocks; return io.tick; }
CSystemManager* FABLE_FASTCALL GFGetSystemManager() { return reinterpret_cast<CSystemManager*>(systemStorage); }
C2DExtentsI CSurface::GetDimensions() const {
    require(static_cast<const void*>(this)==reinterpret_cast<char*>(displayStorage)+0x2c);
    ++io.dimensionCalls; return C2DExtentsI(io.width,io.height);
}
static bool readButton(unsigned n,const CSystemManager* self) {
    require(static_cast<const void*>(self)==systemStorage && io.reads==n); ++io.reads; return (io.buttons&(1<<n))!=0;
}
bool CSystemManager::IsMouseButton0Pressed(){return readButton(0,this);}
bool CSystemManager::IsMouseButton1Pressed(){return readButton(1,this);}
bool CSystemManager::IsMouseButton2Pressed(){return readButton(2,this);}
bool CSystemManager::IsMouseButton3Pressed(){return readButton(3,this);}
bool CSystemManager::IsMouseButton4Pressed(){return readButton(4,this);}

#define GetCursorPos mouseTestCursor
#define ClientToScreen mouseTestClient
#define GetClientRect mouseTestRect
#define GetTickCount mouseTestClock

bool CMouseDX::GetNonExclusiveModeDeviceMouseEvent(CMouseEvent* event)
{
    C2DBoxF box;
    if (GFGetSystemManager()->GetDisplayManager()) {
        POINT mouse_pos;
        float mouse_x, mouse_y;
        POINT window_pos;
        RECT window_rect;
        HWND win_handle = GFGetSystemManager()->GetApplicationWinHandle();
        GetCursorPos(&mouse_pos);
        window_pos.x = 0;
        window_pos.y = 0;
        ClientToScreen(win_handle, &window_pos);
        GetClientRect(win_handle, &window_rect);
        if (mouse_pos.x >= window_pos.x && mouse_pos.x < window_rect.right + window_pos.x
            && mouse_pos.y >= window_pos.y && mouse_pos.y < window_rect.bottom + window_pos.y) {
            mouse_pos.x -= window_pos.x;
            mouse_pos.y -= window_pos.y;
            mouse_x = mouse_pos.x;
            mouse_y = mouse_pos.y;
            C2DExtentsI screen_dims = GFGetSystemManager()->GetDisplayManager()->GetBackBuffer().GetDimensions();
            if (mouse_x >= 0 && mouse_x < screen_dims.X && mouse_y >= 0 && mouse_y < screen_dims.Y) {
                if (mouse_x != NonExclusiveOldMouseX) {
                    event->Type = MOUSE_EVENT_MOVEMENTX;
                    event->Movement = mouse_x - NonExclusiveOldMouseX;
                    event->Time = GetTickCount() / 1000.0f;
                    NonExclusiveOldMouseX = mouse_x;
                    return true;
                }
                if (mouse_y != NonExclusiveOldMouseY) {
                    event->Type = MOUSE_EVENT_MOVEMENTY;
                    event->Movement = mouse_y - NonExclusiveOldMouseY;
                    event->Time = GetTickCount() / 1000.0f;
                    NonExclusiveOldMouseY = mouse_y;
                    return true;
                }
                if (mouse_y != Pos.Y || mouse_x != Pos.X) {
                    event->Type = MOUSE_EVENT_SET_POS;
                    event->PosX = mouse_x;
                    event->PosY = mouse_y;
                    event->Time = GetTickCount() / 1000.0f;
                    return true;
                }
            }
            if (GFGetSystemManager()->GetMouseZMove()) {
                event->Type = MOUSE_EVENT_WHEEL;
                event->Time = GetTickCount() / 1000.0f;
                event->Movement = (float)GFGetSystemManager()->GetMouseZMove();
                GFGetSystemManager()->ClearMouseZMove();
                return true;
            }
            bool button_0_pressed = GFGetSystemManager()->IsMouseButton0Pressed();
            bool button_1_pressed = GFGetSystemManager()->IsMouseButton1Pressed();
            bool button_2_pressed = GFGetSystemManager()->IsMouseButton2Pressed();
            bool button_3_pressed = GFGetSystemManager()->IsMouseButton3Pressed();
            bool button_4_pressed = GFGetSystemManager()->IsMouseButton4Pressed();
            if (button_0_pressed != NonExclusiveOldButton0Pressed) {
                if (button_0_pressed == true)
                    event->Type = MOUSE_EVENT_LMB_PRESSED;
                else
                    event->Type = MOUSE_EVENT_LMB_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton0Pressed = button_0_pressed;
                return true;
            }
            else if (button_1_pressed != NonExclusiveOldButton1Pressed) {
                if (button_1_pressed == true)
                    event->Type = MOUSE_EVENT_MMB_PRESSED;
                else
                    event->Type = MOUSE_EVENT_MMB_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton1Pressed = button_1_pressed;
                return true;
            }
            else if (button_2_pressed != NonExclusiveOldButton2Pressed) {
                if (button_2_pressed == true)
                    event->Type = MOUSE_EVENT_RMB_PRESSED;
                else
                    event->Type = MOUSE_EVENT_RMB_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton2Pressed = button_2_pressed;
                return true;
            }
            else if (button_3_pressed != NonExclusiveOldButton3Pressed) {
                if (button_3_pressed == true)
                    event->Type = MOUSE_EVENT_MB4_PRESSED;
                else
                    event->Type = MOUSE_EVENT_MB4_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton3Pressed = button_3_pressed;
                return true;
            }
            else if (button_4_pressed != NonExclusiveOldButton4Pressed) {
                if (button_4_pressed == true)
                    event->Type = MOUSE_EVENT_MB5_PRESSED;
                else
                    event->Type = MOUSE_EVENT_MB5_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton4Pressed = button_4_pressed;
                return true;
            }
        }
    }
    return false;
}
int main() {
    require(sizeof(void*)==4 && sizeof(CMouseEvent)==24 && sizeof(MouseAccess)==0x4860);
    MouseAccess* mouse=reinterpret_cast<MouseAccess*>(stateStorage);
    putPtr(0x94,&windowToken);
    const unsigned long ticks[]={0,1,0x7fffffffu,0x80000000u,0xffffffffu};
    const EMouseEventType pressed[]={MOUSE_EVENT_LMB_PRESSED,MOUSE_EVENT_MMB_PRESSED,MOUSE_EVENT_RMB_PRESSED,MOUSE_EVENT_MB4_PRESSED,MOUSE_EVENT_MB5_PRESSED};
    const EMouseEventType released[]={MOUSE_EVENT_LMB_RELEASED,MOUSE_EVENT_MMB_RELEASED,MOUSE_EVENT_RMB_RELEASED,MOUSE_EVENT_MB4_RELEASED,MOUSE_EVENT_MB5_RELEASED};
    for(int scene=0;scene<13;++scene) for(unsigned old=0;old<32;++old) for(unsigned mask=0;mask<32;++mask) {
        memset(&io,0,sizeof(io)); io.originX=-7; io.originY=11; io.clientWidth=16; io.clientHeight=12;
        io.width=12; io.height=10; io.tick=ticks[(scene+old+mask)%5]; io.buttons=mask;
        long x=scene==1?-1:scene==2?16:scene==5?12:scene==6?11:3;
        long y=scene==3?-1:scene==4?12:scene==7?10:scene==6?9:2;
        io.cursorX=x+io.originX; io.cursorY=y+io.originY;
        bool display=scene!=0; putPtr(0x60,display?displayStorage:0);
        float ox=scene==8?x-2.5f:(float)x, oy=(scene==8||scene==9)?y+4.f:(float)y;
        float px=scene==10?x+1.f:(float)x, py=scene==11?y-1.f:(float)y;
        mouse->setHistory(ox,oy,px,py,old);
        long z=(scene==5 || scene==12)?((mask&1)?-120:120):0; wheel()=z;
        bool client=display && x>=0 && x<16 && y>=0 && y<12;
        bool screen=client && x>=0 && x<12 && y>=0 && y<10;
        CMouseEvent e; e.Time=-122.0; e.Type=MOUSE_EVENT_MB8_PRESSED; e.Movement=-345; e.PosX=421; e.PosY=737;
        CMouseEvent want=e; unsigned finalButtons=old,reads=0; bool generated=false;
        if(screen && ox!=x) { want.Type=MOUSE_EVENT_MOVEMENTX; want.Movement=x-ox; ox=(float)x; generated=true; }
        else if(screen && oy!=y) { want.Type=MOUSE_EVENT_MOVEMENTY; want.Movement=y-oy; oy=(float)y; generated=true; }
        else if(screen && (px!=x || py!=y)) { want.Type=MOUSE_EVENT_SET_POS; want.PosX=(float)x; want.PosY=(float)y; generated=true; }
        else if(client && z) { want.Type=MOUSE_EVENT_WHEEL; want.Movement=(float)z; z=0; generated=true; }
        else if(client) {
            reads=5;
            for(unsigned i=0;i<5;++i) if((old^mask)&(1u<<i)) {
                want.Type=(mask&(1u<<i))?pressed[i]:released[i]; finalButtons^=1u<<i; generated=true; break;
            }
        }
        bool got=mouse->GetNonExclusiveModeDeviceMouseEvent(&e);
        require(got==generated && e.Type==want.Type && e.Movement==want.Movement && e.PosX==want.PosX && e.PosY==want.PosY);
        require(wheel()==z && io.reads==reads && io.cursorCalls==(unsigned)display && io.rectCalls==(unsigned)display &&
                io.mapCalls==(unsigned)display && io.dimensionCalls==(unsigned)client && io.clocks==(unsigned)generated);
        if(generated) {
            double seconds=(double)io.tick/1000.0;
            require(fabs(e.Time-seconds)<1e-9+1e-7*seconds);
        } else require(e.Time==want.Time);
        mouse->validate(ox,oy,px,py,finalButtons);
    }
    puts("00ab4bb0_TEST PASS"); return 0;
}
