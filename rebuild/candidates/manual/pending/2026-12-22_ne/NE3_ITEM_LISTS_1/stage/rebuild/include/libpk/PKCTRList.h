// PKCTRList<T> -- libpk's typed list front (PKCTRList.h): an abstract class template over the item type T that keeps a
// pointer (+4) to its container implementation (the morphable PKCTRMorphable an owner embeds, which switches between a
// PKCTRRedblackTree and a PKCTRArray) and forwards every list operation to it, passing itself as the comparator where the
// container needs one. Concrete lists derive from it (keyed / unkeyed comparators, TransferAllFrom slot 16, FindByKey 17).
// Identity (descriptive; libpk has no PDB or RTTI):
//   - CTypedListBase is the one root vtable 0x012B1AB0 every list shares (four pure comparator slots + the virtual
//     destructor; landed name from CItemList::~CItemList 0x00C09B70);
//   - PKCTRList<T> is the 16-slot abstract vtable each list instance gets (27 copies in 0x012B1BC0 .. 0x012B7EA8, slots
//     0..3 _purecall, slot 4 its deleting destructor, slots 5..15 these forwarders; one copy per item type T, so the
//     forwarders are per-instance COMDATs at different addresses). Its constructor is the 10-byte `vtable ; m_pImpl = impl`
//     (0x00C09DE0 / 0x00C09E20). The class name comes from the trace file of the family's unkeyed comparators: the concrete
//     lists' key slots 2 / 3 report "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h(39) : Error: Cannot resolve access to a
//     key object in a list!" (0x00C0A250 / 0x00C0A300, vtable 0x012B1C98); libpk names its classes after their files
//     (PKCTRArray.cpp, PKCTRMorphable.cpp, PKCTRRedblackTree.cpp).
//   - PKCContainer_00c17b70 is the landed spelling of the container interface (PKCTRMorphable::MorphToArray 0x00C18870,
//     MoveAllItems 0x00C17B70): PKCTRArray 0x012B4E80, PKCTRRedblackTree 0x012B2F0C and the morphable 0x012B2DEC share it.
// Slot map (list -> container): 5 MorphToArray(this) -> 2, 6 MorphToTree(this) -> 3, 7 Find -> 7, 8 Remove -> 6,
//   9 Add -> 5, 10 ForEach -> 13 (through a stack visitor adapter), 11 GetFirst -> 11, 12 GetLast -> 12,
//   13 GetItemByIndex -> 9, 14 Reserve -> 4, 15 GetCount -> 10 (the landed TransferAllFrom rows read slots 11 / 15 / 8 / 9
//   of a list and 4 / 10 of its container exactly so).
#ifndef FABLE_LIBPK_PKCTRLIST_H
#define FABLE_LIBPK_PKCTRLIST_H

#ifdef FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
// Opt-in for the units that emit the interface's own table 0x012B2DB0 (its implementations' constructors and destructors): the 14 slots are pure and the empty destructor is inline.
// The table shows both: _purecall in slots 0 to 13, the deleting destructor 0x00C17AF0 in 14. The other form below only declares the slots; a unit that emits the table from it
// refers to 14 functions that do not exist.
class PKCContainer_00c17b70 {                   // libpk container interface (morphable 0x012B2DEC, tree 0x012B2F0C, array 0x012B4E80)
public:
    virtual int IsArray() = 0;                                      // slot 0
    virtual int IsTree() = 0;                                       // slot 1
    virtual void MorphToArray(void* comparator) = 0;                // slot 2
    virtual void MorphToTree(void* comparator) = 0;                 // slot 3
    virtual void Reserve(long count) = 0;                           // slot 4 (+0x10)
    virtual void Add(void* owner, void* item) = 0;                  // slot 5 (+0x14)
    virtual void Remove(void* owner, void* item) = 0;               // slot 6 (+0x18)
    virtual void* Find(void* comparator, const void* item) = 0;     // slot 7 (+0x1c)
    virtual void* FindByKey(void* comparator, const void* key) = 0; // slot 8 (+0x20)
    virtual void* GetItemByIndex(long index) = 0;                   // slot 9 (+0x24)
    virtual long GetCount() = 0;                                    // slot 10 (+0x28)
    virtual void* GetFirst() = 0;                                   // slot 11 (+0x2c)
    virtual void* GetLast() = 0;                                    // slot 12 (+0x30)
    virtual void ForEach(void* visitor) = 0;                        // slot 13 (+0x34)
    virtual ~PKCContainer_00c17b70() { }                        // slot 14
};
#else
class PKCContainer_00c17b70 {                   // libpk container interface (morphable 0x012B2DEC, tree 0x012B2F0C, array 0x012B4E80)
public:
    virtual int IsArray();                                      // slot 0
    virtual int IsTree();                                       // slot 1
    virtual void MorphToArray(void* comparator);                // slot 2
    virtual void MorphToTree(void* comparator);                 // slot 3
    virtual void Reserve(long count);                           // slot 4 (+0x10)
    virtual void Add(void* owner, void* item);                  // slot 5 (+0x14)
    virtual void Remove(void* owner, void* item);               // slot 6 (+0x18)
    virtual void* Find(void* comparator, const void* item);     // slot 7 (+0x1c)
    virtual void* FindByKey(void* comparator, const void* key); // slot 8 (+0x20)
    virtual void* GetItemByIndex(long index);                   // slot 9 (+0x24)
    virtual long GetCount();                                    // slot 10 (+0x28)
    virtual void* GetFirst();                                   // slot 11 (+0x2c)
    virtual void* GetLast();                                    // slot 12 (+0x30)
    virtual void ForEach(void* visitor);                        // slot 13 (+0x34)
#ifdef FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE
    // NFB16 pkctr (add-only opt-in): retail inlines the interface destructor (the tree destructor 0x00C19250 stores the base vtable
    // 0x012B2DB0 and returns; no out-of-line ~PKCContainer exists). Default spelling unchanged.
    virtual ~PKCContainer_00c17b70() { }                       // slot 14
#else
    virtual ~PKCContainer_00c17b70();                           // slot 14
#endif
};
#endif // FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT

class CTypedListBase {                          // vtable 0x012B1AB0: the item comparators every list supplies
public:
    virtual int IsEqual(const void* a, const void* b) const = 0;        // slot 0
    virtual int IsLess(const void* a, const void* b) const = 0;         // slot 1
    virtual int IsKeyEqual(const void* key, const void* item) const = 0;// slot 2
    virtual int IsKeyLess(const void* key, const void* item) const = 0; // slot 3
    virtual ~CTypedListBase() { }                                       // slot 4
};

template <class T> class PKCTRList : public CTypedListBase {
public:
    explicit PKCTRList(PKCContainer_00c17b70* impl) : m_pImpl(impl) { }
#ifdef FABLE_RETAIL_PKCTRLIST_DTOR
    // NF63 (round 7, row 0x00C2DFC0): the per-instance destructor is out of line in retail (the deleting destructor 0x00C2DFC0 of
    // PKCTRList<CSegment> calls 0x00C2DDE0, which the CSegmentFile destructor's funclet binds as ??1?$PKCTRList@UCSegment@@@@UAE@XZ);
    // the implicit one is inlined into ??_G. Declaration only, no layout change.
    virtual ~PKCTRList();
#endif
    virtual void MorphToArray();                // slot 5
    virtual void MorphToTree();                 // slot 6
    virtual T* Find(const T* item);             // slot 7
    virtual void Remove(T* item);               // slot 8 (+0x20)
    virtual void Add(T* item);                  // slot 9 (+0x24)
    virtual void ForEach(void* visitor);        // slot 10
    virtual T* GetFirst();                      // slot 11 (+0x2c)
    virtual T* GetLast();                       // slot 12 (+0x30)
    virtual T* GetItemByIndex(long index);      // slot 13 (+0x34)
    virtual void Reserve(long count);           // slot 14 (+0x38)
    virtual long GetCount();                    // slot 15 (+0x3c)
protected:
    PKCContainer_00c17b70* m_pImpl;             // +0x04 the container implementation (usually the owner's embedded morphable)
};
#ifdef FABLE_RETAIL_PKCTRLIST_INLINE_CALLS         // kit NE3_ITEM_LISTS_1: retail has these three inline where a list object calls them (0x00C10400, 0x00C104F0); the copies the tables hold are rows
template <class T> inline void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> inline T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> inline long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
#endif

#if defined(FABLE_RETAIL_AMBIENT_VISITORS_PASS33) || defined(FABLE_RETAIL_EVENT_VISITORS_PASS33) || defined(FABLE_RETAIL_ITEM_ADAPTERS)
// 012B1C90 is the common visitor. Each concrete adapter dereferences
// a container item reference before dispatching to its typed callback.
struct CVtable_012b1c90 {
    virtual void Visit(void* item) = 0;
    virtual ~CVtable_012b1c90() { }
};
template<class T> struct PKCTRItemVisitor {
    virtual void Visit(T* item) = 0;
};
#endif
#ifdef FABLE_RETAIL_EVENT_VISITORS_PASS33
class CUnprovenListItem_012b3a38;
struct CParam_012b3bf0 : CVtable_012b1c90 {
    explicit CParam_012b3bf0(void* visitor)
        : m_value(static_cast<PKCTRItemVisitor<CUnprovenListItem_012b3a38>*>(visitor)) { }
    virtual void Visit(void* item);
    virtual ~CParam_012b3bf0() { }
    PKCTRItemVisitor<CUnprovenListItem_012b3a38>* m_value;
};
class CUnprovenListItem_012b39f8;
struct CParam_012b3ba0 : CVtable_012b1c90 {
    explicit CParam_012b3ba0(void* visitor)
        : m_value(static_cast<PKCTRItemVisitor<CUnprovenListItem_012b39f8>*>(visitor)) { }
    virtual void Visit(void* item);
    virtual ~CParam_012b3ba0() { }
    PKCTRItemVisitor<CUnprovenListItem_012b39f8>* m_value;
};
#endif

#ifdef FABLE_RETAIL_ITEM_ADAPTERS
// The adapter that PKCTRList<T>::ForEach builds on its stack and hands to the container: the container passes a reference to its entry, the caller's typed visitor gets the item.
// One instance per item type T, each with its own table, read in retail for 23 types: slot 0 Visit, slot 1 the deleting destructor. T is the one the ForEach that stores the table is landed with.
// Descriptive: libpk has no PDB or RTTI, and the template name is invented. The destructor is empty; under /EHsc the deleting destructor calls its out-of-line copy (30 bytes), as retail has it.
template <class T> struct PKCTRItemAdapter : CVtable_012b1c90 {
    explicit PKCTRItemAdapter(void* visitor)
        : m_value(static_cast<PKCTRItemVisitor<T>*>(visitor)) { }
    virtual void Visit(void* item);              // slot 0; defined in the unit of each instance
    virtual ~PKCTRItemAdapter() { }              // slot 1
    PKCTRItemVisitor<T>* m_value;                // +0x04
};
#endif

#endif
