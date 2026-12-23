// COpinionDeedEffectsDef::COpinionDeedEffectsDef() -- the base, the class table, the Effects list, the two vectors
// Leaf: ??0COpinionDeedEffectsDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456D69, 53 bytes, compiled for size.
// Identity: stores the class table 0x01233E54 (RTTI .?AVCOpinionDeedEffectsDef@@); called by COpinionDeedEffectsDef::Alloc 0x0045E53C. The list base
//   constructor 0x00450D90 is called, the two vectors are cleared in place.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_COPINIONDEEDEFFECTSDEF_IMPLICIT_COPY_AND_DTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#include "engine/COpinionDeedReactionDef.h"
#include "engine/COpinionDeedEffectsDef.h"
#pragma optimize("s", on)
COpinionDeedEffectsDef::COpinionDeedEffectsDef()
{
}
