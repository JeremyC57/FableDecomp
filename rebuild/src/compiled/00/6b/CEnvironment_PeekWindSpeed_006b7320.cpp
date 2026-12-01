// CEnvironment::PeekWindSpeed() const -- slot 3: the current game tick's wind speed (`fld dword ptr [ecx+0C10h] ; ret`)
// Leaf: ?PeekWindSpeed@CEnvironment@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B7320, 7 bytes; reached only through vftable slot 3.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 3 of vftable 0x0125D53C, RTTI .?AVCEnvironment@@): onto engine/CEnvironment.h in the landed
//   slot 1 row's form (0x006B7350: VIRTUALS + TICKSTATES; declaration line 196, public virtual const); Ego_r.pdb / FableWin.pdb
//   ?PeekWindSpeed@CEnvironment@@UBEMXZ. Member: GameTickState (+0x54) .WindSpeed (+0xBBC) = +0xC10. Second check (NF542-2): Ego_r's vftable
//   0x0106F550 has the same slot order (slot 1 PeekInterpolatedParams agree_pdb, slot 0 the deleting dtor `ret 4`); its slots 2..5 read
//   lea / fld / lea / lea at WindDirection, WindSpeed, SunVector, MoonVector as retail's (+0xC14 / +0xC10 / +0xC30 / +0xC3C; Ego_r
//   +0xCA8 / +0xCA4 / ...): only slot 3 returns a float. Was the row-local stand-in ?M@C006b7320@@QAEMXZ.
#include "fable_compiler.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERFACE
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_CMATRIX3X4
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEnvironment.h"

float CEnvironment::PeekWindSpeed() const
{
    return GameTickState.WindSpeed;
}
