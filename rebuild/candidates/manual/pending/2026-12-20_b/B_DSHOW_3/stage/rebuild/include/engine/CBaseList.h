#ifndef FABLE_ENGINE_CBASELIST_H
#define FABLE_ENGINE_CBASELIST_H
// DirectShow BaseClasses wxlist.h model (strmbase, DX9 SDK Summer 2004, release UNICODE build: no CBaseObject base, no vtable).
// Every spelling below is the vendor-proof one (rebuild/oracles/vendor_signatures.tsv, strmbase-dxsdk-sum2004 BaseClasses/wxlist.cpp):
// the I-suffixed internals are protected (IAE / IBE), e.g. ?RemoveI@CBaseList@@IAEPAXPAU__POSITION@@@Z 0x00CB13F0,
// ?RemoveHeadI@CBaseList@@IAEPAXXZ 0x00CB1900, ?GetNextI@CBaseList@@IBEPAXAAPAU__POSITION@@@Z 0x00CB1380; the nested
// CBaseList::CNode / CNodeCache as wxlist.obj names them (?AddToCache@CNodeCache@CBaseList@@QAEXPAVCNode@2@@Z 0x00CB1230).
// Layout (as the landed wxlist.cpp rows 0x00CB1340..0x00CB1910): m_pFirst +0, m_pLast +4, m_Count +8, the node cache m_Cache
// {m_iCacheSize +0x0c, m_iUsed +0x10, m_pHead +0x14}; 0x18 bytes. CNode {m_pPrev, m_pNext, m_pObject} is 0x0c bytes.
// First users (CX1_BLIST_1): 0x00CB13F0 RemoveI, 0x00CB1900 RemoveHeadI, 0x00CB1030 CMsgThread::GetThreadMsg (CGenericList<CMsg>).
#include "rebuild_abi.h"

struct __POSITION { int unused; };
typedef __POSITION* POSITION;

class CBaseList {
public:
    class CNode {
        CNode* m_pPrev;                             // +0x00
        CNode* m_pNext;                             // +0x04
        void*  m_pObject;                           // +0x08
    public:
        CNode() {}
        CNode* Prev() const { return m_pPrev; }
        CNode* Next() const { return m_pNext; }
        void SetPrev(CNode* p) { m_pPrev = p; }
        void SetNext(CNode* p) { m_pNext = p; }
        void* GetData() const { return m_pObject; }
        void SetData(void* p) { m_pObject = p; }
    };

    class CNodeCache {
    public:
        CNodeCache(int iCacheSize) : m_iCacheSize(iCacheSize), m_pHead(0), m_iUsed(0) {}
        ~CNodeCache();
        void AddToCache(CNode* pNode)
        {
            if (m_iUsed < m_iCacheSize) {
                pNode->SetNext(m_pHead);
                m_pHead = pNode;
                m_iUsed++;
            } else {
                delete pNode;
            }
        }
#ifdef FABLE_RETAIL_CBASELIST_POSITIONS
        CNode* RemoveFromCache()
        {
            CNode* pFirst = m_pHead;
            if (pFirst) {
                m_pHead = pFirst->Next();
                --m_iUsed;
            }
            return pFirst;
        }
#endif
    private:
        int    m_iCacheSize;                        // +0x0c
        int    m_iUsed;                             // +0x10
        CNode* m_pHead;                             // +0x14
    };

protected:
    CNode* m_pFirst;                                // +0x00
    CNode* m_pLast;                                 // +0x04
    long   m_Count;                                 // +0x08
private:
    CNodeCache m_Cache;                             // +0x0c
public:
    CBaseList(unsigned short* pName, int iItems);   // 0x00CB12C0
    CBaseList(unsigned short* pName);               // 0x00CB12E0
    ~CBaseList();                                   // 0x00CB1890
    void RemoveAll();                               // 0x00CB1340
#ifdef FABLE_RETAIL_CBASELIST_ADDTAIL_LIST
    int AddTail(CBaseList* pList);                  // 0x00CB1540 (wxlist.h: BOOL AddTail(__in CBaseList *pList))
#endif
    POSITION Next(POSITION pos) const;              // 0x00CB1280
    POSITION Prev(POSITION pos) const;              // 0x00CB12A0
protected:
    void* GetNextI(POSITION& rp) const;             // 0x00CB1380
    void* GetI(POSITION p) const;                   // 0x00CB13A0
    POSITION FindI(void* pObj) const;               // 0x00CB13C0
    void* RemoveI(POSITION pos);                    // 0x00CB13F0
    POSITION AddTailI(void* pObj);                  // 0x00CB1460
    POSITION AddHeadI(void* pObj);                  // 0x00CB14D0
    void* RemoveHeadI();                            // 0x00CB1900
    void* RemoveTailI();                            // 0x00CB1910
#ifdef FABLE_RETAIL_CBASELIST_POSITIONS
    // Retail opt-in (B_DSHOW_3): the other protected internals of wxlist.h and its inline positions and counts, CGenericList's wrappers below.
    POSITION AddAfterI(POSITION pos, void* pObj);   // 0x00CB15D0
    POSITION AddBeforeI(POSITION pos, void* pObj);  // 0x00CB16A0
    int GetCountI() const { return m_Count; }
    POSITION GetHeadPositionI() const { return (POSITION)m_pFirst; }
#endif
};
FABLE_STATIC_ASSERT_AT(75, sizeof(CBaseList) == 0x18);

// wxlist.h: the typed list over CBaseList; its members are inline wrappers of the protected internals.
template <class OBJECT> class CGenericList : public CBaseList {
public:
    CGenericList(unsigned short* pName, int iItems) : CBaseList(pName, iItems) {}
    CGenericList(unsigned short* pName) : CBaseList(pName) {}
#ifdef FABLE_RETAIL_CBASELIST_ADDTAIL_LIST
    ~CGenericList();                                // declared only: 0x00CA7A10 (CGenericList<CBasePin>) is out of line in retail
    int AddTail(CGenericList<OBJECT>* pList) { return CBaseList::AddTail((CBaseList*)pList); }
#endif
    OBJECT* GetNext(POSITION& rp) const { return (OBJECT*)GetNextI(rp); }
    OBJECT* Get(POSITION pos) const { return (OBJECT*)GetI(pos); }
    POSITION Find(OBJECT* pObj) const { return FindI(pObj); }
    OBJECT* Remove(POSITION pos) { return (OBJECT*)RemoveI(pos); }
    POSITION AddTail(OBJECT* pObj) { return AddTailI(pObj); }
    POSITION AddHead(OBJECT* pObj) { return AddHeadI(pObj); }
    OBJECT* RemoveHead() { return (OBJECT*)RemoveHeadI(); }
    OBJECT* RemoveTail() { return (OBJECT*)RemoveTailI(); }
#ifdef FABLE_RETAIL_CBASELIST_POSITIONS
    int GetCount() const { return m_Count; }
    POSITION GetHeadPosition() const { return (POSITION)m_pFirst; }
    POSITION AddBefore(POSITION pos, OBJECT* pObj) { return AddBeforeI(pos, pObj); }
#endif
};
#endif
