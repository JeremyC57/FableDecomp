// CParentDefClassBase::operator=(const CParentDefClassBase&) -- the implicit copy assignment: the def base, the instantiation name, the sub-def map
// Retail: Fable.exe @ 0x00431ED0, 49 bytes, `ret 4`, returns this; called first by 30+ def assignment operators
// (0x00431E89, 0x00434379, 0x0045A164 ..). Body: CDefClassBase::operator= (0x00431F10, itself compiler-generated: CResource
// copy 0x00431F60, then PDefManager/GlobalIndex and the three bitfields; catalog-labelled CThingBuildingDef::operator=),
// InstantiationName (+0x25, one dword), then SubDefInfoMap (+0x29) through its inlined implicit operator=: the STLport
// vector assignment (0x00431F90, 12-byte elements -- `imul 2AAAAAABh`) and the Dirty byte (+0xd of the map, +0x36).
// Layout: Ego_r.pdb CParentDefClassBase (pack 1 after the 37-byte CDefClassBase; PDB size 61 with a 16-byte vector,
// retail 0x39 with STLport's 12-byte one: Compare +0xc, Dirty +0xd, the map padded to 16). engine/CParentDefClassBase.h flattens the vptr and
// the base into bytes, which an implicit operator= would copy, so the classes are local.
// Shape: /O2; every operator= in the chain is compiler-generated, emitted out of line by an assignment in a helper.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007d75a0/respell/00431ed0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??4CParentDefClassBase@@QAEAAV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"
namespace {
typedef CParentDefClassBase& (CParentDefClassBase::*Assignment)(const CParentDefClassBase&);
static Assignment const& assign = &CParentDefClassBase::operator=;
}
