// Leaf: ?SetListenerPos@CSoundEventManager@@QAEXABVC3DVector@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10F40, oracle length 152 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push ebx ; push esi ; push edi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+10h] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ebx,[position] ; lea edi,[esi+8] ; mov edx,ebx ; mov ecx,edi ; mov dword ptr [esp+1Ch],0 ; call VectorsEqual ; test al,al ; jne done ; mov ecx,[ebx] ; mov eax,edi ; mov [eax],ecx ; mov edx,[ebx+4] ; mov [eax+4],edx ; mov ecx,[ebx+8] ; mov [eax+8],ecx ; mov ecx,[esi+7BCh] ; lea edx,[esi+20h] ; push edx ; lea eax,[esi+14h] ; push eax ; push edi ; call COwner::Update ; or dword ptr [esi+7C8h],4 ; done: lea ecx,[esp+0Ch] ; mov dword ptr [esp+1Ch],-1 ; call ~PKCProtectionInstance ; ...
// CSoundEventManager::SetListenerPos(const C3DVector& position) -- under the lock of the sound system: when the position differs from the one held, stores it, hands the listener to the audio resources and sets bit 2 of the word at +0x7C8.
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

void CSoundEventManager::SetListenerPos(const C3DVector& position)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (!(ListenerPosition == position)) {
        ListenerPosition = position;
        Resources->SetListenerPosition(ListenerPosition, ListenerFront, ListenerTop);
        Member7c8 |= 4;
    }
}
