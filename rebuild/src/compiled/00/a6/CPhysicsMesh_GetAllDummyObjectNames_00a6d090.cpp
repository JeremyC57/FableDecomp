// CPhysicsMesh::GetAllDummyObjectNames(std::vector<CCharString>& names) const -- reserve room for every dummy object (56-byte {name, object} records of the DummyObjects map at +0x20) and append each one's name through a for_each functor
// Leaf: ?GetAllDummyObjectNames@CPhysicsMesh@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6D090, length 65 bytes.
// Identity: Ego_r.pdb `?GetAllDummyObjectNames@CPhysicsMesh@@QBEXAAV?$vector@VCCharString@@...@Z`;
// retail CPhysicsMesh keeps the PDB member order with 12-byte vectors (DummyObjects at +0x20).
// Callees: vector<CCharString>::reserve(unsigned long) @ 0x004BA7A0 (manifest label
// "CCombatWheel_Resize" is a propagated name), the SGI `for_each<const SDummyObject*, CAddName>`
// @ 0x00A72F40 (`__fastcall`: the functor result's hidden pointer in ecx, `first` in edx, `last` and
// the by-value functor on the stack; its body push_backs each record's leading CCharString).
// Shape: the twin of GetAllHelperPointNames (0x00A6D050); the record count is the byte difference
// times 0x92492493 plus the difference, `sar edx,5` (= / 56); the discarded functor result is
// homed in the dead `names` argument slot (`lea ecx,[esp+14h]`), which needs the functor to have a
// user constructor (hidden-pointer return) and no user copy constructor (pushed as a plain dword).
// Model: the shared engine/CPhysicsMesh.h, form of the twin 0x00A6D050.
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
#define FABLE_RETAIL_CPHYSICSMESH_GETALLDUMMYOBJECTNAMES
#include "engine/CPhysicsMesh.h"
namespace std {
template<class I,class Function> Function __fastcall for_each(I first,I last,Function function);
}

void CPhysicsMesh::GetAllDummyObjectNames(std::vector<CCharString>& names) const
{
    names.reserve(DummyObjects.size());
    std::for_each(DummyObjects.begin(),DummyObjects.end(),CPairToSingleFirst<std::vector<CCharString> >(names));
}
