// CShopDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CShopDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E26BC, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004E06C3.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x01241F9C (RTTI .?AVCShopDef@@).
// Constructor, destructor 0x004E26F1 and deleting destructor 0x004E26D5 are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPDEF_IMPLICIT_MEMBERS
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CShopItemDef.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
#include "engine/CShopDef.h"

CDefClassBase* FABLE_FASTCALL CShopDef::Alloc()
{
    return new CShopDef;
}
