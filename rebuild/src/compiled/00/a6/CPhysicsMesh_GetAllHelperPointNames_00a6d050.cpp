// CPhysicsMesh::GetAllHelperPointNames(std::vector<CCharString>& names) const -- reserve room for every helper point (20-byte {name, point} records of the HelperPoints map at +0x10) and append each one's name through a for_each functor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6D050, length 63 bytes.
// Identity: the catalog label "GetAllDummyObjectNames" is propagated from the twin at 0x00A6D090.
// Retail CPhysicsMesh keeps the PDB member order with 12-byte vectors (HelperPoints +0x10,
// DummyObjects +0x20, TotalFaceIndices +0x30, NavigationLines +0x48, RootSegment +0xB4, all
// confirmed by this chunk's bodies); Ego_r.pdb has GetAllHelperPointNames immediately before
// GetAllDummyObjectNames, as here.
// Callees: vector<CCharString>::reserve(unsigned long) @ 0x004BA7A0 (manifest label
// "CCombatWheel_Resize" is a propagated name), the SGI `for_each<const SHelperPoint*, CAddName>`
// @ 0x00A72EE0 (`__fastcall`: the functor result's hidden pointer in ecx, `first` in edx, `last` and
// the by-value functor on the stack; its body push_backs each record's leading CCharString).
// Shape: the record count is the byte difference times 0x66666667 with `sar edx,3` (= / 20); the
// discarded functor result is homed in the dead `names` argument slot (`lea ecx,[esp+14h]`), which
// needs the functor to have a user constructor (hidden-pointer return) and no user copy constructor
// (it is pushed as a plain dword). Arguments right to left: `last` loaded before `first`.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a6d050 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAllHelperPointNames@CPhysicsMesh@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Flags: /Gr /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_CPAIR_TO_SINGLE_FIRST_PASS33
#include "engine/CPhysicsMesh.h"
namespace std {
template<class I,class Function> Function __fastcall for_each(I first,I last,Function function);
}
void CPhysicsMesh::GetAllHelperPointNames(std::vector<CCharString>& names) const
{
    names.reserve(HelperPoints.size());
    std::for_each(HelperPoints.begin(),HelperPoints.end(),CPairToSingleFirst<std::vector<CCharString> >(names));
}
