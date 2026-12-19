// Leaf: ?IsBusy@CTexture@@QBE_NXZ
// CTexture::IsBusy() const -- always false on PC (no deferred texture upload to wait for).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9D50, 3 bytes: `xor al,al ; ret`.
// Name (CX1, link-first group 1): Ego_r.pdb 0x00B69DA0 + FableWin.pdb 0x030D9FC0 ?IsBusy@CTexture@@QBE_NXZ; the retail run copy constructor
//   0x009F9D00, this row, GetRefCount 0x009F9D60 is the Ego_r run 0x00B69D60, 0x00B69DA0, 0x00B69DB0.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_ISBUSY
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CTexture.h"

bool CTexture::IsBusy() const
{
    return false;
}
