// operator<(const CSampleRef& a, const CSampleRef& b) -- strict order of two 16-byte sample references (__fastcall)
// Leaf: ??M@YI_NABVCSampleRef@@0@Z
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?LessThanComparator@SEventKey@@SI_NABU1@0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25D50, length 136 bytes.
// Callees: the key's first-word getter @ 0x00C25C60 (`mov eax,[ecx] ; ret`), CSampleRef::GetSample.
// Callers: the 0x00C24780 / 0x00C247C0 `__stdcall` wrappers pass `&x->key` (+0x18) of two records in ecx/edx.
// Shape: a `__fastcall` static (a in ecx, b in edx, plain `ret`). The getter is defined out of line above the
// comparator under `auto_inline(off)`, so VC7.1 knows it only touches eax and keeps b in edx across both calls.
// Key layout: +0 a block pointer (its +4 word is the identity compared for low indices), +4 a reference pointer,
// +8 an index (below 0x8000 = compare the blocks' ids; 0 = compare the references, else the block pointers),
// +0xc the kind.
// Unit (Option S): the function stands in the file of CSampleRef::GetSample 0x00C25C60, with the other operator.
#include "../src/compiled/00/c2/CInputEvent_GetKey_00c25c60.cpp"
