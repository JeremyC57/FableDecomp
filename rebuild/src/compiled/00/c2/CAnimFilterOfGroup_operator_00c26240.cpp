// CStreamBuffer::GetData(CSoundEventManager* manager) -- the buffer's data address: the manager's pool pointer for m_handle plus the offset kept at +0x08
// Flags: none
// Leaf: ?GetData@CStreamBuffer@@QAEJPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26240, 29 bytes: push esi ; mov esi,ecx ; mov eax,[esi+4] ; mov ecx,[esp+8] ; push eax ; add ecx,360h ;
//   call PKCHandleBasedMemoryPool::GetPointerFromHandle (0x00C28380) ; add eax,[esi+8] ; pop esi ; ret 4.
// Respell (agent DEF68, 2026-12-09, run sbuf; PRIORITY beh60 line 0x00C26240): was ?Call@CAnimFilterOfGroup@@QAEHPAVCAnimationEntry@@@Z with the callee
//   as ?Compute@SubObjectAt360@@QAEHH@Z, a propagated catalog label (CAnimFilterOfGroup::operator()) on a body that is not that function. It is the libpk
//   stream buffer's data getter: the landed caller 0x00C271F0 (CPhysicalPlayer::Play) calls it as CStreamBuffer::GetData(manager) on the event's buffer
//   and binds this spelling; the sibling 0x00C26260 CStreamBuffer::GetPoolData is the same body without the +8 add; the callee is the landed
//   ?GetPointerFromHandle@PKCHandleBasedMemoryPool@@QAEPAXJ@Z (0x00C28380) on the manager's pool at +0x360.
// Name: descriptive (libpk has no PDB; rebuild/oracles/descriptive_names.tsv line, basis there). m_dataSize is the landed rows' name for +0x08.
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA
#include "libpk/CStreamBuffer.h"
#include "libpk/CSoundEventManager.h"

long CStreamBuffer::GetData(CSoundEventManager* manager)
{
    return (long)manager->m_pool.GetPointerFromHandle(m_handle) + m_dataSize;
}
