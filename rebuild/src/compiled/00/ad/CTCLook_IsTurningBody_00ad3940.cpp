// QuadricOptimiserInternals::CIndexList::AddIndex(unsigned long index) -- insert one index into the list's set (out of line), the returned pair dropped
// Leaf: ?AddIndex@CIndexList@QuadricOptimiserInternals@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD3940, length 24 bytes, thiscall `ret 4`; it never writes eax.
// Name: FableWin.pdb 0x034C2420 ?AddIndex@CIndexList@QuadricOptimiserInternals@@QAEXK@Z (one PDB). Evidence for this address: this is passed on
//   unchanged as the _Rb_tree<unsigned long> of set<unsigned long>, the only member of CIndexList; it stands between CIndexList::Clear 0x00AD3900 and
//   map<unsigned long, float>'s constructor 0x00AD3960 of the same unit; void(unsigned long) is what the bytes read and return. The earlier label
//   CTCLook::IsTurningBody had no evidence (retail has no caller, and the bytes return no bool).
// Callee: _Rb_tree<unsigned long, ...>::insert_unique 0x00514C10.
// Model: the shared engine/QuadricOptimiserTypes.h inline CIndexList::AddIndex. The emission helper below takes its address, which makes
//   VC7.1 emit the inline member's COMDAT.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include <new>
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

// Emission helper (not a retail function): forces the out-of-line COMDAT of the inline CIndexList::AddIndex.
typedef void (CIndexList::*CIndexListAddIndex)(unsigned long);
CIndexListAddIndex IndexListAddIndexAddress()
{
    return &CIndexList::AddIndex;
}

}
