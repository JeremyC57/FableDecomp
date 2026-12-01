// CUserProfileManager::ClampAntialiasing(unsigned long* level, long max_level) -- validates an antialiasing setting against the display manager's supported list: an out-of-range index resets to 0, and with a cap (not -1) the index steps down until the supported level no longer exceeds the cap
// Leaf: ?ClampAntialiasing@CUserProfileManager@@AAEXAAKJ@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00409140, length 126 bytes (padded to 128), `ret 8` (`this` unused).
// Callees: GFGetSystemManager @ 0x009A4EC0 (__fastcall), the display manager's supported-levels query
// (vector<long>& out) @ 0x009C05C0 (catalog label "CGuiControlTreePane_RebuildTreeFromArray" is propagated; the
// real name is not known), free @ 0x00BFEA14 (the inline vector dtor).
// Layout: CSystemManager::PDisplayManager (CCountedPointer, object first) at +0x60 (Ego_r.pdb 0x60).
// Shape: the local vector's three words are init-list zeros (immediate stores); the step-down loop sits under an
// if (tested on `levels[*level]`, the index local declared inside it -- else eax/ecx swap) so the index is stored back
// only when it moved. The loop stays UNROTATED (`cmp [eax+ecx*4],edx ; jle ; dec ecx ; jmp` behind an aligned head)
// because its condition is a __forceinline helper with early returns (`IsAbove`); a plain `levels[index] > max`
// condition is rotated into a strength-reduced do-while.
#include "fable_compiler.h"
// NF571 probe (2026-12-01; one-binder closure): the supported-levels query is CDisplayManager::EnumerateAntiAliasingModes
//   (Ego_r.pdb ?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z, the self of 0x009C05C0) from
//   engine/CDisplayManager.h (FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING, the opt-in of the landed 0x0058AF10), filling a
//   CArray<ESurfaceMultisampleType> (engine/CArray.h over the STLport vector model; the enum from engine/ESurfaceMultisampleType.h).
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/CDisplayManager.h"
static FABLE_FORCEINLINE bool IsAbove(CArray<ESurfaceMultisampleType>& levels, unsigned long n, long limit) { if (levels[n] > limit) return true; return false; }
#include "engine/CCountedPointer.h"
class CSystemManager { public:
    unsigned char    _pad00[0x60];
    CCountedPointer<CDisplayManager> PDisplayManager;   // +0x60
};
CSystemManager* __fastcall GFGetSystemManager();   // 0x009A4EC0
class CUserProfileManager { public:
private:
    void ClampAntialiasing(unsigned long& level, long max_level);   // NF35: Ego_r + FableWin private, reference out parameter
public:
};
void CUserProfileManager::ClampAntialiasing(unsigned long& levelRef, long max_level)
{
    unsigned long* level = &levelRef;                       // NF35: the PDB parameter is a reference (AA); the body keeps its pointer spelling
    CArray<ESurfaceMultisampleType> levels;
    CSystemManager* system = GFGetSystemManager();
    system->PDisplayManager->EnumerateAntiAliasingModes(levels);
    if (*level >= levels.size())
        *level = 0;
    if (max_level != -1)
    {
        if (levels[*level] > max_level)
        {
            unsigned long index = *level;
            while (IsAbove(levels, index, max_level))
                --index;
            *level = index;
        }
    }
}