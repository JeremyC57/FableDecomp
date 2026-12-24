// std::uninitialized_fill_n<COpinionDeedReactionDef*, unsigned int, COpinionDeedReactionDef >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAVCOpinionDeedReactionDef@@IV1@@std@@YIPAVCOpinionDeedReactionDef@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479875, 38 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<COpinionDeedReactionDef>::_M_fill_insert 0x00479630, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
// Copy constructor: ??0COpinionDeedReactionDef@@QAE@ABV0@@Z 0x00471F60, called out of line.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/COpinionDeedReactionDef.h"
template COpinionDeedReactionDef* std::uninitialized_fill_n<COpinionDeedReactionDef*,unsigned int,COpinionDeedReactionDef >(COpinionDeedReactionDef*, unsigned int, const COpinionDeedReactionDef&);
