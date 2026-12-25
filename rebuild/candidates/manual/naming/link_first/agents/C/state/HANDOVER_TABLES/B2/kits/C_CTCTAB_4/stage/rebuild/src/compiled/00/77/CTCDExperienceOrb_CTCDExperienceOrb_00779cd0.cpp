// CTCDExperienceOrb::~CTCDExperienceOrb() -- experience-orb driver dtor: reset the experience def pointer, then the member def pointer and ~CTCBase
// Leaf: ??1CTCDExperienceOrb@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00779CD0.
// Identity: Ego_r.pdb ??1CTCDExperienceOrb@@UAE@XZ; FableWin.pdb ?Reset@?$CDefPointer@$$CBVCExperienceDef@@@@ shows the user body
//   resets the def pointer (Reset(0)); overlay FABLE_RETAIL_CDEFPOINTER_RESET gives CDefPointer::Reset its inline body.
// Shape: `PDef.Reset(0);` then the member def pointer and ~CTCDriverBase (5 grades: Release+zero also matched, three variants differed).
// TU: the function stands in the file of the constructor 0x00779CA0; that file is included with no code of its own.
#include "../src/compiled/00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779ca0.cpp"
