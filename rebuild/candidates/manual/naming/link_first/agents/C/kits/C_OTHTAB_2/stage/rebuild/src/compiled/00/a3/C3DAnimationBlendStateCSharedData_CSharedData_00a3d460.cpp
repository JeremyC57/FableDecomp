// C3DAnimationBlendState::CSharedData::~CSharedData() -- release the counted data pointer (+0x18/+0x1c), destroy and free the blend-entry vector (+0x0c), release the intrusive owner pointer (+0x08), then the CIVCountedPointeeBase part
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3D460, length 129 bytes. Called only by the deleting dtor 0x00A3D440
// (slot 0 of vtable 0x0129D1F8 = C3DAnimationBlendState::CSharedData per rtti-vtables.tsv).
// Callees: operator delete @ 0x00BFE9BC (counted block), free @ 0x00BFEA14 (vector storage), element virtual dtor (slot 0, flag 0),
// owner virtual slot 1 (release at zero count); base vtable 0x012354D0 restored at the end.
// Shape: the implicit destructor (compiler-made in Ego_r.pdb and FableWin.pdb), so no store of its own class table; the order is SkeletalMorph, CombinationBlends, BaseAnimation, base.
// Leaf: ??1CSharedData@C3DAnimationBlendState@@UAE@XZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA_ACCESS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SKELETALMORPH_POINTER_SIZE_BODY
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/C3DAnimationBlendState.h"

// Emission harness (not retail code, not graded): destroying the object by name makes VC7.1 emit the out-of-line implicit destructor.
void* CreateOne()   // Fidelity: scaffolding, not retail; a use of the constructor, so that the compiler writes the class table, the deleting destructor 0x00A3D440 and the destructor
{
    return new C3DAnimationBlendState::CSharedData;
}
