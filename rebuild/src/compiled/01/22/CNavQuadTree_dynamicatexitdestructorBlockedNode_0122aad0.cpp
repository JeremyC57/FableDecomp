// `dynamic atexit destructor for 'CNavQuadTree::BlockedNode'' -- the implicit ~CNavBlockedQuadTreeNode on the static node: the inline
// ~CANavQuadTreeNode (it stores the class table 0x0129CBBC of CANavQuadTreeNode), then ~CBaseClassNonCopyable 0x0099A300 as the tail jump
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AAD0, 20 bytes, registered with atexit by the dynamic initializer 0x012243D0.
// Identity: Ego_r.pdb / FableWin.pdb `dynamic atexit destructor for 'CNavQuadTree::BlockedNode'` (undecorated; the VS2010 builds name
//   it ??__F). VC7.1 emits the atexit destructor of a static as the TU-local `_$E2`, beside the initializer `_$E1`, in the TU that
//   defines the static, so this function is produced by 0x012243D0's translation unit (its initializer pushes 0x0122AAD0 to _atexit),
//   included below with no code of its own (the Option S thin-row pattern, nf251 / NF422).
// Naming kit n11: was a free function under the propagated manifest label
//   ?Cons_val_std_allocator_std_pair_EHeroMorphType_CParticleMorphs_CEntry_std_pair_EHeroMorphType_CParticleMorphs_CEntry_std_pair_enum_EHeroMorphType_class_CParticleMorphs_CEntry_const@@YIXXZ
//   (no relation to CParticleMorphs); the compiler's own spelling is `_$E2`.
#include "../src/compiled/01/22/CNavQuadTree_EBlockedNode_012243d0.cpp"
