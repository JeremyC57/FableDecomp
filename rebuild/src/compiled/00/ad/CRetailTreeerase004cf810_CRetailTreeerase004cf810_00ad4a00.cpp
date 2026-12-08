// QuadricOptimiserInternals::CIndexList::~CIndexList() -- the compiler-generated destructor: the Indices set<unsigned long> is cleared (out-of-line _M_erase of the root, header reset) and its header node freed
// Leaf: ??1CIndexList@QuadricOptimiserInternals@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD4A00, oracle length 66 bytes.
// Name: FableWin.pdb 0x034C00E0 ??1CIndexList@QuadricOptimiserInternals@@QAE@XZ (one PDB: Ego_r has no out-of-line copy); was the
//   made-up ??1CRetailTree_erase004cf810@@QAE@XZ (account B's acctB_b12ab8 request, NFB10 run quad). Only caller:
//   PerformSubContraction 0x00ACCBF0 (0x00ACD0D1, FableWin 0x034CA392 destroys the local facelist there).
// Callees: _Rb_tree<unsigned long, unsigned long, _Identity, less, allocator>::_M_erase 0x004CF810, free 0x00BFEA14.
// Model: the shared engine/QuadricOptimiserTypes.h CIndexList (Ego_r.pdb: one member, set<unsigned long> Indices) keeps its implicit
//   destructor (none is user-declared in the PDB type records); the emission helper below destroys a CIndexList by its qualified
//   destructor name, which makes VC7.1 emit the out-of-line implicit ??1 COMDAT (landed precedent 0x006F2FD0).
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

// Emission helper (not a retail function): forces the out-of-line implicit ~CIndexList.
void DestroyIndexList(CIndexList* list)
{
    list->CIndexList::~CIndexList();
}

}
