// QuadricOptimiserInternals::CVertexPairContraction::HasVertex(unsigned long index) -- true when the index is either end (Index1 / Index2)
//   of any sub-contraction in SubContractions (the CArray<CSubContraction> at +4)
// Leaf: ?HasVertex@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC7990, length 72 bytes, thiscall `ret 4`. Shape: the index in edx compared unsigned
//   against size() (re-read each iteration), the pair pointer stepped by 8 in eax, the item in esi.
// Names: Ego_r.pdb / FableWin.pdb ?HasVertex@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NK@Z (the manifest label
//   CList::SetDefaultChild is a propagated forge autoname).
// Unit (Option S, one retail compiland): both PDBs list the QuadricOptimiser members in one object in this order (Ego_r 0x00C603D0
//   RemapIndex, 0x00C60420 HasVertex, ..., 0x00C609F0 ContainsAllVertices; FableWin 0x034C1E80 / 0x034C1F10 / 0x034C1F90 / 0x034C2450
//   CleanUp). Retail ContainsAllVertices 0x00AC7A90 calls HasVertex with ecx never reloaded: VC7.1 relies on the register use of a
//   same-TU NON-inline body (a pick-any inline body, even compiled first, gives the ecx reload). So this file holds both bodies in retail
//   order, HasVertex strong as in retail, and row 0x00AC7A90 is a thin row that includes it.
// B3 (group 2 wrong binding): was ?Contains@CPairList_00ac7990@@QAE_NPAX@Z over a local model while 0x00AC7A90 defined the PDB spelling
//   strongly in its own TU.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the _Rb_global<bool>::_M_increment copy as the size-built 0x004292C0
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_HASVERTEX
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

// 0x00AC7990
bool CVertexPairContraction::HasVertex(unsigned long index)
{
    for (unsigned long i = 0; i < SubContractions.size(); ++i) {
        if (SubContractions[i].Index1 == index || SubContractions[i].Index2 == index)
            return true;
    }
    return false;
}

// 0x00AC7A90 (thin row QuadricOptimiserInternalsCVertexPairContraction_ContainsAllVertices_00ac7a90.cpp): the STLport set walk from
//   Begin() to End(), the first index HasVertex rejects returns false.
bool CVertexPairContraction::ContainsAllVertices(const CIndexList& vertices)
{
    for (std::set<unsigned long>::iterator it = vertices.Begin(); it != vertices.End(); ++it) {
        if (!HasVertex(*it))
            return false;
    }
    return true;
}

}
