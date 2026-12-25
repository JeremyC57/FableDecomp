// `dynamic initializer for 'CAnimationEntry::RegisteredComponentsByToken'' -- constructs the static map CAnimationEntry::RegisteredComponentsByToken
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x0121AE40, 60 bytes; registers the atexit destructor 0x012290C0 with _atexit 0x004012BC. The static is at 0x013B8C1C
//   (12 bytes, STLport _Rb_tree): the header node of 0x18 bytes from malloc, the node count zeroed, the header coloured red and linked to itself.
// Name: Ego_r.pdb `dynamic initializer for 'CAnimationEntry::Registered...'` (engine/CAnimationEntry.h); the landed callers of 0x013B8C1C bind the
//   static as ?RegisteredComponentsByToken@CAnimationEntry@@2V?$map@VCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@...
// Initializer / atexit pair unit: the row 0x012290C0 (_$E2) includes this file.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/CAnimationEntry.h"
std::map<CCharString, CIVCountedPointer<CAnimComponentBase> > CAnimationEntry::RegisteredComponentsByToken;
