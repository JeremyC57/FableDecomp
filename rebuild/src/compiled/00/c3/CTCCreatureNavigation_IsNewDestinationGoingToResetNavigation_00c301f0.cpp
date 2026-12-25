// PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::FindByKey -- asks the container (+4, its slot 8) for the first event record with this name
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCEventRecord@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAUCEventRecord@@ABVCString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C301F0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B4BD8 (CEventRecordList) and 0x012B4B00, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c301f0@T@@QAEXH@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CEventRecord* PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::FindByKey(const CString& key);
