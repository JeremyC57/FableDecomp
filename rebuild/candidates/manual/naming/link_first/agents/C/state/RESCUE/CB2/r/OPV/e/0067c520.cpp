// CBlurredAttitudesDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor (the implicit
//   ~CBlurredAttitudesDef expanded: Attitudes' storage freed, then ~CParentDefClassBase 0x00430300), operator delete when bit 0 of flags is set
// Leaf: ??_GCBlurredAttitudesDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C520, 70 bytes, thiscall, `ret 4`; slot 0 of ??_7CBlurredAttitudesDef@@6B@ 0x0125B8AC.
// Flags: (none)
// Owner TU (agent DEF13, 2026-12-06, R522-7 PORT; PRIORITY def14 blur, def12_pdcbG ruling 1): the CBlurredAttitudesDef definition TU (retail
//   0x0067C4D0 ctor .. 0x0067D610 resize are one TU's COMDATs). It instantiates vector<CBlurredAttitudesDef>::resize(n) (0x0067D610) and so
//   the two-argument resize (0x0067CDD0), erase (0x0067CAD0), the random-access __copy (0x0067C7E0) and the implicit assignments, and
//   constructs and destroys the default element. Was: FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY (the two-argument resize an undefined
//   reference under no bound spelling) and the declared CDefClassBase / CParentDefClassBase operator=, which gave a 1-instruction-call
//   ??4CBlurredAttitudesDef and a 103-byte __copy. Now the two-argument resize is defined here (retail 0x0067CDD0's 100 bytes) and the
//   assignment chain is the PDBs' implicit one (Ego_r + FableWin: CBlurredAttitudesDef / CParentDefClassBase / CDefClassBase operator=
//   compiler-generated): FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN + FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN, with the CVectorMap member-wise
//   assignment expanded (FABLE_RETAIL_CVECTORMAP_ASSIGN) and STLport's vector operator= called out of line (FABLE_RETAIL_STLP_VECTOR_ASSIGN:
//   0x00431F90 / 0x00471E44, as retail). This TU's COMDATs then equal retail at 0x0067C4D0 (??0), 0x0067C520 (this), 0x0067C490 (??4, 63 B),
//   0x0067C7E0 (__copy, 194 B: the whole chain inlined), 0x0067CAD0 (erase), 0x0067CDD0, 0x0067D610, 0x00430300 / 0x00430370 / 0x004303F0,
//   0x00431ED0 and 0x00431F60. The one NEQ pick-any copy, ??4CDefClassBase@@QAEAAV0@ABV0@@Z (102 B: the implicit CResource copy inlined; retail
//   0x00431F10 is another TU's 77-byte copy that calls 0x00431F60), is symeq-identical (9a72e75e50a5) to the copy the landed std::__copy row
//   0x0067C7E0 already emits: no new variant (NF532-4).
// R1 (agent DEF14, 2026-12-06, def13_ctl ruling 3 follow-up): Ego_r + FableWin mark the default ctor compiler-generated, so the class declares
//   none: the add-only opt-in FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR hides engine/CBlurredAttitudesDef.h's declaration and the row's
//   `CBlurredAttitudesDef::CBlurredAttitudesDef() {}` is gone. The implicit ctor's COMDAT ??0CBlurredAttitudesDef@@QAE@XZ (0x0067C4D0, an Option S
//   thin row of this TU) is emitted by the resize(n) default element. pk_all of this object equals HEAD's line for line (69 lines, every retail
//   address EQ incl. 0x0067C4D0 / 0x0067CDD0 / 0x0067D610; only ??0 changes from a strong definition to the implicit pick-any COMDAT).
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "stlport/fable_containers.h"
enum EOpinionAttitudeType;
#pragma optimize("s", on)
#pragma inline_depth(0)
template<> inline std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector() { }
#pragma inline_depth()
#pragma optimize("", on)
#include "engine/CBlurredAttitudesDef.h"
template void std::vector<CBlurredAttitudesDef>::resize(unsigned int);          // 0x0067D610 (+ 0x0067CDD0, the two-argument resize it calls)
