// CUserProfileManager::GetMaxAntialiasing() const -- highest selectable antialiasing index: the last supported level, or (under the config-detection cap) the index of the last level not above the cap, 0 when none qualifies
// Leaf: ?GetMaxAntialiasing@CUserProfileManager@@QBEKXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00409090, 174 bytes (+2 int3 pad). Callees: GFGetSystemManager
// 0x009A4EC0, the display manager's supported-levels query (vector<long>& out) 0x009C05C0, free
// 0x00BFEA14 (the inline vector destructor, expanded on every return path); the cap global 0x01375080.
//
// Retail bytes:  sub esp,0xc ; push esi ; push edi ; <levels = {0,0,0} immediates> ; call GFGetSystemManager ;
//   lea ecx,[levels] ; push ecx ; mov ecx,[eax+0x60] ; call GetSupportedAntialiasingLevels ;
//   mov edi,[g_cap] ; cmp edi,-1 ; je A ; mov edx,[start] ; mov ecx,[finish] ; or esi,-1 ;
//   cmp edx,ecx ; mov eax,edx ; je N ; L: cmp [eax],edi ; jg B ; add eax,4 ; inc esi ; cmp eax,ecx ;
//   jne L ; B: cmp esi,-1 ; je N ; <~levels> ; return esi ; N: <~levels> ; return 0 ;
//   A: esi = (finish - start) / 4 - 1 ; <~levels> ; return esi
// Identity: FableWin.pdb `?GetMaxAntialiasing@CUserProfileManager@@QBEKXZ` (const, `this` unused, no
// arguments): it sits right before the landed CUserProfileManager::ClampAntialiasing 0x00409140 and
// shares its model (the 12-byte STLport vector<long> with init-list zeros and a `free` destructor,
// CSystemManager::PDisplayManager +0x60). The manifest name Engine_FindPrimitiveInArray is
// descriptive. The cap 0x01375080 is the config-detection level GFConfigDetection 0x004017B0 writes
// (-1 = no cap). Shape: the capped path is the `if (cap != -1)` then-block (retail falls through
// into it and jumps away for the uncapped size - 1), the count loop the plain `for (it = begin; it
// != end; ++it) { if (*it > cap) break; ++index; }` from index -1, then `if (index != -1) return
// index; return 0;`. The system manager is a named local, as in ClampAntialiasing (the chained call
// gives `add eax,0x60 ; mov ecx,[eax]` instead of `mov ecx,[eax+0x60]`).
// NF571 (2026-12-01; unit with 0x00409140, R522-6 old-spelling census): the supported-levels query is CDisplayManager::EnumerateAntiAliasingModes
//   (Ego_r.pdb ?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z, the self of 0x009C05C0) from
//   engine/CDisplayManager.h (FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING with the landed 0x0058AF10's opt-ins), filling a
//   CArray<ESurfaceMultisampleType> (engine/CArray.h over the STLport vector model); was the row-local CLongVector and
//   ?GetSupportedAntialiasingLevels@CDisplayManager@@QAEXAAUCLongVector@@@Z.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/CDisplayManager.h"
#include "engine/CCountedPointer.h"

class CSystemManager { public:
    unsigned char    _pad00[0x60];
    CCountedPointer<CDisplayManager> PDisplayManager;   // +0x60
};

CSystemManager* __fastcall GFGetSystemManager();   // 0x009A4EC0

extern long g_MaxAntialiasing;                       // 0x01375080 (GFConfigDetection result, -1 = no cap)

class CUserProfileManager { public:
    unsigned long GetMaxAntialiasing() const;
};

unsigned long CUserProfileManager::GetMaxAntialiasing() const
{
    CArray<ESurfaceMultisampleType> levels;
    CSystemManager* system = GFGetSystemManager();
    system->PDisplayManager->EnumerateAntiAliasingModes(levels);
    if (g_MaxAntialiasing != -1)
    {
        long index = -1;
        for (CArray<ESurfaceMultisampleType>::iterator it = levels.begin(); it != levels.end(); ++it)
        {
            if (*it > g_MaxAntialiasing)
                break;
            ++index;
        }
        if (index != -1)
            return index;
        return 0;
    }
    return levels.size() - 1;
}