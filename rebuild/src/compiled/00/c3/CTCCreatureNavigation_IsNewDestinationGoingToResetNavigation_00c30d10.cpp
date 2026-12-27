// PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::FindByKey -- asks the container (+4, its slot 8) for the first load message with this sequence number
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UAEPAUCLoadMessage@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30D10, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B4CC0 (CLoadMessageList) and 0x012B4C78, the keyed list below it. Classes: libpk/CLoadMessageList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c30d10@T@@QAEXH@Z.
#include "libpk/CLoadMessageList.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CLoadMessage* PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::FindByKey(const unsigned long& key);
