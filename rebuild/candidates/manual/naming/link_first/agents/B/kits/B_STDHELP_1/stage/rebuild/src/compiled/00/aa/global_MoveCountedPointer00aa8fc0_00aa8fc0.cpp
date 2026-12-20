// std::__copy(const CCountedPointer<CChunkedFileChunk>* first, last, CCountedPointer<CChunkedFileChunk>* result, const random_access_iterator_tag&, int*) -- STLport counted copy-assign of a const range: each step the inline CCountedPointer::operator= (release the old count block, adopt and bump the source's), returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA8FC0, oracle length 115 bytes.
// Leaf: ??$__copy@PBV?$CCountedPointer@VCChunkedFileChunk@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCChunkedFileChunk@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// Identity: STLport 4.6 _algobase.h random-access __copy, __fastcall (first in ecx, last in edx, `ret 0Ch`), const source instance.
//   Its caller vector<CCountedPointer<CChunkedFileChunk> >::operator= 0x00AA9330 binds this spelling and emits the same pick-any COMDAT.
// Port (B_STDHELP_1): the row-local Move_CountedPointer stand-in (local CCountedPointer / tag model) is gone; engine/CCountedPointer.h
//   (FABLE_RETAIL_CCOUNTEDPOINTER, as the caller's TU) + stlport/fable_containers.h, one explicit instantiation (pick-any;
//   every COMDAT it shares with 0x00AA9330 is comdat_cmp IDENTICAL).
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CChunkedFileChunk;

template CCountedPointer<CChunkedFileChunk>* FABLE_FASTCALL std::__copy<const CCountedPointer<CChunkedFileChunk>*, CCountedPointer<CChunkedFileChunk>*, int>(
    const CCountedPointer<CChunkedFileChunk>*, const CCountedPointer<CChunkedFileChunk>*, CCountedPointer<CChunkedFileChunk>*, const std::random_access_iterator_tag&, int*);
