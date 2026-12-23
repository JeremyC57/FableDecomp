#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"
#define LISTBODY(C) \
template <class T, class V, const V& (T::*Getter)() const> int C<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const { return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)(); } \
template <class T, class V, const V& (T::*Getter)() const> int C<T, V, Getter>::IsKeyLess(const void* key, const void* item) const { return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)(); } \
template <class T, class V, const V& (T::*Getter)() const> void C<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source) { m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount()); for (T* item = source->GetFirst(); item; item = source->GetFirst()) { source->Remove(item); Add(item); } } \
template <class T, class V, const V& (T::*Getter)() const> T* C<T, V, Getter>::FindByKey(const V& key) { return static_cast<T*>(m_pImpl->FindByKey(this, &key)); }
LISTBODY(PKCTRKeyedList)
LISTBODY(PKCTRMultiKeyedList)
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const { return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)(); }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const { return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)(); }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const { return a == b; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const {
    if ((static_cast<const T*>(a)->*Getter)() != (static_cast<const T*>(b)->*Getter)()) return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
    return a < b; }
void Emit() { CBufferedSampleList a(1); CDriverList b(1); CQueuedEventList c(1); CDriverGroupList d(0); }
