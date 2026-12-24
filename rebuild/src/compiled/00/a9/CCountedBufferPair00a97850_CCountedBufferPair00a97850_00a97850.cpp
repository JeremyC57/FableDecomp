// N3DPrimitive::CTriangleList::~CTriangleList() -- free the storage of StripIndices (+0x14) and of Triangles (+0x08), each when held, then the
//   CIVCountedPointeeBase base's table
// Leaf: ??1CTriangleList@N3DPrimitive@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A97850, length 43 bytes.
// Callees: free @ 0x00BFEA14 twice. It stores only the table of the base, 0x012354D0 CIVCountedPointeeBase, and none of its own class.
// Identity: the only caller is the scalar deleting destructor 0x00A97830, slot 0 of the class table 0x0129DF7C, whose type descriptor names
//   N3DPrimitive::CTriangleList; FableWin.pdb lists the destructor under this name. Both PDBs flag it compgen=1: the compiler wrote it, so the class
//   declares none here and the function is a pick-any COMDAT, as in retail.
// Layout: the members of the landed unit 0x00A90900, which creates the class (Ego_r.pdb, FableWin.pdb).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CArray.h"
#include "engine/C3DTriangle2.h"
namespace N3DPrimitive {
class CTriangleList : public CIVCountedPointeeBase {                 // vtable 0x0129DF7C, 0x20 bytes
public:
    CTriangleList() { }
private:
    CArray<C3DTriangle2>   Triangles;      // +0x08
    CArray<unsigned short> StripIndices;   // +0x14
};
}
namespace {
// Fidelity: scaffolding, not retail: makes this object hold the class table, and with it the destructor. File-local; never called.
void EmitTriangleListDestructor(void* where)
{
    new (where) N3DPrimitive::CTriangleList;
}
}
