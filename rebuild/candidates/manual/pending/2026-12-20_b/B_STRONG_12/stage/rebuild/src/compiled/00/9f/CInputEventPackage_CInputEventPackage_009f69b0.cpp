// CInputEventPackage::CInputEventPackage(const CInputEventPackage&) -- memberwise copy construction of a recorded input
//   package: the Events vector (its out-of-line copy constructor), TimeStamp, the 16-byte Checksum, MousePos, JoystickPos
// Leaf: ??0CInputEventPackage@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F69B0, length 79 bytes, `ret 4`, returns this.
// Identity: Ego_r.pdb CInputEventPackage = {vector<CInputEvent> Events, long TimeStamp, CChecksum Checksum (16 bytes),
//   C2DVector MousePos, C2DVector JoystickPos} -- with the retail 12-byte vector exactly the +0 / +0xC / +0x10 / +0x20 /
//   +0x28 copies here (0x30 bytes; the PDB's 52 has the 16-byte Dinkumware vector). The callee 0x009F66A0 is the
//   vector<CInputEvent> COPY CONSTRUCTOR (zeroes the three words, allocates n * 0x34, copy-constructs each CInputEvent
//   through 0x009E4850), not an operator=, and every caller is a placement construction: vector<CInputEventPackage>::
//   push_back 0x009F6FE0 (`if (finish) T(finish, x) ; finish += 0x30`), the insert paths 0x009F6AC0 / 0x009F6ED0; Ego_r.pdb
//   instantiates _Construct<CInputEventPackage, const CInputEventPackage&>. So this is the copy constructor, not the
//   catalog's "CDefWithRecords_009f69b0::operator=" or the manifest's CAugmentationDef::operator=. FINDINGS chunk 414.
// Callees: vector<CInputEvent>::vector(const vector&) 0x009F66A0.
// Form: the implicit copy constructor of the shared class (both PDBs flag it as compiler-generated).
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
// scaffolding, not retail: this instantiation only makes the compiler emit the constructor
template void std::_Construct<CInputEventPackage, CInputEventPackage>(CInputEventPackage*, const CInputEventPackage&);
