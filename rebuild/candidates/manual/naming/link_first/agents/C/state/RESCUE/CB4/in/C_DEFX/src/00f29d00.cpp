// CCutsceneDef::CCutsceneDef() -- inlined CDefClassBase over CResource (PDefManager and the three flag bits cleared), the packed scalar members after it (-1 and zeros), own vtable, then the eight empty CCharString vectors
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the -1 member is a CDefIndex-style record with an inline constructor and the scalar band
// +0x25..+0x36 sits in an intermediate novtable base: both keep the bit clear / -1 store above the vtable store (a plain `long` and
// plain derived members let the scheduler sink them below it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F29D00, length 144 bytes.
// Callees: CResource::CResource @ 0x009FBEC0. This class's vtable is 0x012FB6E0.
// Layout: CResource +0x00..+0x1c (vtable, ref count, list links, size, frame); CDefClassBase (Ego_r.pdb, 37 bytes, packed):
// PDefManager +0x1c, GlobalIndex +0x20 (left for the loader), Setup/Template/DefaultValsApplied bits 0..2 of +0x24. The
// cutscene's own scalars follow unaligned at +0x25 (the class is pack(1) in retail as in the PDB); its eight
// vector<CCharString> members (Macro, SkipCond, Lights, LightScene, SetupCond, Sound, Answer0, Answer1) are retail's 12-byte
// STLport vectors at +0x3c..+0x9c (the PDB's are 16 bytes).
// Shape: the intermediate CDefClassBase is an abstract `__declspec(novtable)` base with an inline constructor, so its stores
// and the cutscene's plain initialisers precede the vtable store; the vectors' inline constructors (three zero words each)
// follow it. One zero register serves every store.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCutsceneDef.h"

CCutsceneDef::CCutsceneDef()
{
}
