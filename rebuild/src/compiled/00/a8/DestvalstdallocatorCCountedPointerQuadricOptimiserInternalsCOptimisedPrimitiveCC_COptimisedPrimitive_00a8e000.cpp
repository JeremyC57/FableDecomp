// CCountedPointer<CTriangleStripifierBase>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCTriangleStripifierBase@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A8E000, 53 bytes. Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
// Name: FableWin.pdb. The callers are the two members TriangleStripifierFast and TriangleStripifierHigh of C3DMeshStripifier (0x00A8E040),
// which Ego_r.pdb gives as CCountedPointer<CTriangleStripifierBase>.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class CTriangleStripifierBase;
template CCountedPointer<CTriangleStripifierBase>::~CCountedPointer();
