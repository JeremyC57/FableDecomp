// CCountedPointer<CScriptThing>::CCountedPointer(const CCountedPointer&) -- copy a counted pointer
// Leaf: ??0?$CCountedPointer@VCScriptThing@@@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00704430, 25 bytes. Callees: none.
//
// Copies Data and Info from the source and, when there is a count block, takes a reference on it; returns this
// (engine/CCountedPointer.h copy constructor). The catalog's CopyCtor placeholder describes the same body.
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x018F0A10 ??0?$CCountedPointer@VCScriptThing@@@@QAE@ABV0@@Z (one PDB set); the retail
//   callers bind 0x00704430 under it (link probe wrong binding: they bound the pick-any copy in 0x00704860; reloc_bindings witness 0x00CF68C0).
//   Was the stand-in pointee CUnprovenPointee_00704430.
#include "engine/CCountedPointer.h"
class CScriptThing;
template CCountedPointer<CScriptThing>::CCountedPointer(const CCountedPointer<CScriptThing>&);
