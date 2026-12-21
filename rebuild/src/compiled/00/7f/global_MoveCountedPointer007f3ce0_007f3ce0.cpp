// class CCountedPointer<class CTCLightningNode::CLightningBranch> * __fastcall std::__copy<class CCountedPointer<class CTCLightningNode::CLightningBranch> *, class CCountedPointer<class CTCLightningNode
// Leaf: ??$__copy@PAV?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F3CE0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x007F3E90 (CTCLightningNode::CLightningBranch>>>::erase) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Move_CountedPointer_007f3ce0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z.
// Model: the caller 0x007F3E90's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCLightningNode.h"
template CCountedPointer<CTCLightningNode::CLightningBranch> * __fastcall std::__copy<CCountedPointer<CTCLightningNode::CLightningBranch> *, CCountedPointer<CTCLightningNode::CLightningBranch> *, int>(CCountedPointer<CTCLightningNode::CLightningBranch> *, CCountedPointer<CTCLightningNode::CLightningBranch> *, CCountedPointer<CTCLightningNode::CLightningBranch> *, std::random_access_iterator_tag const &, int *);
