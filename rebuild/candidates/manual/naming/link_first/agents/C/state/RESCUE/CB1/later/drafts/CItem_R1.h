// CItem family -- libpk's keyed items (the trigger / event items an item dispatcher indexes) and the dispatcher they attach to.
// Identity (descriptive; libpk has no PDB or RTTI): the factory CFactory::Create 0x00C1EFC0 builds ten item classes by type code
//   0xXYZZ.. (bound ctor names ??0CFactoryProduct_<code>): ZZ is the key kind each class's slot 4 returns (1 = long id, 2 = name
//   hash, 3 = named: hash + kept CString), and (X, Y) picks the 8- or 16-byte table member at +8 (ctors 0x00C35170 / 0x00C34AA0 /
//   0x00C34B30 / 0x00C34DD0). Every class is its own 9-slot vtable with its own copy of slots 3, 6 and 7 (one template instance
//   per class in the original), so each copy keeps its class name:
//     key 1 (long id): CKeyedItem 0x012B3498 (ctor 0x00C1F720, bound ??0CKeyedItem@@QAE@J@Z by CItemAction 0x00C1EE60),
//       CVtable_012b34bc 0x012B34BC (0x00C1F7E0), CVtable_012b34e0 0x012B34E0 (0x00C1F8A0), CVtable_012b3504 0x012B3504 (0x00C1F960);
//     key 2 (hash):    CHashedItem 0x012B3474 (0x00C1F640), CPointerBase_00c1fcc0 0x012B3528 (0x00C1FA20), CPointerBase_00c1fd60
//       0x012B354C (0x00C1FB00), CPointerBase_00c1fe00 0x012B3570 (0x00C1FBE0) -- the chunk 899 spellings;
//     key 3 (named):   CNamedItem 0x012B3600, CIntelligentPointer_00c1fcc0 / _00c1fd60 / _00c1fe00 0x012B3594 / 35B8 / 35DC (derived
//       from the key-2 classes; slots 6 / 7 inherited).
//   Slot map: 0 / 1 `lea eax,[ecx+4]` (the key), 2 the key accessor, 3 Validate (GetTable()->Validate()), 4 the key kind, 5 GetTable
//   (`lea eax,[ecx+8]`), 6 Attach(dispatcher), 7 Detach(dispatcher), 8 the deleting destructor. Slot 6 is the landed "Attach"
//   (CItemAction 0x00C1EE60 / 0x00C1EEE0 call it on every new item with the dispatcher); slot 7 is its inverse (the same list's
//   Remove).
// CItemDispatcher (struct, the bound spelling: ?FindItem@CItemDispatcher@@ 0x00C10140, ?Find@CItemDispatcher@@ 0x00C101D0) is itself
//   the id-keyed item list (its own slot 17 FindByKey answers FindItem) and keeps the name-hash index at +0x10 (Find by name and
//   RunAllItems 0x00C10400 use it): long-id items attach to the dispatcher's own list, hashed / named items to the +0x10 index;
//   both reach the PKCTRList slots 8 (Remove) and 9 (Add).
// CItemTable is chunk 899's table interface (vtable 0x012B3444; slot 9 = CItemTable::Validate 0x00C348F0).
#ifndef FABLE_LIBPK_CITEM_H
#define FABLE_LIBPK_CITEM_H
#ifdef FABLE_RETAIL_CITEM_ITEM_CLASSES              // kit NE3_ITEM_SLOTS_1: the nine item classes over the other three tables; needs the tables and CString
#ifndef FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLES
#endif
#ifndef FABLE_RETAIL_CITEM_TABLE_CLASSES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#endif
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#include "engine/CString.h"
#endif
#ifdef FABLE_RETAIL_CITEM_LISTS
#ifndef FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLES
#endif
#ifndef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23       // the opt-in of libpk/PKCTRMorphable.h
#endif
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRMorphable.h"
#endif
#include "libpk/PKCTRList.h"
#ifdef FABLE_RETAIL_CNAMEDITEM_CTOR
#include "engine/CString.h"
#endif

#ifdef FABLE_RETAIL_CITEM_TABLES
// Link-first opt-in (kit NE3_ITEM_TABLE_1): the whole interface of the item tables with retail's pure slots, and the one-entry table. Descriptive (libpk has no
// PDB or RTTI). Without the macro this header reads as before.
class CString;
struct CTableEntry;
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
struct CItemEmitVftable;                            // scaffolding, not retail: the type of the constructors that only make a unit emit a class table
#endif
class CItemTable {                                  // vtable 0x012B3444, 12 slots
public:
    virtual unsigned long GetType() = 0;                                         // slot 0
    virtual long GetMaxRowCount();                                               // slot 1: 0x00C1EDC0 (best guess, see the row)
    virtual long GetMaxColumnCount();                                            // slot 2: 0x00C1EDD0 (best guess, see the row)
    virtual long Insert(unsigned long row, CTableEntry* entry) = 0;              // slot 3
    virtual unsigned long GetColumnCount(unsigned long row) = 0;                 // slot 4
    virtual unsigned long GetRowCount() = 0;                                     // slot 5
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column) = 0;     // slot 6
    virtual CTableEntry* GetByIndex(unsigned long index) = 0;                    // slot 7
    virtual void Remove(unsigned long row, unsigned long column) = 0;            // slot 8
    virtual void Validate();                                                     // slot 9: 0x00C348F0
    virtual long Find(long key, unsigned long* pRow, unsigned long* pColumn);    // slot 10: 0x00C34930
    virtual ~CItemTable() { }                                                    // slot 11: 0x00C1EDE0; the destructor alone 0x00C1EDB0
    CItemTable& CopyFrom(CItemTable& source);                                    // 0x00C34870, not virtual
};

class CSingleItemTable : public CItemTable {        // vtable 0x012B504C, 8 bytes: a table with room for one entry
public:
    CSingleItemTable();                                                          // 0x00C35170
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CSingleItemTable(CItemEmitVftable*) { }                                      // scaffolding, not retail
#endif
    virtual unsigned long GetType();                                             // slot 0: 0x00C35180
    virtual long Insert(unsigned long row, CTableEntry* entry);                  // slot 3: 0x00C350F0
    virtual unsigned long GetColumnCount(unsigned long row);                     // slot 4: 0x00C35120
    virtual unsigned long GetRowCount();                                         // slot 5: 0x00C35130
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column);         // slot 6: 0x00C35140
    virtual CTableEntry* GetByIndex(unsigned long index);                        // slot 7: 0x00C35150
    virtual void Remove(unsigned long row, unsigned long column);                // slot 8: 0x00C35160
                                                                                 // slot 11: 0x00C35190; no declared destructor, the compiler writes 0x00C1F540
    CTableEntry* m_pEntry;                                                       // +0x04
};

#ifdef FABLE_RETAIL_CITEM_TABLE_CLASSES             // kit NE3_ITEM_TABLE_2: the other three table classes and the row they hold
#ifndef FABLE_RETAIL_CPTRARRAY_CTOR
#define FABLE_RETAIL_CPTRARRAY_CTOR
#endif
#ifndef FABLE_RETAIL_CPTRARRAY_DTOR
#define FABLE_RETAIL_CPTRARRAY_DTOR
#endif
#include "libpk/CPtrArray.h"
struct CBlendEntry;                                 // the entry arrays call Grow 0x00C1E640 and Remove 0x00C1E900, which stand under this element type

class CTableRow {                                   // no class table, 12 bytes: the entries of one row, drawn in random order
public:
    CTableRow();                                    // 0x00C42A60
    CTableEntry* PickNext();                        // 0x00C42A70
    CTableEntry* GetAt(unsigned long index);        // 0x00C42AB0
    unsigned long GetCount();                       // 0x00C42AC0
    ~CTableRow();                                   // 0x00C42AD0; its deleting helper 0x00C34CD0
    void Add(CTableEntry* entry);                   // 0x00C42B50
    void RemoveAt(unsigned long index);             // 0x00C42B80
    CPtrArray<CBlendEntry*> m_entries;              // +0x00
};

class CSingleRowTable : public CItemTable {         // vtable 0x012B4FBC, 0x10 bytes: one row with any number of entries
public:
    CSingleRowTable();                                                       // 0x00C34AA0
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CSingleRowTable(CItemEmitVftable*) { }                                   // scaffolding, not retail
#endif
    virtual unsigned long GetType();                                             // slot 0: 0x00C34AF0
    virtual long Insert(unsigned long row, CTableEntry* entry);                  // slot 3: 0x00C34A10
    virtual unsigned long GetColumnCount(unsigned long row);                     // slot 4: 0x00C34A40
    virtual unsigned long GetRowCount();                                         // slot 5: 0x00C34A50
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column);         // slot 6: 0x00C34A70
    virtual CTableEntry* GetByIndex(unsigned long index);                        // slot 7: 0x00C34A80
    virtual void Remove(unsigned long row, unsigned long column);                // slot 8: 0x00C34A90
    virtual ~CSingleRowTable();                                              // slot 11: 0x00C34B00 calls 0x00C349C0
    CTableRow m_row;                                                             // +0x04
};

class CEntryList : public CItemTable {              // vtable 0x012B4FEC, 0x10 bytes: any number of rows with one entry each
public:
    CEntryList();                                                            // 0x00C34B30
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CEntryList(CItemEmitVftable*) { }                                        // scaffolding, not retail
#endif
    virtual unsigned long GetType();                                             // slot 0: 0x00C34CA0
    virtual long Insert(unsigned long row, CTableEntry* entry);                  // slot 3: 0x00C34C40
    virtual unsigned long GetColumnCount(unsigned long row);                     // slot 4: 0x00C34B20
    virtual unsigned long GetRowCount();                                         // slot 5: 0x00C34B50
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column);         // slot 6: 0x00C34B60
    virtual CTableEntry* GetByIndex(unsigned long index);                        // slot 7: 0x00C34B70
    virtual void Remove(unsigned long row, unsigned long column);                // slot 8: 0x00C34C80
    virtual ~CEntryList();                                                   // slot 11: 0x00C34CB0 calls 0x00C34B80
    CPtrArray<CBlendEntry*> m_entries;                                           // +0x04
};

class CRowTable : public CItemTable {               // vtable 0x012B501C, 0x10 bytes: any number of rows with any number of entries
public:
    CRowTable();                                                             // 0x00C34DD0
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CRowTable(CItemEmitVftable*) { }                                         // scaffolding, not retail
#endif
    virtual unsigned long GetType();                                             // slot 0: 0x00C35040
    virtual long Insert(unsigned long row, CTableEntry* entry);                  // slot 3: 0x00C34F30
    virtual unsigned long GetColumnCount(unsigned long row);                     // slot 4: 0x00C34DF0
    virtual unsigned long GetRowCount();                                         // slot 5: 0x00C34E10
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column);         // slot 6: 0x00C34E20
    virtual CTableEntry* GetByIndex(unsigned long index);                        // slot 7: 0x00C34E40
    virtual void Remove(unsigned long row, unsigned long column);                // slot 8: 0x00C34FF0
    virtual ~CRowTable();                                                    // slot 11: 0x00C350D0 calls 0x00C34E60
    CPtrArray<CTableRow*> m_rows;                                                // +0x04
};
#endif
#else
class CItemTable {                                  // the table interface (vtable 0x012B3444)
public:
    virtual unsigned long GetType() = 0;            // slot 0
    virtual long v01();
    virtual long v02();
#ifdef FABLE_RETAIL_CITEMTABLE_INSERT
    // NF65 overlay opt-in (row 0x00C1F4E0 CItemAction::InsertDriver): slot 3 (+0x0c) takes (index, pointer) and returns a long (negative
    // on failure); the trigger's insertion dispatcher forwards both arguments to it (0x00C1F4F7 `push edi ; push ebx ; mov ecx,eax ; call [edx+0Ch]`).
    // DESCRIPTIVE name (libpk has no PDB). Same slot position.
    virtual long Insert(unsigned long index, void* value);   // slot 3 (+0x0c)
#else
    virtual void v03();
#endif
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Validate();                        // slot 9 (+0x24): 0x00C348F0
};
#endif

#ifndef FABLE_RETAIL_CITEM_TABLES_ONLY              // set by the item constructors and the destructor that still model their item class (kit NE3_ITEM_TABLE_2)
struct CItemDispatcher;

#ifdef FABLE_RETAIL_CITEM_TABLES
struct CItem {                                      // vtable 0x012B3420, 9 slots; every slot but 2 and 8 is pure in retail
    virtual const unsigned long& GetKey() const = 0;        // slot 0: the key the dispatcher's first list (0x012B1C40) sorts by; its comparators call this slot
    virtual const unsigned long& GetHash() const = 0;       // slot 1: the key of the second list (0x012B1B78), where Find looks a name's hash up; every class answers its +4 to both
    virtual const CString& GetName();               // slot 2: 0x00C1EC60, the empty string; the named items answer the string they keep at +0x10
    virtual void Validate() = 0;                    // slot 3
    virtual unsigned long GetKeyType() = 0;         // slot 4
    virtual CItemTable* GetTable() = 0;             // slot 5
    virtual void Attach(CItemDispatcher* dispatcher) = 0;   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher) = 0;   // slot 7
    virtual ~CItem() { }                            // slot 8: 0x00C1ED90; the destructor alone 0x00C1ED80
#ifdef FABLE_RETAIL_CITEM_LISTS
    long ReleaseBank(class CStreamSoundBank* bank); // 0x00C1EC70: takes the bank's entries out of the table and answers how many there were
    long Contains(CTableEntry* entry);              // 0x00C1ECF0
#endif
};
#else
struct CItem {                                      // the item root (empty inline destructor; its vtable store is dead)
    virtual void* v00();                            // slot 0
    virtual void* v01();                            // slot 1
    virtual const void* GetKey();                   // slot 2
    virtual void Validate();                        // slot 3 (+0x0c)
    virtual unsigned long GetKeyType();             // slot 4
    virtual CItemTable* GetTable();                 // slot 5 (+0x14)
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6 (+0x18)
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7 (+0x1c)
    virtual ~CItem() { }                            // slot 8
};
#endif

#ifdef FABLE_RETAIL_CITEM_LISTS                     // kit NE3_ITEM_LISTS_1: the two lists over CItem with libpk's keyed list between, and the dispatcher that owns one of each
// The table 0x012B1C40 keeps items by GetKey, 0x012B1B78 by GetHash; between each and PKCTRList<CItem> (0x012B1BC0) stands the keyed list: 0x012B1D50 and 0x012B1D98.
typedef PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey> CItemKeyedList;
typedef PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash> CItemHashedList;

struct CItemKeyList : public CItemKeyedList {       // vtable 0x012B1C40, 16 bytes
    CItemKeyList(long mode) : CItemKeyedList(&m_container), m_container(mode) { }      // 0x00C0A5C0
    virtual ~CItemKeyList() { }                     // 0x00C09F30
    PKCTRMorphable m_container;                     // +0x08
};

struct CItemList : public CItemHashedList {         // vtable 0x012B1B78, 16 bytes
    CItemList(long mode) : CItemHashedList(&m_container), m_container(mode) { }        // 0x00C0A610
    virtual ~CItemList() { }                        // 0x00C09B70
    PKCTRMorphable m_container;                     // +0x08
};

struct CItemDispatcher {                            // 0x20 bytes, no table of its own
    CItemDispatcher();                              // 0x00C0A6D0
    ~CItemDispatcher();                             // 0x00C10320: detaches and deletes every item
    void ValidateAllItems();                        // 0x00C102B0
    void RunAllItems();                             // 0x00C10400
    void Lock();                                    // 0x00C10100: before a bank is loaded, the lists become trees
    void Unlock();                                  // 0x00C100F0: after it
    void ReleaseBank(class CStreamSoundBank* bank); // 0x00C104F0: takes a bank's entries out of every item and deletes the items this leaves empty
    CItemKeyList m_items;                           // +0x00
    CItemList m_names;                              // +0x10
};

#if !defined(FABLE_RETAIL_CITEMACTION_FROM_CBANKPROCESSOR) && !defined(FABLE_LIBPK_CITEMACTION)
#define FABLE_LIBPK_CITEMACTION
// With the macro libpk/CBankProcessor.h then has the class with its other constructors
struct CItemAction {                                // 8 bytes, the object RunAllItems builds for each item
    CItemDispatcher* m_pDispatcher;                 // +0x00
    CItem* m_pItem;                                 // +0x04
    CItemAction(CItemDispatcher* dispatcher, CItem* item);      // 0x00C1EE00
    void Run();                                     // 0x00C1F480
};
#endif
#else
class CItemNameIndex : public PKCTRList<CItem> {   // the dispatcher's name-hash index (+0x10), a 16-byte concrete list
public:
    virtual int IsEqual(const void* a, const void* b) const;
    virtual int IsLess(const void* a, const void* b) const;
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    unsigned char m_impl[8];                        // +0x08 the embedded morphable container
};

struct CItemDispatcher : public PKCTRList<CItem> { // the id-keyed item list (+0) ...
#ifdef FABLE_RETAIL_CITEMDISPATCHER_VALIDATEALLITEMS
    // Opt-in (kit NE3_VALIDATE_ITEMS_1). Descriptive, as RunAllItems 0x00C10400. Declaration only.
    void ValidateAllItems();                        // 0x00C102B0
#endif
#ifdef FABLE_RETAIL_CITEMDISPATCHER_FINDITEM
    // NF65 overlay opt-in (row 0x00C2E4D0): the id lookup 0x00C10140 (slot 17 FindByKey by key address), the spelling the landed
    // 0x00C1EE60 binds (?FindItem@CItemDispatcher@@QAEPAUCItem@@J@Z; descriptive, libpk has no PDB). Declaration only.
    CItem* FindItem(long key);                      // 0x00C10140
#endif
#ifdef FABLE_RETAIL_CITEMDISPATCHER_FINDBYKEY
    // NF70 overlay opt-in (row 0x00C10140 CItemDispatcher::FindItem, q10757): the two virtuals past PKCTRList<CItem>'s sixteen, as the
    // sibling list CNamedIndex declares them (libpk/CBankProcessor.h: slot 16 TransferAllFrom, slot 17 FindByKey(const unsigned long&));
    // FindItem is `mov eax,[ecx] ; lea edx,[esp+4] ; push edx ; call [eax+44h] ; ret 4` (slot 17 on the key's own stack slot).
    virtual void TransferAllFrom(PKCTRList<CItem>* other);  // slot 16 (+0x40)
    virtual CItem* FindByKey(const unsigned long& key);     // slot 17 (+0x44)
#endif
    unsigned char m_impl[8];                        // +0x08 its embedded morphable container
    CItemNameIndex m_names;                         // +0x10 ... and the name-hash index
};
#endif // FABLE_RETAIL_CITEM_LISTS

#ifdef FABLE_RETAIL_CITEM_TABLES
struct CKeyedItem : public CItem {                  // vtable 0x012B3498, 0x10 bytes
    CKeyedItem(long key);                           // 0x00C1F720
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CKeyedItem(CItemEmitVftable*) { }               // scaffolding, not retail
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1F770
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1F780
    virtual void Validate();                        // slot 3
    virtual unsigned long GetKeyType();             // slot 4: 0x00C1F7A0
    virtual CItemTable* GetTable();                 // slot 5: 0x00C1F790
    virtual void Attach(CItemDispatcher* dispatcher);// slot 6
    virtual void Detach(CItemDispatcher* dispatcher);// slot 7
                                                    // slot 8: 0x00C1FED0; no declared destructor, the compiler writes 0x00C1FEF0
    long m_key;                                     // +0x04
    CSingleItemTable m_table;                       // +0x08
};
#else
struct CKeyedItem : public CItem {            // vtable 0x012B3498 (key 1)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};
#endif

#ifndef FABLE_RETAIL_CITEM_ITEM_CLASSES             // the spellings of before kit NE3_ITEM_SLOTS_1: no row uses them; they go when the constructors move here
struct CVtable_012b34bc : public CItem {      // vtable 0x012B34BC (key 1)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};

struct CVtable_012b34e0 : public CItem {      // vtable 0x012B34E0 (key 1)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};

struct CVtable_012b3504 : public CItem {      // vtable 0x012B3504 (key 1)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};
#endif

#ifdef FABLE_RETAIL_CITEM_TABLES
struct CHashedItem : public CItem {                 // vtable 0x012B3474, 0x10 bytes
    CHashedItem(unsigned long hash);                // 0x00C1F640
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CHashedItem(CItemEmitVftable*) { }              // scaffolding, not retail
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1F690
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1F6A0
    virtual void Validate();                        // slot 3
    virtual unsigned long GetKeyType();             // slot 4: 0x00C1F6C0
    virtual CItemTable* GetTable();                 // slot 5: 0x00C1F6B0
    virtual void Attach(CItemDispatcher* dispatcher);// slot 6
    virtual void Detach(CItemDispatcher* dispatcher);// slot 7
                                                    // slot 8: 0x00C1FEB0; no declared destructor, the compiler writes 0x00C1FEA0
    unsigned long m_hash;                           // +0x04
    CSingleItemTable m_table;                       // +0x08
};
#else
struct CHashedItem : public CItem {           // vtable 0x012B3474 (key 2)
#if defined(FABLE_RETAIL_CHASHEDITEM_CTOR) || defined(FABLE_RETAIL_CNAMEDITEM_CTOR)
    // NF65 overlay opt-in (row 0x00C1EEE0 CItemAction::CItemAction): the hash-keyed item's constructor (the landed self row's
    // spelling ??0CHashedItem@@QAE@K@Z, 0x00C1F640) and its 0x10-byte layout (0x00C1EEE0 `push 10h ; call operator new`): the key hash
    // +4 and the 8-byte table member +8 (slot 5 GetTable answers `lea eax,[ecx+8]`). Declaration only.
    CHashedItem(unsigned long hash);                // 0x00C1F640
    unsigned long m_hash;                           // +0x04
    unsigned char m_table[8];                       // +0x08
#endif
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};
#endif

#ifndef FABLE_RETAIL_CITEM_ITEM_CLASSES             // the spellings of before kit NE3_ITEM_SLOTS_1: no row uses them; they go when the constructors move here
struct CPointerBase_00c1fcc0 : public CItem { // vtable 0x012B3528 (key 2)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};

struct CPointerBase_00c1fd60 : public CItem { // vtable 0x012B354C (key 2)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};

struct CPointerBase_00c1fe00 : public CItem { // vtable 0x012B3570 (key 2)
    virtual void Validate();                        // slot 3
    virtual void Attach(CItemDispatcher* dispatcher);   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher);   // slot 7
};
#endif

// key 3 (named) classes: derived from the key-2 ones, with their own slots 2 / 3 / 4 (chunk 899 landed their Validate).
struct CNamedItem : public CHashedItem {                      // vtable 0x012B3600
#ifdef FABLE_RETAIL_CITEM_TABLES
    virtual const CString& GetName();               // slot 2: 0x00C202B0
    virtual unsigned long GetKeyType();             // slot 4: 0x00C202A0
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CNamedItem();                          // as the item classes below
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CNamedItem(CItemEmitVftable* p) : CHashedItem(p) { }    // scaffolding, not retail
#endif
#endif
                                                    // slot 8: 0x00C202D0; no declared destructor, the compiler writes 0x00C202F0
#endif
#ifdef FABLE_RETAIL_CNAMEDITEM_CTOR
    // NF65 overlay opt-in (row 0x00C1EEE0): the named item's constructor (the landed self row's spelling ??0CNamedItem@@QAE@ABVCString@@K@Z,
    // 0x00C20230) and the kept name +0x10 (0x14 bytes: 0x00C1EEE0 `push 14h ; call operator new`). Declaration only.
    CNamedItem(const CString& name, unsigned long hash);   // 0x00C20230
    CString m_name;                                 // +0x10
#endif
    virtual void Validate();                        // slot 3: 0x00C202C0
};

#ifndef FABLE_RETAIL_CITEM_ITEM_CLASSES             // the spellings of before kit NE3_ITEM_SLOTS_1: no row uses them; they go when the constructors move here
struct CIntelligentPointer_00c1fcc0 : public CPointerBase_00c1fcc0 {  // vtable 0x012B3594
    virtual void Validate();                        // slot 3: 0x00C1FD50
};

struct CIntelligentPointer_00c1fd60 : public CPointerBase_00c1fd60 {  // vtable 0x012B35B8
    virtual void Validate();                        // slot 3: 0x00C1FDF0
};

struct CIntelligentPointer_00c1fe00 : public CPointerBase_00c1fe00 {  // vtable 0x012B35DC
    virtual void Validate();                        // slot 3: 0x00C1FE90
};
#endif

#ifdef FABLE_RETAIL_CITEM_ITEM_CLASSES
// The nine item classes over the other three tables. Descriptive: the kind of key (long id, name hash, name) and the table class of the item. A named item
// derives from the hashed one with the same table, so it keeps slots 0, 1, 5, 6 and 7. Slot 8, the deleting destructor, is not named here yet.
struct CKeyedRowItem : public CItem {               // vtable 0x012B34BC, 0x18 bytes; key kind 1
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CKeyedRowItem(long key);                             // 0x00C1F7E0
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CKeyedRowItem();                       // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CKeyedRowItem(CItemEmitVftable*) { }    // scaffolding, not retail
#endif
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1F830
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1F840
    virtual void Validate();                                // slot 3: 0x00C1F870
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1F860
    virtual CItemTable* GetTable();                         // slot 5: 0x00C1F850
    virtual void Attach(CItemDispatcher* dispatcher);       // slot 6: 0x00C1F880
    virtual void Detach(CItemDispatcher* dispatcher);       // slot 7: 0x00C1F890
    long m_key;                                             // +0x04
    CSingleRowTable m_table;                                // +0x08: one row with any number of entries
};

struct CKeyedListItem : public CItem {              // vtable 0x012B34E0, 0x18 bytes; key kind 1
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CKeyedListItem(long key);                            // 0x00C1F8A0
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CKeyedListItem();                      // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CKeyedListItem(CItemEmitVftable*) { }    // scaffolding, not retail
#endif
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1F8F0
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1F900
    virtual void Validate();                                // slot 3: 0x00C1F930
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1F920
    virtual CItemTable* GetTable();                         // slot 5: 0x00C1F910
    virtual void Attach(CItemDispatcher* dispatcher);       // slot 6: 0x00C1F940
    virtual void Detach(CItemDispatcher* dispatcher);       // slot 7: 0x00C1F950
    long m_key;                                             // +0x04
    CEntryList m_table;                                     // +0x08: rows with one entry each
};

struct CKeyedTableItem : public CItem {             // vtable 0x012B3504, 0x18 bytes; key kind 1
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CKeyedTableItem(long key);                           // 0x00C1F960
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CKeyedTableItem();                     // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CKeyedTableItem(CItemEmitVftable*) { }    // scaffolding, not retail
#endif
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1F9B0
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1F9C0
    virtual void Validate();                                // slot 3: 0x00C1F9F0
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1F9E0
    virtual CItemTable* GetTable();                         // slot 5: 0x00C1F9D0
    virtual void Attach(CItemDispatcher* dispatcher);       // slot 6: 0x00C1FA00
    virtual void Detach(CItemDispatcher* dispatcher);       // slot 7: 0x00C1FA10
    long m_key;                                             // +0x04
    CRowTable m_table;                                      // +0x08: rows with any number of entries
};

struct CHashedRowItem : public CItem {              // vtable 0x012B3528, 0x18 bytes; key kind 2
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CHashedRowItem(unsigned long hash);                  // 0x00C1FA20
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CHashedRowItem();                      // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CHashedRowItem(CItemEmitVftable*) { }    // scaffolding, not retail
#endif
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1FA70
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1FA80
    virtual void Validate();                                // slot 3: 0x00C1FAB0
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1FAA0
    virtual CItemTable* GetTable();                         // slot 5: 0x00C1FA90
    virtual void Attach(CItemDispatcher* dispatcher);       // slot 6: 0x00C1FAC0
    virtual void Detach(CItemDispatcher* dispatcher);       // slot 7: 0x00C1FAE0
    unsigned long m_hash;                                   // +0x04
    CSingleRowTable m_table;                                // +0x08: one row with any number of entries
};

struct CHashedListItem : public CItem {             // vtable 0x012B354C, 0x18 bytes; key kind 2
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CHashedListItem(unsigned long hash);                 // 0x00C1FB00
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CHashedListItem();                     // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CHashedListItem(CItemEmitVftable*) { }    // scaffolding, not retail
#endif
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1FB50
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1FB60
    virtual void Validate();                                // slot 3: 0x00C1FB90
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1FB80
    virtual CItemTable* GetTable();                         // slot 5: 0x00C1FB70
    virtual void Attach(CItemDispatcher* dispatcher);       // slot 6: 0x00C1FBA0
    virtual void Detach(CItemDispatcher* dispatcher);       // slot 7: 0x00C1FBC0
    unsigned long m_hash;                                   // +0x04
    CEntryList m_table;                                     // +0x08: rows with one entry each
};

struct CHashedTableItem : public CItem {            // vtable 0x012B3570, 0x18 bytes; key kind 2
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CHashedTableItem(unsigned long hash);                // 0x00C1FBE0
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CHashedTableItem();                    // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CHashedTableItem(CItemEmitVftable*) { }    // scaffolding, not retail
#endif
#endif
    virtual const unsigned long& GetKey() const;    // slot 0: 0x00C1FC30
    virtual const unsigned long& GetHash() const;   // slot 1: 0x00C1FC40
    virtual void Validate();                                // slot 3: 0x00C1FC70
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1FC60
    virtual CItemTable* GetTable();                         // slot 5: 0x00C1FC50
    virtual void Attach(CItemDispatcher* dispatcher);       // slot 6: 0x00C1FC80
    virtual void Detach(CItemDispatcher* dispatcher);       // slot 7: 0x00C1FCA0
    unsigned long m_hash;                                   // +0x04
    CRowTable m_table;                                      // +0x08: rows with any number of entries
};

struct CNamedRowItem : public CHashedRowItem {      // vtable 0x012B3594, 0x1c bytes; key kind 3
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CNamedRowItem(const CString& name, unsigned long hash); // 0x00C1FCC0
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CNamedRowItem();                       // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CNamedRowItem(CItemEmitVftable* p) : CHashedRowItem(p) { }    // scaffolding, not retail
#endif
#endif
    virtual const CString& GetName();                       // slot 2: 0x00C1FD40
    virtual void Validate();                                // slot 3: 0x00C1FD50
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1FD30
    CString m_name;                                         // +0x18
};

struct CNamedListItem : public CHashedListItem {    // vtable 0x012B35B8, 0x1c bytes; key kind 3
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CNamedListItem(const CString& name, unsigned long hash); // 0x00C1FD60
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CNamedListItem();                      // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CNamedListItem(CItemEmitVftable* p) : CHashedListItem(p) { }    // scaffolding, not retail
#endif
#endif
    virtual const CString& GetName();                       // slot 2: 0x00C1FDE0
    virtual void Validate();                                // slot 3: 0x00C1FDF0
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1FDD0
    CString m_name;                                         // +0x18
};

struct CNamedTableItem : public CHashedTableItem {  // vtable 0x012B35DC, 0x1c bytes; key kind 3
#ifdef FABLE_RETAIL_CITEM_ITEM_CTORS
    CNamedTableItem(const CString& name, unsigned long hash); // 0x00C1FE00
#endif
#ifdef FABLE_RETAIL_CITEM_ITEM_DTORS
    virtual ~CNamedTableItem();                     // written by the compiler in Fable.exe, but its deleting destructor calls it out of line
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CNamedTableItem(CItemEmitVftable* p) : CHashedTableItem(p) { }    // scaffolding, not retail
#endif
#endif
    virtual const CString& GetName();                       // slot 2: 0x00C1FE80
    virtual void Validate();                                // slot 3: 0x00C1FE90
    virtual unsigned long GetKeyType();                     // slot 4: 0x00C1FE70
    CString m_name;                                         // +0x18
};

#endif
#endif
#endif
