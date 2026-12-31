// Leaf: ?SetListenerSpatialData@CSoundEventManager@@QAEXABVC3DVector@@00@Z
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10E50, oracle length 230 bytes. Built under /EHsc.
// Retail bytes:  ... mov edi,[esp+28h] ; lea ebx,[esi+8] ; mov edx,edi ; mov ecx,ebx ; mov dword ptr [esp+20h],0 ; call C3DVector::Equals ; test al,al ; mov ebp,[esp+30h] ; je assign ; mov edx,[esp+2Ch] ; lea ecx,[esi+14h] ; call Equals ; test al,al ; je assign ; lea ecx,[esi+20h] ; mov edx,ebp ; call Equals ; test al,al ; jne done ; assign: mov ecx,[edi] ; mov eax,ebx ; mov [eax],ecx ; ... (three inline operator= copies, their results pushed) ; mov ecx,[esi+7BCh] ; ... call COwner::Update ; or dword ptr [esi+7C8h],4 ; done: lea ecx,[esp+10h] ; mov dword ptr [esp+20h],-1 ; call ~PKCProtectionInstance ; ...
// CSoundEventManager::SetListenerSpatialData(const C3DVector& position, const C3DVector& front, const C3DVector& top) -- under the lock of the sound system: when one of the three vectors differs from the one held, stores all three, hands them to the audio resources and sets bit 2 of the word at +0x7C8.
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_C3DVECTOR_OPERATOR_EQ_BOOL_ONE
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_SETLISTENERPOS_ONE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LISTENER_ONE
#define FABLE_RETAIL_CAUDIORESOURCES_LISTENER_ONE
#include "engine/C3DVector.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::SetListenerSpatialData(const C3DVector& position, const C3DVector& front, const C3DVector& top)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (!(ListenerPosition == position && ListenerFront == front && ListenerTop == top)) {
        ListenerPosition = position;
        ListenerFront = front;
        ListenerTop = top;
        Resources->SetListenerPosition(ListenerPosition, ListenerFront, ListenerTop);
        Member7c8 |= 4;
    }
}
