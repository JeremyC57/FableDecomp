#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#include "libpk/PKCTRKeyedList.h"
struct CSample;
struct CBufferedSample { char pad[0x28]; unsigned long m_key; const unsigned long& GetKey() const { return m_key; } };
struct CQueuedEvent { unsigned long m_key; const unsigned long& GetKey() const { return m_key; } };
struct CDriver { void* vt; CSample* m_pSample; CSample* const& GetSample() const { return m_pSample; } };
template <class T, class V, const V& (T::*Getter)() const>
class PKCTRMultiKeyedList : public PKCTRList<T> {
public:
    explicit PKCTRMultiKeyedList(PKCContainer_00c17b70* impl) : PKCTRList<T>(impl) { }
    virtual ~PKCTRMultiKeyedList() { }
    virtual int IsEqual(const void* a, const void* b) const;
    virtual int IsLess(const void* a, const void* b) const;
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    virtual void TransferAllFrom(PKCTRList<T>* source);
    virtual T* FindByKey(const V& key);
};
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
typedef PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetKey> KA;
typedef PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample> KB;
typedef PKCTRKeyedList<CQueuedEvent, unsigned long, &CQueuedEvent::GetKey> KC;
template class PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetKey>;
template class PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>;
template class PKCTRKeyedList<CQueuedEvent, unsigned long, &CQueuedEvent::GetKey>;
