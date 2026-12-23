#ifndef FABLE_LIBPK_PKCTRREDBLACKTREE_H
#define FABLE_LIBPK_PKCTRREDBLACKTREE_H
#if defined(FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23)
#include "libpk/PKCTRList.h"
#include "rebuild_abi.h"
// Descriptive libpk identity, independently supported by native source-file strings.
// Native vtable012b2f0c has the exact15-slot container prefix; size40 from
// enclosing constructor/member boundaries and tree constructor C194F0 stores.
struct PKCTRAllocator;
struct PKCTRRedblackNode {
    PKCTRRedblackNode* Left;
    PKCTRRedblackNode* Right;
    PKCTRRedblackNode* Parent;
    long Colour;
    void* Key;
};
#ifdef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
// Opt-in for the tree's own functions: its helpers, the node allocator and the field at +0x24 by its use. Descriptive names (libpk has no PDB or RTTI).
enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };                       // PKCTRRedblackNode::Colour
struct PKCTRAllocator {                                        // table 0x012B2F60: hands out tree nodes
    virtual void Free(void* block);                            // slot 0: 0x00C19640
    virtual void* Allocate();                                  // slot 1: 0x00C19650, 20 bytes
};
#endif
class PKCTRRedblackTree : public PKCContainer_00c17b70 {
public:
#ifdef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
    void RotateLeft(PKCTRRedblackNode* x);                     // 0x00C18A80
    void RotateRight(PKCTRRedblackNode* x);                    // 0x00C18AD0
    void InsertFixup(PKCTRRedblackNode* x);                    // 0x00C18B20
    void DeleteFixup(PKCTRRedblackNode* x);                    // 0x00C18C00
    void VisitInOrder(PKCTRRedblackNode* node, void* visitor); // 0x00C18D50
    void* FindNth(PKCTRRedblackNode* node, long index, long* counter);   // 0x00C18D90
    void CountNodes(PKCTRRedblackNode* node, long* counter);   // 0x00C18DF0
#endif
    PKCTRRedblackTree(PKCTRAllocator* allocator);
    virtual ~PKCTRRedblackTree();
    virtual int IsArray();
    virtual int IsTree();
    virtual void MorphToArray(void*);
    virtual void MorphToTree(void*);
    virtual void Reserve(long);
    virtual void Add(void*,void*);
    virtual void Remove(void*,void*);
    virtual void* Find(void*,const void*);
    virtual void* FindByKey(void*,const void*);
    virtual void* GetItemByIndex(long);
    virtual long GetCount();
    virtual void* GetFirst();
    virtual void* GetLast();
    virtual void ForEach(void*);
public:
    PKCTRAllocator* PAllocator;
    PKCTRAllocator* POwnedAllocator;
    PKCTRRedblackNode Sentinel;
    PKCTRRedblackNode* Root;
#ifdef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
    PKCTRRedblackNode* LastFound;                              // +0x24: the node of the last hit of Find / FindByKey; Remove looks there first, Add and Remove clear it
#else
    long Count;
#endif
};
FABLE_STATIC_ASSERT_AT(42, sizeof(PKCTRRedblackTree)==40);
#ifdef FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCFrallocStatic.h"
// The two tree-backed lists share slots 5-15 with abstract lists
// 012B7BC8 and 012B4190. Only the first has a key lookup at slot 17.
// The item types retain the descriptive names of their landed forwarders.
class CUnprovenListItem_012b7bc8;
struct CVtable_012b7ca0 : public PKCTRList<CUnprovenListItem_012b7bc8> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b7bc8>*);
    virtual CUnprovenListItem_012b7bc8* FindByKey(const void* key);
    PKCTRRedblackTree m_node;
    CVtable_012b7ca0(void* allocator);
    virtual ~CVtable_012b7ca0() { }
};

class CUnprovenListItem_012b4190;
struct CVtable_012b7ce8 : public PKCTRList<CUnprovenListItem_012b4190> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b4190>*);
    PKCTRRedblackTree m_node;
    CVtable_012b7ce8(void* allocator) : PKCTRList<CUnprovenListItem_012b4190>(&m_node), m_node(static_cast<PKCTRAllocator*>(allocator)) { }
    virtual ~CVtable_012b7ce8() { }
};

class CAmbientEmitter;
class CPKArray {
public:
    unsigned long m_capacity;
    unsigned long* m_pData;
    unsigned long m_count;
    CPKArray(unsigned long capacity);
    ~CPKArray();
};
struct COwnerPart_00c44eb0 { long Get1C(); };   // 0x00C1E750
struct COwner_00c44eb0 {
    unsigned char _pad[8];
    COwnerPart_00c44eb0* m_pPart;          // +8
};

struct CResourceTable_00c44eb0 { long Lookup(long key); };   // 0x00C36CF0
struct CRegistry_00c44eb0 {
    virtual void Slot0();
    virtual void Slot4();
    virtual void Slot8();
    virtual void SlotC();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Remove(CAmbientEmitter*);
    virtual void Register(void* entry);    // slot 0x24
};
struct CResourceWorld {
    CResourceTable_00c44eb0* m_pResources; // +0
    unsigned char _pad[0x10];
    CRegistry_00c44eb0 m_registry;         // +0x14
    unsigned char _pad2[0x164 - 0x18];
    long m_resourceKey;                    // +0x164
};

class CAmbientEmitter { public:
    CResourceWorld* m_pWorld;              // +0
    COwner_00c44eb0* m_pOwner;             // +4
    PKCFrallocStatic<PKCTRRedblackNode> m_8;                   // +8
    CVtable_012b7ca0 m_20;                 // +0x20
    CVtable_012b7ce8 m_50;              // +0x50
    CPKArray m_80;                  // +0x80
    void InitializeThingFilters();         // 0x00C44C50 (stand-in member name kept: DECISIONS_W22_RESOLVED item 1)
    void AcquireSounds();                  // 0x00C44CE0 (landed ?AcquireSounds@CAmbientEmitter@@QAEXXZ)
    void ReleaseSounds();
    void ClearEvents();
    ~CAmbientEmitter();
    CAmbientEmitter(CResourceWorld* world, void* owner);    // ??0CAmbientEmitter@@QAE@PAUCResourceWorld@@PAX@Z
};

FABLE_STATIC_ASSERT_AT(124, sizeof(CVtable_012b7ca0)==0x30);
FABLE_STATIC_ASSERT_AT(125, sizeof(CVtable_012b7ce8)==0x30);
FABLE_STATIC_ASSERT_AT(126, sizeof(CPKArray)==0xc);
FABLE_STATIC_ASSERT_AT(127, sizeof(CAmbientEmitter)==0x8c);
#endif
#endif
#endif
