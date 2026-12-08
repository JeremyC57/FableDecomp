// QuadricOptimiserInternals::CIndexList::Clear() -- empty the index set: when it holds nodes, erase them from the root (out of line), reset the header's links and zero the count
// Leaf: ?Clear@CIndexList@QuadricOptimiserInternals@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD3900, length 51 bytes.
// Name: FableWin.pdb 0x034CA590 ?Clear@CIndexList@QuadricOptimiserInternals@@QAEXXZ (one PDB); was the made-up
//   ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (account B's acctB_b12ab8 request, NFB10 run quad). Only caller: PerformSubContraction
//   0x00ACCBF0 (0x00ACCCED = FableWin 0x034C9EBB vertex1.FaceList.Clear()).
// Callee: _Rb_tree<unsigned long, unsigned long, _Identity, less, allocator>::_M_erase 0x004CF810 (set<unsigned long>::clear expanded).
// Model: the shared engine/QuadricOptimiserTypes.h inline CIndexList::Clear() (B's FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION opt-in);
//   retail keeps it out of line. The emission helper below takes its address, which makes VC7.1 emit the inline member's COMDAT.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

// Emission helper (not a retail function): forces the out-of-line COMDAT of the inline CIndexList::Clear.
typedef void (CIndexList::*CIndexListClear)();
CIndexListClear IndexListClearAddress()
{
    return &CIndexList::Clear;
}

}
