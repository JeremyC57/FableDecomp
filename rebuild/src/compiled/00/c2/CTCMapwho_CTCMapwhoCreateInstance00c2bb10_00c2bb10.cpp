// CInstanceRegistry::CreateInstance(owner, key, c, d, position, fa, fb) -- EH-framed (the manifest's "CTCMapwho_CreateInstance" is propagated): a two-word find key (owner, c) on the frame (@ 0x00C38330, empty out-of-line destructor @ 0x00C38350; state 0) is resolved through slot 17 of the registry at +0x34 and any existing entry destroyed (@ 0x00C2BAF0: unlink @ 0x00C37DA0 then `operator delete`); a frame position (@ 0x00C20390 zeroes three words and a flag byte) takes the caller's vector with the flag cleared, and a 0x60-byte entry is allocated (null-checked `new`, state 1 covers the raw block) and built from (this, owner, key, c, d, &position, fa, fb) (the landed 0x00C37C90, which registers it with the owner); the key is returned
// Leaf: ?CreateInstance@CInstanceRegistry@@QAEJPAVCSoundAtmos@@JJMPBVCVector@LHA@@_N2@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (R1, 2026-12-24): the self was ?CreateInstance@CTCMapwho_00c2bb10@@QAEPAXPAX000PBUCVector3_00c2bb10@@JJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2BB10, oracle length 244 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,18h ; push ebp ; mov ebp,[esp+2Ch] ; push esi ; push edi ; mov edi,[esp+3Ch] ; push edi ; mov esi,ecx ; push ebp ; lea ecx,[esp+14h] ; call CFindKey::CFindKey ; mov eax,[esi+34h] ; lea ecx,[esi+34h] ; lea edx,[esp+0Ch] ; push edx ; mov dword ptr [esp+30h],0 ; call [eax+44h] ; test eax,eax ; je none ; push eax ; mov ecx,esi ; call CTCMapwho::Destroy ; none: lea ecx,[esp+0Ch] ; mov dword ptr [esp+2Ch],-1 ; call CFindKey::~CFindKey ; lea ecx,[esp+14h] ; call CPosition::CPosition ; mov eax,[esp+44h] ; mov ecx,[eax] ; mov edx,[eax+4] ; mov eax,[eax+8] ; push 60h ; mov byte ptr [esp+24h],0 ; mov [esp+18h],ecx ; mov [esp+1Ch],edx ; mov [esp+20h],eax ; call operator new ; add esp,4 ; mov [esp+3Ch],eax ; test eax,eax ; mov dword ptr [esp+2Ch],1 ; je null ; mov ecx,[esp+4Ch] ; mov edx,[esp+48h] ; push ecx ; push edx ; mov edx,[esp+48h] ; lea ecx,[esp+1Ch] ; push ecx ; push edx ; push edi ; mov edi,[esp+4Ch] ; push edi ; push ebp ; push esi ; mov ecx,eax ; call CEntry::CEntry ; mov eax,edi ; ... ret 1Ch ; null: ... mov eax,[esp+38h] ; ... ret 1Ch
// The classes are named by address.
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CResourceRegistry.h"
#include "engine/LHA_CEventPlayOptions.h"                // LHA::CVector
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

long CInstanceRegistry::CreateInstance(CSoundAtmos* atmos, long handle, long id, float gain, const LHA::CVector* position, bool a, bool b)
{
    CEmitterSource* source = reinterpret_cast<CEmitterSource*>(atmos);
    {
        CEmitterKey find(source, id);
        CSoundEmitter* existing = m_byKey.FindByKey(find);
        if (existing)
            DestroyInstance(existing);
    }
    CSoundPosition pos;
    pos.Relative = false;
    pos.Position.X = position->X;
    pos.Position.Y = position->Y;
    pos.Position.Z = position->Z;
    new CSoundEmitter(this, source, handle, id, gain, &pos, a, b);
    return handle;
}
