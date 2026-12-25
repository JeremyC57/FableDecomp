// CTCTalk::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CTCTalk inlined (destroying DialogueVoice, LastNarrator, then ~CTCBase), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCTalk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E4690, 48 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity: CTCTalk -- proven; evidence: vtable 0x0125FFEC slot 0 (RTTI .?AVCTCTalk@@ : CTCBase); the two CCharString members are Ego_r.pdb DialogueVoice (+0x38) and LastNarrator (+0x30), and 0x00686830 stores the CTCBase vtable 0x0125BE0C.
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies.
// Callees: CCharString::~CCharString 0x0099EAE0 (twice), CTCBase::~CTCBase 0x00686830, operator delete 0x00BFE9BC.
// Shape: no vtable store -- VC7.1 resets the vptr only in user-written destructors, and every destructor between this class
//   and CTCBase is implicit (CTCBase's own one stores its vtable); member destructors run in reverse declaration order.
// TU: VC7.1 writes the function beside the class table. The file of the constructor 0x006E27E0 stores the table; that file is included with no code of its own.
#include "../src/compiled/00/6e/CTCTalk_CTCTalk_006e27e0.cpp"
