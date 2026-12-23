// COpinionDeedEffectsDef::~COpinionDeedEffectsDef() -- the implicit destructor: WarningText, Reaction, Effects, then ~CParentDefClassBase
// Leaf: ??1COpinionDeedEffectsDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456DC0, 35 bytes, compiled for size.
// Identity: called by the deleting destructor 0x00456DA4. It calls ~vector<CCharString> 0x00414EA0 at +0x64, ~vector<COpinionDeedReactionDef> 0x00453483
//   at +0x54, ~_List_base<COpinionTransientOffset> 0x00450DAB at +0x4C and jumps to ~CParentDefClassBase 0x00430300. No class table is stored: the
//   implicit destructor. Was the free function Dest_val.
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
namespace {   // Fidelity: scaffolding, not retail (never called): one local object makes VC7.1 emit the implicit destructor
void DropOne() { COpinionDeedEffectsDef def; }
}
