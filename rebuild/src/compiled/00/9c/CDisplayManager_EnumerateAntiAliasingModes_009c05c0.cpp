// CDisplayManager::EnumerateAntiAliasingModes(CArray<ESurfaceMultisampleType>& types) -- collect every multisample type that adapter 0 supports (D3D_OK from CheckDeviceMultiSampleType, full-screen) for any back-buffer format into a sorted unique set, then copy the set into types
// Leaf: ?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C05C0, 699 bytes, thiscall `ret 4`. Callers: seven game-side sites
//   (0x004090BA .. 0x0059933E). Name and signature: Ego_r.pdb
//   ?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z. The chunk label
//   "CGuiControlTreePane_RebuildTreeFromArray" is wrong.
// Layout (engine/CDisplayManager.h): D3D (IDirect3D9*) +0x54, D3DDeviceCaps.DeviceType +0x5C, BackBufferFormats CArray<CPixelFormat>
//   +0x298, MultisampleTypes CArray<ESurfaceMultisampleType> +0x2A4. CPixelFormat holds the index into the 36-byte records of GD3DFormats
//   0x0129BA40 (D3DFORMAT at +0).
// Callees: IDirect3D9::CheckDeviceMultiSampleType (slot 11), set<ESurfaceMultisampleType>::insert (_Rb_tree::insert_unique
//   @ 0x009C29B0), _Rb_tree::_M_erase @ 0x009C1E00 (the recursive right-subtree call; the first level is inline),
//   vector::reserve @ 0x009C2780, 0x00BFEA0E malloc, 0x00BFEA14 free.
// Shape: types.clear() is expanded here (STLport erase(first, last) with the counted __copy loop: an enum is not trivially
//   assignable to STLport's type traits); so are push_back and its _M_insert_overflow, as in EnumerateDisplayModes 0x009C02D0 from
//   the same TU. The multisample type is read into a named local ahead of the CheckDeviceMultiSampleType call.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING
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
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#include "fable_string.h"
#include "engine/C2DExtentsI.h"
#include "engine/CDisplayModeDesc.h"
#include "engine/IDirect3D9.h"
#include "engine/CDisplayManager.h"
#include "stlport/fable_map.h"

extern template void std::vector<ESurfaceMultisampleType>::reserve(unsigned int);

void CDisplayManager::EnumerateAntiAliasingModes(CArray<ESurfaceMultisampleType>& types)
{
    std::set<ESurfaceMultisampleType> found;
    for (unsigned int i = 0; i < BackBufferFormats.size(); ++i) {
        for (unsigned int j = 0; j < MultisampleTypes.size(); ++j) {
            ESurfaceMultisampleType type = MultisampleTypes[j];
            if (D3D->CheckDeviceMultiSampleType(0, D3DDeviceCaps.DeviceType, BackBufferFormats[i].GetAsD3DPixelFormat(), 0,
                                                (D3DMULTISAMPLE_TYPE)type, 0) == 0)
                found.insert(MultisampleTypes[j]);
        }
    }
    types.clear();
    types.reserve(found.size());
    for (std::set<ESurfaceMultisampleType>::iterator it = found.begin(); it != found.end(); ++it)
        types.push_back(*it);
}
