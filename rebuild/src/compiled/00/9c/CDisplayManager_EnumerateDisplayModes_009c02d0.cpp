// CDisplayManager::EnumerateDisplayModes(CArray<CDisplayModeDesc>& modes, C2DExtentsI minSize, C2DExtentsI maxSize) -- collect every adapter-0 display mode of every back-buffer format whose size lies within [minSize, maxSize] into a sorted unique set (dimensions, colour depth, refresh rate), then copy the set into modes
// Leaf: ?EnumerateDisplayModes@CDisplayManager@@QAEXAAV?$CArray@VCDisplayModeDesc@@@@VC2DExtentsI@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C02D0, 739 bytes, thiscall `ret 14h`. Callers: four game-side sites
//   (0x0040A93A, 0x0040AB4B, 0x0040AD92, 0x0040D066). Name and signature: Ego_r.pdb
//   ?EnumerateDisplayModes@CDisplayManager@@QAEXAAV?$CArray@VCDisplayModeDesc@@@@VC2DExtentsI@@1@Z. The chunk label
//   "BuildVideoCapabilityTree" is descriptive.
// Layout (engine/CDisplayManager.h): D3D (IDirect3D9*) +0x54, BackBufferFormats CArray<CPixelFormat> +0x298. CPixelFormat holds the index
//   into the 36-byte records of GD3DFormats 0x0129BA40 (D3DFORMAT at +0). CDisplayModeDesc (16 bytes) = {Dimensions, BitsPerPixel, RefreshRate}.
// Callees: IDirect3D9::GetAdapterModeCount (slot 6) / EnumAdapterModes (slot 7), CPixelFormat::GetColourDepth @ 0x009E3820,
//   set<CDisplayModeDesc>::insert (_Rb_tree::insert_unique @ 0x009C2800), _Rb_tree::_M_erase @ 0x009C1DC0 (the recursive
//   right-subtree call; the first level is inline), vector::erase(first, last) @ 0x009C2680 (clear), vector::reserve @
//   0x009C2900, 0x00BFEA0E malloc, 0x00BFEA14 free.
// Shape: push_back and its _M_insert_overflow are expanded here (fill_len 1, atend true); insert returns its pair through a hidden pointer;
//   max() takes the addresses of the old size and fill_len, which VC7.1 homes in the dead `modes` / `minSize.X` argument slots.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_ENUMERATE_MODES_PASS26
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_TREE_MERASE_PASS22_INLINE
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "fable_string.h"
#include "engine/C2DExtentsI.h"
#include "engine/CDisplayModeDesc.h"
#include "engine/IDirect3D9.h"
#include "engine/CDisplayManager.h"
#include "stlport/fable_map.h"

extern template void std::vector<CDisplayModeDesc>::reserve(unsigned int);

void CDisplayManager::EnumerateDisplayModes(CArray<CDisplayModeDesc>& modes, C2DExtentsI minSize, C2DExtentsI maxSize)
{
    std::set<CDisplayModeDesc> found;
    for (unsigned int i = 0; i < BackBufferFormats.size(); ++i) {
        CPixelFormat format = BackBufferFormats[i];
        _D3DFORMAT d3dFormat = format.GetAsD3DPixelFormat();
        long count = D3D->GetAdapterModeCount(0, d3dFormat);
        for (long mode = 0; mode < count; ++mode) {
            D3DDISPLAYMODE desc;
            if (D3D->EnumAdapterModes(0, d3dFormat, mode, &desc) == 0 &&
                desc.Width >= (unsigned long)minSize.X && desc.Height >= (unsigned long)minSize.Y &&
                desc.Width <= (unsigned long)maxSize.X && desc.Height <= (unsigned long)maxSize.Y) {
                CDisplayModeDesc modeDesc;
                modeDesc.Dimensions.X = desc.Width;
                modeDesc.Dimensions.Y = desc.Height;
                modeDesc.BitsPerPixel = format.GetColourDepth();
                modeDesc.RefreshRate = desc.RefreshRate;
                found.insert(modeDesc);
            }
        }
    }
    modes.clear();
    modes.reserve(found.size());
    for (std::set<CDisplayModeDesc>::iterator it = found.begin(); it != found.end(); ++it)
        modes.push_back(*it);
}
