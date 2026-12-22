// CMinimapData::~CMinimapData() -- the implicit member destruction of a mini-map record, in reverse declaration order: ColourMinimapTheme +0x30, MinimapTexture +0x24, MinimapSurface +0x14, MinimapThemeList +0x08
// Leaf: ??1CMinimapData@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00642A60, length 58 bytes.
// Name: Ego_r.pdb 0x00686390 (release\mini_map_data.obj) / FableWin.pdb 0x0218B500 ??1CMinimapData@@QAE@XZ; vector<CMinimapData>::_M_insert_overflow 0x0082CD80 and the
//   scalar deleting destructor 0x0043E390 (FableWin.pdb ??_GCMinimapData@@QAEPAXI@Z) call it. Was the by-address stand-in ??1CResourceHolder_00642a60@@QAE@XZ.
// Callees: free @ 0x00BFEA14 twice (the two vectors' blocks), ?Uninitialise@CTexture@@QAEXXZ @ 0x009F9F70, ?Uninitialise@CSurface@@QAEXXZ @ 0x009F2E20.
// Shape: an empty body; the shared engine/CSurface.h's inline virtual ~CSurface stores the CSurface vtable 0x0122F84C, then calls Uninitialise; engine/CTexture.h's inline
//   ~CTexture is the Uninitialise call; the vectors' trivially destructible elements leave `if (_M_start) free(_M_start)`.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
#include "engine/CMinimapData.h"

CMinimapData::~CMinimapData()
{
}
