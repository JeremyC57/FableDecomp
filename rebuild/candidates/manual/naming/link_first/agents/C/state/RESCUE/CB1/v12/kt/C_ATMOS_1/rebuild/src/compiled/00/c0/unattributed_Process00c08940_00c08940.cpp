// Leaf: ?Process@CEventQueue_00c08940@@QAEXPAUCEvent_00c08940@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// CEventQueue_00c08940::Process(CEvent*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the event goes to the optional handler at +0x64 (@ 0x00C14AD0), the handler at +0x38 (@ 0x00C12140) and the member handler at +0x3c (@ 0x00C104F0); the event's payload at +4 is released (virtual slot 3) and nulled, then the event deleted through its virtual destructor (slot 6)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C08940, oracle length 149 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; push edi ; mov edi,ecx ; push offset g_lock ; lea ecx,[esp+0Ch] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[edi+64h] ; test ecx,ecx ; mov esi,[event] ; mov dword ptr [esp+18h],0 ; je skip ; push esi ; call COptional::Handle ; skip: mov ecx,[edi+38h] ; push esi ; call CHandler::Handle ; push esi ; lea ecx,[edi+3Ch] ; call CItemDispatcher::ReleaseBank ; mov ecx,[esi+4] ; test ecx,ecx ; je del ; mov eax,[ecx] ; call [eax+0Ch] ; mov dword ptr [esi+4],0 ; del: mov edx,[esi] ; push 1 ; mov ecx,esi ; call [edx+18h] ; lea ecx,[esp+8] ; mov dword ptr [esp+18h],-1 ; call ~PKCProtectionInstance ; ...
// The item processor called by the drain loop landed at 0x00C08A00. The manifest label is
// propagated; the class is named by address.
#include "libpk/CSoundAtmos.h"      // the atmosphere system at +0x64 (kit C_ATMOS_1, 2026-12-23; was COptionalHandler_00c08940, a model of this row)
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CItemList.h"      // CItemDispatcher, the member at +0x3c (kit NE3_ITEM_LISTS_1, 2026-12-23; was CMemberHandler_00c08940)
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


struct CPayload_00c08940 {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void Release();                // slot 3
};

struct CEvent_00c08940 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05();
    virtual ~CEvent_00c08940();            // slot 6
    CPayload_00c08940* m_pPayload;         // +4
};

struct CEventQueue_00c08940 {
    unsigned char _pad[0x38];
    CSoundEventManager* m_pEventManager;   // +0x38
    CItemDispatcher m_items;               // +0x3c
    unsigned char _pad5c[8];
    PKCDeferredBank* m_pAtmosSystem;       // +0x64
    void Process(CEvent_00c08940* event);
};

void CEventQueue_00c08940::Process(CEvent_00c08940* event)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (m_pAtmosSystem)
        m_pAtmosSystem->DeleteBankChannels(reinterpret_cast<LHA::CBank*>(event));
    m_pEventManager->ReleaseBank((CStreamSoundBank*)event);
    m_items.ReleaseBank((CStreamSoundBank*)event);     // 0x00C104F0
    if (event->m_pPayload) {
        event->m_pPayload->Release();
        event->m_pPayload = 0;
    }
    delete event;
}
