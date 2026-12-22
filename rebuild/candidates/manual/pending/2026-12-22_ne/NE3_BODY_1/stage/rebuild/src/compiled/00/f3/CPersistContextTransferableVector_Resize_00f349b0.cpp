// CPersistContext_TransferableVectorOfSubComponents<CFeatDef>::Resize(long size) -- resize the wrapped vector
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCFeatDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F349B0, 53 bytes.
// Identity: slot 1 of retail vftable 0x01301C54 (RTTI class table of this instance); Ego_r.pdb and FableWin.pdb list the member.
// Callees: CFeatDef::CFeatDef() 0x00F344C0, vector<CFeatDef>::resize(n, const CFeatDef&) 0x00F34580, CResource::~CResource 0x009FC550.
// Shape: STLport's one-argument resize(n), expanded; the temporary dies through ~CFeatDef, which is compiler-generated (compgen=1 in both PDBs).
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "stlport/fable_containers.h"
#include "engine/CFeatDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

template void CPersistContext_TransferableVectorOfSubComponents<CFeatDef>::Resize(long);
