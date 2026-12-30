// CSoundSystem::~CSoundSystem() -- EH-framed destructor (the manifest's "Cleanup" is propagated): vtable 0x012B1E24; stops the music and waits for its end (0x00C08A80, 0x00C08AE0), deletes the +0x6c PKCCustomDrivers (destructor @ 0x00C16580), detaches (@ 0x00C08A00), sleeps 200 ms, releases (@ 0x00C088D0), deletes the +0x60 object through its slot-0 virtual destructor, frees the raw +0x68 block, the +0x38 sound-event manager (the landed ~CSoundEventManager 0x00C13470) and the +0x34 parameter block (~CAudioParamBlock @ 0x00C0A9A0), deletes the +0x5c object through its slot-1 virtual destructor and clears the module byte at 0x0143BAF8; the compiler then destroys the +0x3c member (the landed 0x00C10320; state 1), the +4 container (vtable 0x012B1C98, its node @ 0x00C19250 at +0xc, root vtable 0x012B1AB0; state 3 for the root unwind @ 0x00C09DB0) and the vptr-only base (vtable 0x012B1A64, out-of-line unwind @ 0x00C09770); states 0-2 unwind the base, the container and the member
// Leaf: ??1CSoundSystem@@UAE@XZ
// Vendor naming wave V1 (one address, one name): 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CNode_00c09380@@QAE@XZ)
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): CAudioOwner -> CSoundSystem, the one class name for vtable 0x012B1E24 (the libpk sound system CreateSoundSystem_00c096e0 0x00C096E0 returns and the landed CSoundManagerLH ctor 0x00A3EF00 drives; descriptive, libpk has no PDB).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C09380, oracle length 287 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,8 ; push ebx ; push esi ; mov esi,ecx ; push edi ; mov [esp+0Ch],esi ; mov dword ptr [esi],12B1E24h ; mov dword ptr [esp+1Ch],2 ; call StopMusic ; mov ecx,esi ; call WaitForMusic ; mov edi,[esi+6Ch] ; xor ebx,ebx ; cmp edi,ebx ; je a ; mov ecx,edi ; call PKCCustomDrivers::~PKCCustomDrivers ; push edi ; call operator delete ; add esp,4 ; mov [esi+6Ch],ebx ; a: mov ecx,esi ; call DeleteAllBanks ; push 0C8h ; call [__imp_Sleep] ; mov ecx,esi ; call DeleteAtmosSystem ; mov ecx,[esi+60h] ; cmp ecx,ebx ; je b ; mov eax,[ecx] ; push 1 ; call [eax] ; mov [esi+60h],ebx ; b: mov eax,[esi+68h] ; push eax ; call operator delete ; mov edi,[esi+38h] ; add esp,4 ; cmp edi,ebx ; mov [esi+68h],ebx ; je c ; mov ecx,edi ; call CSoundEventManager::~CSoundEventManager ; push edi ; call operator delete ; add esp,4 ; c: mov edi,[esi+34h] ; cmp edi,ebx ; mov [esi+38h],ebx ; je d ; mov ecx,edi ; call CAudioParamBlock::~CAudioParamBlock ; push edi ; call operator delete ; add esp,4 ; d: mov ecx,[esi+5Ch] ; cmp ecx,ebx ; mov [esi+34h],ebx ; je e ; mov edx,[ecx] ; push 1 ; call [edx+4] ; e: mov [esi+5Ch],ebx ; lea ecx,[esi+3Ch] ; mov [g_byte],bl ; mov byte ptr [esp+1Ch],1 ; call CItemDispatcher::~CItemDispatcher ; lea edi,[esi+4] ; mov [esp+10h],edi ; mov dword ptr [edi],12B1C98h ; lea ecx,[edi+8] ; mov byte ptr [esp+1Ch],3 ; call PKCTRRedblackTree::~PKCTRRedblackTree ; mov ecx,[esp+14h] ; mov dword ptr [edi],12B1AB0h ; pop edi ; mov dword ptr [esi],12B1A64h ; ... ret
// Naming (sweep1, 2026-10-25): was landed as CCreatureActionHeroJump_00c09380::~CCreatureActionHeroJump (manifest
//   "CCreatureActionHeroJump::Cleanup", propagated); descriptive (no PDB covers this library). The class is the libpk audio
//   owner (chunk 431's CSoundSystem): vtable 0x012B1E24 is stored only here and by its constructor (0x00C094CB); the
//   only caller is its scalar deleting destructor 0x00C0A6B0; the owned +0x38 object is the CSoundEventManager (this
//   body deletes it through ~CSoundEventManager 0x00C13470; Update 0x00C091F0 runs its tick 0x00C12880) and the +0x34
//   object is the CAudioParamBlock (deleted through 0x00C0A9A0, which restores vtable 0x012B1E84, the vtable the block
//   constructor 0x00C0B200 stores); the +0x60 object is the music player. Retail calls both owned objects' destructors directly here (`call ; push ; call operator delete`), so this
//   TU declares them non-virtual. Callee names follow their landed rows (StopMusic 0x00C08A80, WaitForMusic 0x00C08AE0, DeleteAllBanks
//   0x00C08A00, DeleteAtmosSystem 0x00C088D0). The object at +0x5C is the PKCFileManager.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
void __cdecl operator delete(void* block);
extern bool g_SoundSystemActive;  // 0x0143BAF8
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23           // the class of the file manager
#include "libpk/PKCFileManager.h"
#include "libpk/CSoundSystemOwner.h"

CSoundSystem::~CSoundSystem()
{
    StopMusic();
    WaitForMusic();
    if (CustomDrivers) {
        delete CustomDrivers;
        CustomDrivers = 0;
    }
    DeleteAllBanks();
    Sleep(200);
    DeleteAtmosSystem();
    if (Player) {
        delete Player;
        Player = 0;
    }
    delete Triggers;
    Triggers = 0;
    if (EventManager)
        delete EventManager;
    EventManager = 0;
    if (Params)
        delete Params;
    Params = 0;
    if (Loader)
        delete Loader;
    Loader = 0;
    g_SoundSystemActive = false;
}
