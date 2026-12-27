// CArray<CCharString>::~CArray() -- destroys every string, then releases the block
// Leaf: ??1?$CArray@VCCharString@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00414EF0.
// Name: both PDB name sets. Its landed caller is C3DAnimationBuilder's deleting destructor 0x00AB3550, for the member at +0x04, which
// Ego_r.pdb gives as AddedBonePrefixes, CArray<CCharString>.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#include "engine/CArray.h"
#include "fable_string.h"

template CArray<CCharString>::~CArray();
