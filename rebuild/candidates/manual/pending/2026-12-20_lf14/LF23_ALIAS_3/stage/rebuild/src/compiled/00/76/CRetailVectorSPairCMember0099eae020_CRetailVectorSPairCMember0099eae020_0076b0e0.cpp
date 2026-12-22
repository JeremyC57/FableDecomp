// public: __thiscall std::vector<struct ParticleAndEndPoints, class std::allocator<struct ParticleAndEndPoints>>::~vector<struct ParticleAndEndPoints, class std::allocator<struct ParticleAndEndPoints>>(
// Leaf: ??1?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076B0E0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x007677E0 (CTCObjectAugmentations::AttachAugmentationParticles) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ??1CRetailVector_SPairCMember_0099eae020@@QAE@XZ.
// Model: the caller 0x007677E0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0076B4D0 binds this address as ?CLandscapeBackgroundPatch_dtor_0076b0e0@@YIXPAVCLandscapeBackgroundPatch@@@Z
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CMainGameComponent.h"

template  std::vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> >::~vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> >();
