// CCreatureDef::CCreatureDef() -- the creature definition's default constructor: the def-class root (CResource, no manager, flag bits cleared), four empty counted pointers, two empty long vectors, the empty PhonemeAnim map, the empty DialogueVoices vector, BattleCrySound = -1, the radius-weight map and range zeroed, then PWoundMorphs / PRandomAppearanceMorph / PExpressions / PStats each reset to a freshly built default object
// Leaf: ??0CCreatureDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006765A0, 381 bytes.
// Name: Ego_r.pdb 0x006A84C0, FableWin.pdb 0x01FBCD70. It stores the class table 0x0125B43C (RTTI name CCreatureDef).
// Class: engine/CCreatureDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x0044C08A, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#pragma optimize("s", on)

CCreatureDef::CCreatureDef()
{
}
