// CPersistTraits<NGraphicAppearance::CReplaceableMeshes>::CPersistTraits() -- an empty DefaultVal (the array's three pointers zeroed); returns this
// Leaf: ??0?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EA2AE, 13 bytes, thiscall. Sole caller 0x004EA234 in the landed
//   CPersistContext::Transfer<NGraphicAppearance::CReplaceableMeshes> 0x004EA21E (its traits object, destroyed by the landed 0x004EA2BB).
// Name: FableWin.pdb ??0?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ (0x01C125FF, directly before the destructor
//   0x01C12618, the order retail has at 0x004EA2AE / 0x004EA2BB); the landed caller binds this spelling.
// Respell (link-first, LINK_OWN_NAMES): was ??0CIndexBuffer@@QAE@XZ on a row-local three-word class; that name is 0x00AC1EC0's.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CReplaceableMeshDef.h"
#pragma optimize("s", on)
template CPersistTraits<NGraphicAppearance::CReplaceableMeshes>::CPersistTraits();
