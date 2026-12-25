#ifndef FABLE_LIBPK_CINDEXNODELISTS_H
#define FABLE_LIBPK_CINDEXNODELISTS_H
// The nodes of the two maps from an index of a bank file to its object (constructors 0x00C3ABF0 and 0x00C3B180). The getters are out of line in
// retail (0x00C3AB20, 0x00C3B0B0). Descriptive names (libpk has no PDB or RTTI). Each class is told by the tables Fable.exe stores: the abstract
// PKCTRList<T>, the keyed list over it and the list that owns the container (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"

class CLoadLog;
struct SDriverIndexNode {                                 // 8 bytes
    SDriverIndexNode(void* value, unsigned long index);     // 0x00C3AB30
    const unsigned long& GetKey() const;                    // 0x00C3AB20; compiled before the comparators, which rely on the registers it leaves alone
    void* m_pValue;                                         // +0x00
    unsigned long m_index;                                  // +0x04
};
struct SSampleIndexNode {                                 // 8 bytes
    SSampleIndexNode(void* value, unsigned long index);     // 0x00C3B0C0
    const unsigned long& GetKey() const;                    // 0x00C3B0B0; as SDriverIndexNode's
    void* m_pValue;                                         // +0x00
    unsigned long m_index;                                  // +0x04
};

class CDriverIndexList : public PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey> {   // table 0x012B5578, over 0x012B5530
public:
    CDriverIndexList(PKCTRAllocator* allocator) : PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>(&m_tree), m_tree(allocator) { }
    virtual ~CDriverIndexList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CSampleIndexList : public PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey> {   // table 0x012B5650, over 0x012B5608
public:
    CSampleIndexList(PKCTRAllocator* allocator) : PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>(&m_tree), m_tree(allocator) { }
    virtual ~CSampleIndexList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

// The two maps of a bank processor (+0x0C and +0x3C): from the index in the file to the driver or the sample. Each has its list as a member and stores no table of its own.
class CDriverIndexMap {
public:
    CDriverIndexMap();                                      // 0x00C3ABF0
    ~CDriverIndexMap();                                     // 0x00C3AC40
    void Add(CLoadLog* log, void* value, unsigned long index);      // 0x00C3AB50
    void* Get(unsigned long index);                         // 0x00C3ABD0
    CDriverIndexList m_list;                                // +0x00
};
class CSampleIndexMap {
public:
    CSampleIndexMap();                                      // 0x00C3B180
    ~CSampleIndexMap();                                     // 0x00C3B1D0
    void Add(CLoadLog* log, void* value, unsigned long index);      // 0x00C3B0E0
    void* Get(unsigned long index);                         // 0x00C3B160
    CSampleIndexList m_list;                                // +0x00
};

#endif // FABLE_LIBPK_CINDEXNODELISTS_H
