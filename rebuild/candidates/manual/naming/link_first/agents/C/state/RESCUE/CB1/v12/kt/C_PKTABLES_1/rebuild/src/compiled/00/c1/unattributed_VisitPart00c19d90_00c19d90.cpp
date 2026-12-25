// Leaf: ?GetEventTriggers@PKCEventTriggers@@UAEHPAVCBank@LHA@@AAVCCallback@CEventTriggers@3@@Z
// Naming (R1, 2026-12-24): the self was ?VisitPart@CClothingSuitMap_00c19d90@@QAEJPAX0@Z.
// Flags: /O2 /Oy /W3 /EHsc
// PKCEventTriggers::GetEventTriggers(void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the node found out of line (@ 0x00C19680) accepts two 8-byte stack visitors holding the second argument: the first (vtable 0x012B2F88) through virtual slot 10 of its member at +0x10, the second (vtable 0x012B2F90) through its own virtual slot 10; both visitors' inlined base destructors store the base vtable (0x012B260C); returns 0
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19D90, oracle length 170 bytes. Built under /EHsc.
// Retail bytes:  ... call Find ; mov esi,eax ; mov eax,[arg] ; mov dword ptr [esp+0Ch],offset vtableA ; mov [esp+10h],eax ; mov dword ptr [esp+4],offset vtableB ; mov [esp+8],eax ; mov edx,[esi+10h] ; lea ecx,[esi+10h] ; lea eax,[esp+0Ch] ; push eax ; mov byte ptr [esp+28h],2 ; call [edx+28h] ; mov edx,[esi] ; lea eax,[esp+4] ; push eax ; mov ecx,esi ; call [edx+28h] ; mov eax,offset basevtable ; lea ecx,[esp+14h] ; mov [esp+4],eax ; mov [esp+0Ch],eax ; mov dword ptr [esp+24h],-1 ; call ~PKCProtectionInstance ; ... xor eax,eax ; ...
// Two visitor locals (states 1 and 2) whose derived implicit destructors store nothing and whose
// base destructor stores the base vtable inline. The manifest label is propagated; the class is
// named by address.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


#include "libpk/CObjectMap.h"
#include "libpk/CEventTriggerVisitors.h"             // the map itself, 0x00C196A0




struct CTextEventTriggerList {                    // polymorphic member at +0x10 of the node
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Accept(CItemVisitor* visitor);   // slot 10
};

struct CEventTriggerLists {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Accept(CItemVisitor* visitor);   // slot 10
    unsigned char _pad[0xc];
    CTextEventTriggerList m_part;                 // +0x10
};

class PKCEventTriggers { public:   // LHA::CEventTriggers of the PDB; this table 0x012B2F98
    virtual int GetEventTriggers(LHA::CBank* bank, LHA::CEventTriggers::CCallback& callback);
};

CTextEventTriggerVisitor::~CTextEventTriggerVisitor()  // 0x00C19F00
{
}

CNumericEventTriggerVisitor::~CNumericEventTriggerVisitor()  // 0x00C19F10
{
}

int PKCEventTriggers::GetEventTriggers(LHA::CBank* bank, LHA::CEventTriggers::CCallback& callback)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CEventTriggerLists* node = reinterpret_cast<CEventTriggerLists*>(reinterpret_cast<CObjectMap*>(this)->GetScope(bank));
    CTextEventTriggerVisitor textVisitor(&callback);
    CNumericEventTriggerVisitor numericVisitor(&callback);
    node->m_part.Accept(&textVisitor);
    node->Accept(&numericVisitor);
    return 0;
}
