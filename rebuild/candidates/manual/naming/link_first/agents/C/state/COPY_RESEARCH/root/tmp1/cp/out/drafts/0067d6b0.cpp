// CPersistContext::TransferVectorOfSubComponents<CBlurredAttitudesDef>(std::vector<CBlurredAttitudesDef>& value) -- binary persist of a vector of
//   def sub-components: a binary load reads the element count, resizes and transfers each element; any other mode writes size() then each element
// Leaf: ??$TransferVectorOfSubComponents@VCBlurredAttitudesDef@@@CPersistContext@@QAEXAAV?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067D6B0, 232 bytes, thiscall `ret 4` (/O2: no frame, `sub eax,2 ; je`, reciprocal-multiply divide by 0x48).
// Flags: (none)
// Identity (proven): (1) Ego_r.pdb / FableWin.pdb hold the template instance ??$TransferVectorOfSubComponents@VCBlurredAttitudesDef@@@CPersistContext@@
//   (TLC's release persist macro drops the name argument: the body checks the pooled empty key 0x0122D70E and returns `ret 4`, as every landed
//   instance of engine/CPersistContext.h's FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS); (2) the element stride is 0x48 (0x38E38E39 /
//   `sar 4` = divide by 72, `add reg,48h`) = sizeof(CBlurredAttitudesDef), and the resize callee 0x0067D610 is the Ego_r
//   std::vector<CBlurredAttitudesDef>::resize(unsigned); (3) the caller is COpinionReactionManagerDef::Transfer 0x00679740 (AttitudeBlur).
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteSLONG 0x00993EB0, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0,
//   std::vector<CBlurredAttitudesDef>::resize(unsigned int) 0x0067D610, the element's virtual Transfer(CPersistContext&) (slot 18, +0x48).
// Port (agent DEF14, 2026-12-06, R522-7; PRIORITY def15, DEF13 NAME_FIXES 1): was a row-local CBlurredAttitudesDef stand-in (18 placeholder
//   virtuals) and a row-local `vector` template, whose resize(long) bound the made-up ?resize@?$vector@VCBlurredAttitudesDef@@@@QAEXJ@Z at
//   0x0067D610. Now the shared CPersistContext.h body on engine/CBlurredAttitudesDef.h (the define set of the TU owner 0x0067C520, so the
//   resize COMDATs this TU instantiates are the owner's: 0x0067D610 one-argument, 0x0067CDD0 two-argument, and the assignment chain they use).
// R1 (def13_ctl ruling 3): Ego_r.pdb + FableWin.pdb mark CBlurredAttitudesDef's default ctor compiler-generated. With the header's declared ctor
//   the resize(n) COMDAT calls ??0 out of line (84 B, NEQ to retail 0x0067D610's 151 B, leaf-referenced); the add-only opt-in
//   FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR hides the declaration, so the implicit ctor is inlined into resize(n) as retail does (and its
//   COMDAT ??0CBlurredAttitudesDef@@QAE@XZ is 0x0067C4D0's form).
// Declared only: CDefClassBase::operator= 0x00431F10 (77 bytes, calls 0x00431F60) and vector<CBlurredAttitudesDef>::erase 0x0067CAD0, which 0x0067CDD0 calls in Fable.exe. An
//   implicit CDefClassBase::operator= gives this unit a second one of 102 bytes with the CResource copy expanded.
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBlurredAttitudesDef.h"
#include "engine/CPersistContext.h"
namespace std {
template<> CBlurredAttitudesDef* vector<CBlurredAttitudesDef>::erase(CBlurredAttitudesDef* first, CBlurredAttitudesDef* last);   // 0x0067CAD0
}
template void CPersistContext::TransferVectorOfSubComponents<CBlurredAttitudesDef>(std::vector<CBlurredAttitudesDef>& value);
