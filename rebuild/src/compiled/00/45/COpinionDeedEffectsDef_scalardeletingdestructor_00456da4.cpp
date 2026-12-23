// COpinionDeedEffectsDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor
// Leaf: ??_GCOpinionDeedEffectsDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456DA4, 28 bytes, compiled for size.
// Identity: slot 0 of the class table 0x01233E54. It calls the destructor 0x00456DC0. Was a free __fastcall function.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FALSE_TAG_POD                  // with the next line: the copy of the range insert is that of its home 0x00471C19
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_BUY_FROM_SELLER_LIST_INSERT_PASS30
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_COPINIONDEEDEFFECTSDEF_IMPLICIT_COPY_AND_DTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#include "engine/COpinionDeedReactionDef.h"
#include "engine/COpinionDeedEffectsDef.h"
// the copy constructor below copies WarningText; its vector copy constructor 0x007ACEA0 is declared as instantiated elsewhere, so that the object holds no copy that differs from the home
extern template std::vector<CCharString>::vector(const std::vector<CCharString>&);
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 emit the class table and with it the deleting destructor (this row), through the implicit copy constructor
void CopyOne(const COpinionDeedEffectsDef& one) { delete new COpinionDeedEffectsDef(one); }
}
