// CAmbientEmitter::~CAmbientEmitter() -- EH-framed destructor: two out-of-line cleanups on `this` (@ 0x00C44B80, @ 0x00C44D30, body at state 3), the registry at +0x14 of the owner at +0 told to drop `this` (virtual slot 8), the member at +0x80 destroyed out of line (@ 0x00C61BD0, state 2), the two container members at +0x50 (vtable 0x012B7CE8) and +0x20 (vtable 0x012B7CA0) destroyed inline (node at +8 @ 0x00C19250 at states 4 and 5, root vtable 0x012B1AB0 after each), then the member at +8 destroyed out of line (@ 0x00C22A00)
// Leaf: ??1CAmbientEmitter@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CNode_00c44f80@@QAE@XZ); 0x00C22A00 ??1CBankArray@@QAE@XZ (was ??1CFirst_00c44f80@@QAE@XZ)
// Naming (naming wave 22, DECISIONS_W21_RESOLVED): the class is the CAmbientEmitter whose ClearEvents 0x00C44D30 this destructor runs on `this` (was the stand-in CGameFilters_00c44f80).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44F80, oracle length 168 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; mov dword ptr [esp+18h],3 ; call CleanupA ; mov ecx,esi ; call CleanupB ; mov eax,[esi] ; lea ecx,[eax+14h] ; mov eax,[ecx] ; push esi ; call [eax+20h] ; lea ecx,[esi+80h] ; mov byte ptr [esp+18h],2 ; call ~CLast ; lea edi,[esi+50h] ; mov [esp+0Ch],edi ; mov dword ptr [edi],offset vtableB ; lea ecx,[edi+8] ; mov byte ptr [esp+18h],4 ; call ~CNode ; mov dword ptr [edi],offset root ; lea edi,[esi+20h] ; mov [esp+0Ch],edi ; mov dword ptr [edi],offset vtableA ; lea ecx,[edi+8] ; mov byte ptr [esp+18h],5 ; call ~CNode ; lea ecx,[esi+8] ; mov dword ptr [edi],offset root ; call ~CFirst ; ...
// Not polymorphic itself (no own vtable store); the inlined container destructors take the
// states after the class's own. The manifest label is propagated.
// Table (kit C_PKLISTS_3, 2026-12-25): the emitter with its members is that of libpk/CAmbientEvent.h (local classes named by address before), so the row writes the tables 0x012B7CA0 and
//   0x012B7CE8 of its two lists whole.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME
#include "libpk/CResourceRegistry.h"

CAmbientEmitter::~CAmbientEmitter()
{
    ReleaseSounds();
    ClearEvents();
    World->m_entries.Remove(this);
}
