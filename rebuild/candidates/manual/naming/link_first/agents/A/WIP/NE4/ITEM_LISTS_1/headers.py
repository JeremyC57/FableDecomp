#!/usr/bin/env python3
# headers.py ROOT : NE3_ITEM_LISTS_1, the shared headers (libpk/CItem.h, libpk/CItemList.h, engine/CItemVisitor.h)
import re,sys
R=sys.argv[1]+'/rebuild/include/'
def rd(p): return open(R+p,newline='').read()
def wr(p,t): open(R+p,'w',newline='').write(t)
def one(t,a,b,n=1):
    assert t.count(a)==n,(t.count(a),a[:90]); return t.replace(a,b)
t=rd('libpk/CItem.h'); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
i=t.index('#ifdef FABLE_RETAIL_CITEM_TABLES\nstruct CItem {'); j=t.index('#else\nstruct CItem {',i)
new='''#ifdef FABLE_RETAIL_CITEM_TABLES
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
'''
t=t[:i]+new+t[j:]
# the eight item classes: slot 0 GetKey() const, slot 1 GetHash() const
t,n=re.subn(r'    virtual void\* GetKey\(\);(?P<w1> *)// (?P<s1>slot 1: 0x[0-9A-F]{8})\n    virtual const void\* GetKey\(\) const; *// (?P<s0>slot 0: 0x[0-9A-F]{8})\n',
  lambda m:'    virtual const unsigned long& GetKey() const;    // %s\n    virtual const unsigned long& GetHash() const;   // %s\n'%(m.group('s0'),m.group('s1')),t)
assert n==8,n
# the lists and the dispatcher
i=t.index('class CItemNameIndex : public PKCTRList<CItem> {'); j=t.index('#ifdef FABLE_RETAIL_CITEM_TABLES\nstruct CKeyedItem')
old=t[i:j]
lists='''#ifdef FABLE_RETAIL_CITEM_LISTS                     // kit NE3_ITEM_LISTS_1: the two lists over CItem with libpk's keyed list between, and the dispatcher that owns one of each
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
    void ReleaseBank(class CStreamSoundBank* bank); // 0x00C104F0: takes a bank's entries out of every item and deletes the items this leaves empty
    CItemKeyList m_items;                           // +0x00
    CItemList m_names;                              // +0x10
};

struct CItemAction {                                // 8 bytes, the object RunAllItems builds for each item
    CItemDispatcher* m_pDispatcher;                 // +0x00
    CItem* m_pItem;                                 // +0x04
    CItemAction(CItemDispatcher* dispatcher, CItem* item);      // 0x00C1EE00
    void Run();                                     // 0x00C1F480
};
#else
'''
t=t[:i]+lists+old.rstrip('\n')+'\n#endif // FABLE_RETAIL_CITEM_LISTS\n\n'+t[j:]
a='#include "libpk/PKCTRList.h"\n'
t=one(t,a,'''#ifdef FABLE_RETAIL_CITEM_LISTS
#ifndef FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLES
#endif
#ifndef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23       // the opt-in of libpk/PKCTRMorphable.h
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRMorphable.h"
#endif
'''+a)
wr('libpk/CItem.h',t.replace('\n',nl))
wr('libpk/CItemList.h','''// The two lists over CItem and the dispatcher that owns one of each: libpk/CItem.h with their opt-in. The item, its table and the lists had models of their own here until
// kit NE3_ITEM_LISTS_1 (CListItem was CItem, CClaimSource was CItemTable).
#ifndef FABLE_LIBPK_CITEMLIST_H
#define FABLE_LIBPK_CITEMLIST_H
#define FABLE_RETAIL_CITEM_LISTS
#include "libpk/CItem.h"
#endif
''')
t=rd('libpk/PKCTRList.h'); assert '\r' not in t
a='''    PKCContainer_00c17b70* m_pImpl;             // +0x04 the container implementation (usually the owner's embedded morphable)
};
'''
t=one(t,a,a+'''#ifdef FABLE_RETAIL_PKCTRLIST_INLINE_CALLS         // kit NE3_ITEM_LISTS_1: retail has these three inline where a list object calls them (0x00C10400, 0x00C104F0); the copies the tables hold are rows
template <class T> inline void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> inline T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> inline long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
#endif
''')
wr('libpk/PKCTRList.h',t)
t=rd('engine/CItemVisitor.h'); assert '\r' not in t
t=t.replace('CListItem','CItem').replace('CEvent_00c08940*','CStreamSoundBank*').replace('struct CEvent_00c08940;\n','class CStreamSoundBank;\n')
t=t.replace('struct CVtable_012b1c40;     // typed list of the second item kind, vtable 0x012B1C40','struct CItemKeyList;         // the list by the item\'s key, vtable 0x012B1C40').replace('struct CItemList;            // typed list, vtable 0x012B1B78','struct CItemList;            // the list by the hash, vtable 0x012B1B78 (both in libpk/CItem.h)')
t=t.replace('CVtable_012b1c40*','CItemKeyList*'); assert 'CVtable_012b1c40' not in t
t=re.sub(r'\bm_key\b','m_pBank',t); t=t.replace('CStreamSoundBank* key)','CStreamSoundBank* bank)').replace('m_pBank(key)','m_pBank(bank)')
for x,l,a,g,d in(('A','CItemList','0x00C10150','0x00C10820','0x00C10730'),('B','CItemKeyList','0x00C10190','0x00C10840','0x00C10760')):
    o='    virtual void Visit(CItem* item);        // slot 0: %s\n'%a
    t=one(t,o,o+'    virtual ~CCollectFreeMatches%s() { }         // slot 1: %s; the destructor alone %s\n'%(x,g,d))
t=one(t,'// Destructors: the base\'s is inline and empty; those of CCollectFreeMatchesA and B are implicit, the other three are written out. The out-of-line','// Destructors: written out, inline and empty (those of CCollectFreeMatchesA and B since kit NE3_ITEM_LISTS_1). The out-of-line')
t=t.replace('built by 0x00C104F0','built by CItemDispatcher::ReleaseBank 0x00C104F0',1)
wr('engine/CItemVisitor.h',t)
t=rd('libpk/PKCTRKeyedList.h'); assert '\r' not in t
a='''#ifdef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR
    virtual ~PKCTRKeyedList();                                          // out of line, as the deleting destructor calls it
'''
t=one(t,a,a+'''#elif defined(FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE)
    virtual ~PKCTRKeyedList() { }                                       // kit NE3_ITEM_LISTS_1: written out; an undeclared one compiles to the same bytes (0x00C098C0)
''')
wr('libpk/PKCTRKeyedList.h',t)
t=rd('libpk/CItem.h'); crlf='\r\n' in t; t=t.replace('\r\n','\n')
t=one(t,'#include "libpk/PKCTRKeyedList.h"\n','#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE\n#include "libpk/PKCTRKeyedList.h"\n'); wr('libpk/CItem.h',t.replace('\n','\r\n') if crlf else t)
t=rd('libpk/PKCTRList.h'); i=t.index('#ifndef FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY'); j=t.index('\n',i)+1; t=t[:i]+t[j:]
k=t.index('#endif // FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY') if '#endif // FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY' in t else -1; assert k>0; e=t.index('\n',k)+1; t=t[:k]+t[e:]; assert 'INTERFACE_ONLY' not in t; wr('libpk/PKCTRList.h',t)
