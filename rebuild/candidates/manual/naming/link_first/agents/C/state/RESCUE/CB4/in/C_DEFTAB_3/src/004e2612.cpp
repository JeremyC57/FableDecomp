// CWeaponDef::CWeaponDef() -- weapon definition default constructor: base sub-def, then every member with a constructor
// Leaf: ??0CWeaponDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2612, 12 bytes.
// Name: Ego_r.pdb 0x00500A94, FableWin.pdb 0x01BA5173. It stores the class table 0x0124291C (RTTI name CWeaponDef).
// Class: engine/CWeaponDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004E3D15, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_ALLOC
#define FABLE_RETAIL_CWEAPONDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CWeaponDef.h"
#pragma optimize("s", on)

CWeaponDef::CWeaponDef()
{
}
