// CAmbientSource::CAmbientSource(CSoundEmitter*, void*) -- EH-framed constructor: the owner and data stored at +0/+4, the two container members at +8 (vtable 0x012B7F88) and +0x38 (vtable 0x012B7FD0) constructed inline (root node pointer, node built with 0 @ 0x00C194F0; states 0..2), `this` added to the owner's registry at +0x28 (virtual slot 9, state 3), then the input streams opened (@ 0x00C47050) and the solid-to-thing filters created (@ 0x00C470E0)
// Leaf: ??0CAmbientSource@@QAE@PAVCSoundEmitter@@PAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ??0CPredicateOwner_00c47340@@QAE@PAUCOwner_00c47340@@PAX@Z. Descriptive: libpk has no PDB or RTTI. The class is the ambient source of the landed CreateTriggers 0x00C47050 and
//   CreateChannels 0x00C470E0, which the constructor calls; the row writes the tables 0x012B7F88 and 0x012B7FD0 of its two lists whole through the shared classes (one slot each before).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C47340, oracle length 167 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov eax,[owner] ; push esi ; mov esi,ecx ; mov ecx,[data] ; mov [esi],eax ; lea eax,[esi+8] ; mov [esi+4],ecx ; lea ecx,[eax+8] ; mov [esp+4],esi ; mov [esp+18h],eax ; mov [eax+4],ecx ; push 0 ; mov dword ptr [esp+14h],0 ; mov dword ptr [eax],offset vtableA ; call CNode::CNode ; lea eax,[esi+38h] ; lea ecx,[eax+8] ; mov dword ptr [esp+10h],1 ; mov [esp+18h],eax ; mov [eax+4],ecx ; push 0 ; mov byte ptr [esp+14h],2 ; mov dword ptr [eax],offset vtableB ; call CNode::CNode ; mov eax,[esi] ; mov edx,[eax+28h] ; lea ecx,[eax+28h] ; push esi ; mov byte ptr [esp+14h],3 ; call [edx+24h] ; mov ecx,esi ; call OpenInputStreams ; mov ecx,esi ; call CreateSolidToThingFilters ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 8
// The constructor counterpart of the destructor landed at 0x00C473F0. The manifest label is
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CSoundEmitter.h"

CAmbientSource::CAmbientSource(CSoundEmitter* owner, void* definition)
    : m_pOwner(owner), m_pDefinition(definition), m_triggers(0), m_channels(0)
{
    m_pOwner->m_entries.Add(this);
    CreateTriggers();
    CreateChannels();
}
