// CTCDExperienceOrb::`scalar deleting destructor'(unsigned int) -- own vtable, release the experience def (twice: the body's
// reset and the member destructor), the CTCBase destructor, then the flag-tested operator delete
// Leaf: ??_GCTCDExperienceOrb@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077ACE0, length 93 bytes. CTCDExperienceOrb vtable 0x0126ABFC.
// Callees: the def's virtual slot 1 (destroy at a zero count), CTCBase::~CTCBase @ 0x00686830, operator delete @ 0x00BFE9BC.
// Shape: the destructor body assigns `PDef = 0` (the CDefPointer release with its inner zero store plus the assignment's
// unconditional zero store), then the PDef member destructor runs the same release again on the re-read member. The
// release, the assignment, the member destructor and the virtual destructor are `__forceinline` (else the deleting
// destructor collapses to `call ??1 ; delete`); a `new` factory pulls the vtable and the ??_G into the TU.
// TU: VC7.1 writes the function beside the class table. The file of the constructor 0x00779CA0 stores the table; that file is included with no code of its own.
#include "../src/compiled/00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779ca0.cpp"
