// QuadricOptimiserInternals::CContractionReference::operator=(const CContractionReference& other) -- the compiler-generated member-wise assignment: the counted CVertexPairContraction pointer is re-pointed (CCountedPointer::operator=: add a reference to the new block, release the old one), then SubIndex is copied
// Leaf: ??4CContractionReference@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD1FC0, length 80 bytes, `ret 4`. Callers: UpdatePairContractions 0x00ACA450 (0x00ACA510)
//   and PerformSubContraction 0x00ACCBF0 (0x00ACCE49).
// Name: FableWin.pdb 0x034C0C40 ??4CContractionReference@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z; FableWin TPI field list 0x72BAE
//   marks operator= `public compiler-generated` (account B's B12A record), so the class declares none.
// Callees: the block's DeleteFunc (CCPPointerInfo +4, data in ecx), operator delete 0x00BFE9BC (CCountedPointer::operator= inline).
// Model (NFB10 run quad): the shared engine/QuadricOptimiserTypes.h CContractionReference (Ego_r.pdb: CCountedPointer
//   <CVertexPairContraction> Contraction +0, unsigned long SubIndex +8; FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION) with its implicit
//   copy assignment, replacing the local class with a user-declared operator=. The emission helper below assigns one reference to another,
//   which makes VC7.1 emit the implicit ??4 COMDAT (landed precedents 0x00AD7050, 0x0075BA30).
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

// Emission helper (not a retail function): forces the out-of-line implicit CContractionReference::operator=.
void AssignContractionReference(CContractionReference& to, const CContractionReference& from)
{
    to = from;
}

}
