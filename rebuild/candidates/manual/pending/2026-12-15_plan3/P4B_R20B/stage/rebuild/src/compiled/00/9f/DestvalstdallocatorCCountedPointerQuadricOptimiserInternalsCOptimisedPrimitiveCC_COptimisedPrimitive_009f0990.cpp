// CCountedPointer<CCodeSectionManager>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCCodeSectionManager@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F0990, 53 bytes, no retail caller (the unreferenced out-of-line COMDAT copy the lib_code_section_manager TU emits).
//   Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, P4B_R13A single-T kind): T from FableWin.pdb's .\Debug\lib_code_section_manager.obj module stream,
//   which lists exactly one ~CCountedPointer<T> whose T has no placed retail copy (ordinal 138); the retail TU (agree_pdb anchors of that
//   module on both sides, nearest 0x009F05A0 (ordinal 5, CCodeSectionManager::RegisterSection) and 0x009F13C0 (ordinal 33, ??0?$map@KUCSectionDesc@CCodeSectionManager@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@4@@std@@QAE@XZ)) holds exactly one placeholder copy: single T, count-equal.
//   Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class CCodeSectionManager;
template CCountedPointer<CCodeSectionManager>::~CCountedPointer();
