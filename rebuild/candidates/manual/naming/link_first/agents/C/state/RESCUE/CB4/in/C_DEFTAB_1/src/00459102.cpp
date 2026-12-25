// CThingObjectDef::CThingObjectDef() -- default constructor of a def whose only constructed member is its CEngineGraphic: the CThingBaseDef base out of line, this class's vtable, then Graphic zeroed (bank index, animation step, render size, additive-alpha flag, type)
// Leaf: ??0CThingObjectDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00459102, 39 bytes.
// Name: Ego_r.pdb 0x00468ABB, FableWin.pdb 0x0191C351. It stores the class table 0x01234E94 (RTTI name CThingObjectDef).
// Class: engine/CThingObjectDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#define FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECTDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CThingObjectDef.h"
#pragma optimize("s", on)

CThingObjectDef::CThingObjectDef()
{
}
