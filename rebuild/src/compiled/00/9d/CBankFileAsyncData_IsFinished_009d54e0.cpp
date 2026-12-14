// CBankFileAsyncData::IsFinished() -- true once the read completed (and clears the completion-pending flag)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D54E0, oracle length 65 bytes.
// Callees: CCriticalSectionLock ctor @ 0x00A62920 / dtor @ 0x00A629A0.
//
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; mov eax,[esi+28h] ; push 0 ; add eax,14Ch ; push eax ; lea ecx,[esp+0Ch] ; call CCriticalSectionLock ;
//                mov al,[esi+44h] ; test al,al ; lea ecx,[esp+4] ; je F ; mov byte ptr [esi+46h],0 ; call ~CCriticalSectionLock ; mov al,1 ; pop esi ; add esp,8 ; ret ;
//                F: call ~CCriticalSectionLock ; xor al,al ; pop esi ; add esp,8 ; ret
// Under the bank's critical section: a finished read clears the completion-pending byte at +0x46
// and answers true; the lock is destroyed on both paths.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/009d54e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsFinished@CBankFileAsyncData@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANK_ASYNC_FINISH_PASS33
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"
bool CBankFileAsyncData::IsFinished() const {
    CCriticalSectionLock lock(BankFile.CriticalSection, false);
    if (Finished) {
        AllowRestart=false;
        return true;
    }
    return false;
}
