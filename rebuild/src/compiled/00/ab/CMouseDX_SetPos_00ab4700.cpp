// CMouseDX::SetPos(const C2DVector* position) -- store the position and its cached copy, then (unless cursor warping is disabled) move the OS cursor to the window's client origin plus the position
// Leaf: ?SetPos@CMouseDX@@UAEXPBVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4700, 174 bytes, `ret 4`.
// Callees: GFGetSystemManager @ 0x009A4EC0 (its +0x94 ApplicationWinHandle is the window handle), ClientToScreen (iat 0x01440304),
//          GetClientRect (iat 0x01440338), OffsetRect (iat 0x014403A4), SetCursorPos (iat 0x014403A0), _ftol @ 0x00BFEA70.
// Layout: engine/CMouseDX.h: Pos +0x3414, NonExclusiveOldMouseX +0x3434, NonExclusiveOldMouseY +0x3438, ExclusiveMode +0x343c.
// Shape: the cached copies are read back from the just-stored members (store-to-load forwarding gives retail's `mov eax,ecx`
//        register copies with ONE load of each component; re-reading `position->X` reloads it, a float local goes x87);
//        the two cursor coordinates are `const int&` locals so the X conversion is evaluated first and kept in edi
//        (plain int locals are sunk to the pushes, Y first).



struct CMousePoint { long x; long y; };
struct CMouseRect { long left; long top; long right; long bottom; };

// Naming (NF183, 2026-11-20, q4288 / q4442): the CMouseWindowOwner / extern "C" ResolveMouseWindowOwner stand-in for 0x009A4EC0 moved onto
//   engine/CSystemManager.h: 0x009A4EC0 is GFGetSystemManager (Ego_r.pdb + FableWin.pdb ?GFGetSystemManager@@YIPAVCSystemManager@@XZ,
//   the spelling 136 landed rows bind) and +0x94 is CSystemManager::ApplicationWinHandle, read through the PDB inline
//   GetApplicationWinHandle (FABLE_RETAIL_CSYSTEMMANAGER_MOUSE, as the landed CMouseDX::ResetNonExclusiveMouse 0x00AB5030).
#define FABLE_RETAIL_CMOUSE
class CSurface;
#include "engine/CMouseDX.h"
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_MOUSE
#include "engine/CSystemManager.h"

// USER32 imports (retail: `call DWORD PTR ds:0x14403xx`, the IAT slots of the dllimport declarations).
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(void*, CMousePoint*); // ds:0x1440304 = USER32.dll!ClientToScreen
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void*, CMouseRect*);   // ds:0x1440338 = USER32.dll!GetClientRect
extern "C" __declspec(dllimport) int __stdcall OffsetRect(CMouseRect*, int, int);   // ds:0x14403a4 = USER32.dll!OffsetRect
extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int, int);              // ds:0x14403a0 = USER32.dll!SetCursorPos

void CMouseDX::SetPos(const C2DVector* position)
{
    Pos.X = position->X;
    Pos.Y = position->Y;
    NonExclusiveOldMouseX = Pos.X;
    NonExclusiveOldMouseY = Pos.Y;

    if (ExclusiveMode)
        return;

    void* window = GFGetSystemManager()->GetApplicationWinHandle();

    CMousePoint pt;
    pt.x = 0;
    pt.y = 0;
    ClientToScreen(window, &pt);

    CMouseRect rect;
    GetClientRect(window, &rect);
    OffsetRect(&rect, pt.x, pt.y);

    const int& x = (int)((float)rect.left + Pos.X);
    const int& y = (int)((float)rect.top + Pos.Y);
    SetCursorPos(x, y);
}
