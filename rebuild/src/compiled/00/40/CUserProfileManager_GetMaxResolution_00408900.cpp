// CUserProfileManager::GetMaxResolution() const -- index of the largest display mode allowed by the command-line width cap: with no cap (-1) the last mode, otherwise the last mode (in the sorted list) whose width does not exceed the cap, 0 when none does; works on a copy of DisplayModes
// Leaf: ?GetMaxResolution@CUserProfileManager@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00408900, length 143 bytes (padded to 144), `ret`.
// Callees: vector<CDisplayModeDesc> copy ctor @ 0x00410460 (catalog label "std_vector_C2DLineF_Copy" is the
// propagated name of the same 16-byte-element body), free @ 0x00BFEA14 (the inline vector dtor, three copies).
// Data: g_MaxResolutionWidth @ 0x01375084 (the width cap set by GFConfigDetection, -1 = none).
// Layout: CUserProfileManager::DisplayModes at retail +0x80 (Ego_r.pdb 0x88: two earlier vectors are 12 bytes in
// retail); CDisplayModeDesc (16 bytes): Dimensions (C2DExtentsI: Width, Height) +0, BitsPerPixel +8, RefreshRate +0xc.
// Shape: the capped branch first (retail lays the uncapped `size() - 1` return last); the walk counts in esi from -1
// and stops on the first wider mode.
// Naming (NF489 sr489): self ?GetMaxResolution@CUserProfileManager@@QBEJXZ -> ?GetMaxResolution@CUserProfileManager@@QBEKXZ (int ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// NF571 (2026-12-01; one-binder closure): the display-mode list is the STLport std::vector<CDisplayModeDesc> (stlport/fable_containers.h
//   model; engine/CDisplayModeDesc.h, Ego_r.pdb 16 bytes), its copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: retail
//   calls 0x00410460 out of line, the target's self ??0?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@QAE@ABV01@@Z)
//   and its destructor the model's inline one; was the row-local CDisplayModeVector (??0CDisplayModeVector@@QAE@ABU0@@Z).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CDisplayModeDesc.h"
extern long g_MaxResolutionWidth;                   // 0x01375084
class CUserProfileManager { public:
    unsigned char      _pad00[0x80];
    std::vector<CDisplayModeDesc> DisplayModes;    // +0x80
    unsigned long GetMaxResolution() const;
};
unsigned long CUserProfileManager::GetMaxResolution() const
{
    std::vector<CDisplayModeDesc> modes(DisplayModes);
    if (g_MaxResolutionWidth != -1)
    {
        long index = -1;
        for (std::vector<CDisplayModeDesc>::iterator it = modes.begin(); it != modes.end(); ++it)
        {
            if (it->Dimensions.X > g_MaxResolutionWidth)
                break;
            ++index;
        }
        if (index != -1)
            return index;
        return 0;
    }
    return modes.size() - 1;
}