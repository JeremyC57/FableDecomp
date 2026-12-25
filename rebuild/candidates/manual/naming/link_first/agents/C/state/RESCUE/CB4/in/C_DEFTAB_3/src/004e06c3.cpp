// CShopDef::CShopDef() -- default constructor of the shop definition: the definition base (0x0044C0C0), the CShopDef vtable, an empty shopkeeper mesh-type string, the two empty stock vectors and the two attitude price-multiplier maps (the scalar tuning fields are left for the loader)
// Leaf: ??0CShopDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E06C3, 62 bytes.
// Name: Ego_r.pdb 0x00501BE0, FableWin.pdb 0x01BA74FE. It stores the class table 0x01241F9C (RTTI name CShopDef).
// Class: engine/CShopDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004E26BC, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CShopDef.h"
#pragma optimize("s", on)

CShopDef::CShopDef()
{
}
