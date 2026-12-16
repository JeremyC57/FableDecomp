// CCountedPointer<CFileInstaller>::Reset(CFileInstaller* data) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Leaf: ?Reset@?$CCountedPointer@VCFileInstaller@@@@QAEXPAVCFileInstaller@@@Z
// Name fix (PLAN3 S1_01): FableWin.pdb ?Reset@?$CCountedPointer@VCFileInstaller@@@@QAEXPAVCFileInstaller@@@Z (one PDB name set); was the stand-in CCountedPointer_00403630::Reset(void*) with a local count-block model.
//   Now engine/CCountedPointer.h's default Reset, explicitly instantiated (the S2_CVR / 0x00AECCC0 recipe): ReleaseData expanded,
//   Data = data, the count block re-reads Data through `this`. FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the ReleaseData COMDAT
//   this TU also emits match its home 0x00403D70; DELETEDATA_DECL_ONLY leaves the stored deleter 0x00403630 external.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00403DB0, oracle length 103 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Our counted pointer is two words: the object and a 12-byte count block shared by every pointer to that
// object (reference count, the per-type deleter, and the object the deleter is given). Reset() is the
// assignment primitive: if we currently share a block we drop our reference, and when that was the last
// one we run the deleter on the object and free the block. Then we adopt the new object, allocating a
// fresh block with a count of one for it; a null object leaves the pointer empty. If the block
// allocation fails the object is held without a block and will never be deleted by us. This
// instantiation's deleter is the routine at 0x00403630.
//
// Matching: the block pointer is re-read after the decrement (the count is touched through a
// reference); operator new @ 0x00BFEA1A is null-checked, delete @ 0x00BFE9BC; the new block takes the
// object re-read through `this` ([esi]), not the argument. One of 121 bodies of this shape.
// Naming (NF282, 2026-11-22): the count block's deleter 0x00403630 now binds its PDB spelling ?DeleteData@?$CCountedPointer@VCFileInstaller@@@@SIXPAX@Z (FableWin.pdb name set;
//   retail stores 0x00403630 as the count block's DeleteFunc here), declared by the shared engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (only its
//   address is stored here, T is only declared); was the free stand-in ?Destroy_00403630@@YIXPAX@Z. Object otherwise unchanged.
// Count block shared by all pointers to one object.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CFileInstaller;

template void CCountedPointer<CFileInstaller>::Reset(CFileInstaller*);
