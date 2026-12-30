// CMemoryFile::Copy(const CMemoryFile& other) -- copy another memory file's access type, position, length, open flag and pathname, and append its bytes to this buffer
// Leaf: ?Copy@CMemoryFile@@AAEXABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E9760, 76 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (probable): both PDBs carry the private ?Copy@CMemoryFile@@AAEXABV1@@Z; the body is the member-wise copy the landed copy
//   constructor 0x009E99C0 inlines (same stores, same pathname assignment, same append through 0x009E9900).
// Callees: CWideString::operator= 0x0099B7D0, STLport __copy<const unsigned char*, back_insert_iterator<CArray<unsigned char> >,
//   int> 0x009E9900 (__fastcall: hidden result in ecx, first in edx; last, the inserter, the tag, the Distance* on the stack).
//   The PDB name sets spell the copy's output iterator back_insert_iterator<CArray<unsigned char> > (Ego_r _Copy_impl<const
//   unsigned char*, back_insert_iterator<CArray<unsigned char> > >); the landed 0x009E9900 source spells it over vector<unsigned char>.
// Shape: STLport copy -> __copy_aux(__false_type: the inserter is no pointer) -> __copy(first, last, result,
//   random_access_iterator_tag(), (int*)0); the tag temporary and the hidden result share the dead `other` slot.
// Layout: engine/CMemoryFile.h. RTTI (ghidra_out/rtti_bases.tsv): CMemoryFile : CAFile : CBaseClassNonCopyable : CBaseClass, all single-inheritance at 0.
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_COPY_PASS33
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#include "engine/CMemoryFile.h"

void CMemoryFile::Copy(const CMemoryFile& other)
{
    AccessType = other.AccessType;
    Position = other.Position;
    Length = other.Length;
    Opened = other.Opened;
    Pathname = other.Pathname;
    std::copy(other.DataBuffer.begin(), other.DataBuffer.end(), std::back_inserter(DataBuffer));
}
