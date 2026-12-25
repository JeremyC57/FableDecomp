// PKCTRList<CResourceWorld>::GetFirst() -- the list's first item: asks its container implementation (+4) for its first item (container slot 11)
// Leaf: ?GetFirst@?$PKCTRList@UCResourceWorld@@@@UAEPAUCResourceWorld@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AEB0, 8 bytes, thiscall, a tail call: `mov ecx, [ecx+4] ; mov eax, [ecx] ; jmp [eax+0x2c]`;
//   split from the 72-byte gap-scan row 0x00C2AEB0 (five 8-byte forwarders 16 bytes apart, int3 padding between).
// Identity (descriptive; libpk has no PDB or RTTI): slot 11 of the abstract list vtable 0x012B41D0 (cell 0x012B41FC: slots 0..3 _purecall,
//   slot 4 its deleting destructor), the PKCTRList instance whose slot-11 forwarder this copy is; the concrete lists
//   0x012B42B0, 0x012B42F8, 0x012B43D0, 0x012B4418, 0x012B51F0, 0x012B5238 inherit it unchanged (their own cells at the same slot). The body reads
//   container slot 11 (+0x2C) of the +4 implementation, the landed PKCContainer GetFirst; the class family, slot map and
//   name evidence are in libpk/PKCTRList.h. Every list instance has its own copy of the five forwarders 0x2C / 0x30 / 0x24 /
//   0x10 / 0x28 (slots 11..15, 29 instances), byte-identical copies: one template instance per item type.
// Naming (kit C_PKLISTS_2): the self was ?GetFirst@?$PKCTRList@VCUnprovenListItem_012b41d0@@@@UAEPAVCUnprovenListItem_012b41d0@@XZ.
#include "libpk/PKCTRList.h"

struct CResourceWorld;           // the item type of this list instance (descriptive; the list is told by its abstract vtable)

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CResourceWorld* PKCTRList<CResourceWorld>::GetFirst();