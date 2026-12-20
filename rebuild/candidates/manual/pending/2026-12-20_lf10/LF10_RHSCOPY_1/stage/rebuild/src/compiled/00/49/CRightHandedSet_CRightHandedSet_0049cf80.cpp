// CRightHandedSet::CRightHandedSet(const CRightHandedSet& other) -- copy constructor: Up and Forward memberwise (six dwords)
// Leaf: ??0CRightHandedSet@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049CF80, 24-byte memberwise copy.
// Identity (proven, chunk c675): the by-value CRightHandedSet copy in CTCInventoryItem::GetRHSetFromOrientation 0x005D8EF0 (and the
//   landed callers that bind ??0CRightHandedSet@@QAE@ABV0@@Z) reaches this address; Ego_r.pdb CRightHandedSet {C3DVector Up +0,
//   Forward +0xC}, 24 bytes.
// Naming wave 17: landed as CNearestBuildingWithProperty's copy constructor (six int members m0..m5); respelled on the PDB class
//   (name-only: the bytes are unchanged).
// Home (rule 3, kit LF10_RHSCOPY_1): retail's copy constructor is inline. CVector<CTCShop::GoodsPlace>::push_back 0x00778210 copies the two
//   members in place (0x0077821C..0x00778252), while 20 call sites reach this address out of line (0x005D8F0A..0x005D8FBA x12, 0x007BD3EC /
//   0x007BD59E / 0x007BD626 / 0x007BD6C9, 0x00832A57, 0x008715CF / 0x0087168D, 0x00871C3A), so this body is the pick-any COMDAT the linker
//   kept. It was a strong out-of-line definition here, which clashed (LNK2005) with the 12 landed rows that emit the same pick-any copy
//   (comdat_cmp IDENTICAL, EQ to retail's 43 bytes). The body comes from the shared header's inline copy constructor
//   (FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26); the helper below is construction scaffolding that makes this unit emit the COMDAT.
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE        // GetRight declared only (0x0049CE00): the unit needs no C3DVector cross product
#include "engine/CRightHandedSet.h"

// Construction scaffolding (rule 3 home helper): the out-of-line copy call makes VC7.1 emit the inline copy constructor's COMDAT in
//   this unit; the helper is file-local and references only the home.
namespace {
CRightHandedSet* CopyOne(const CRightHandedSet& other)
{
    return new CRightHandedSet(other);
}
}
