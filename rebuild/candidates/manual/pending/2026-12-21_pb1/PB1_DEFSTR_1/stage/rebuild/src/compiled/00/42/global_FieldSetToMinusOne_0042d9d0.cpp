// Leaf: ??0CDefString@@QAE@XZ
// Name fix (PB1, kit PB1_DEFSTR_1): self respelt from ?SetToMinusOne@C@@QAEPAU1@XZ to the Ego_r.pdb + FableWin.pdb spelling
//   ??0CDefString@@QAE@XZ that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row emits the body
//   from the copy owner 0x0042D9E0's own declarations as the pick-any COMDAT through the address-of helper (rule-3 inline + address-of
//   home); comdat_cmp IDENTICAL to 0x0042D9E0's copy, grade MATCH.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PDCB_TYPED_MEMBERS
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include <new>
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"
namespace {
class __declspec(novtable) TDefClassBaseUse : public CParentDefClassBase {
public:
    TDefClassBaseUse();
};
}

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x0042D9D0 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
CDefString* ConstructOne()
{
    return new CDefString();
}
#pragma inline_depth()
}