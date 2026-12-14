// CEAXListener::~CEAXListener() -- free the queued events, then delete every source node still on the list
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C60930, 98 bytes (thiscall; EH frame for the CCodaObjectBase base, vtable stores
//   0x012B9340 on entry and the base 0x012B5868 on exit).
// Callees: DeleteChangesList 0x00C60410 (frees the +0x3c4 event queue), each node's deleting destructor through vtable slot 0.
// Identity: the manifest's "CDrawGuildSeal_Destructor" is a propagated label. The deleting wrapper is 0x00C60AD0 (landed
//   as a CLandscapeBackgroundPatch `??_G`); the vtable 0x012B9340 is the EAX 4.0 context's. Descriptive name.
// Shape: the node is read once before the loop and re-read at the bottom, while the loop TESTS the member
//   (`mov ecx,[esi+8]; mov eax,ecx; test eax,eax`): `while (node)`, `for (...; node; node = m_pSources)` and
//   `while ((node = m_pSources) != 0)` all drop the copy (96 bytes); `while (m_pSources) { node = m_pSources; ... }`
//   reloads and null-checks the delete (103).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c60930 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CEAXListener@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

inline CCodaObjectBase::~CCodaObjectBase() {}

CEAXListener::~CEAXListener()
{
    DeleteChangesList();
    CEAXBufferList* node = m_lpBufferList;
    while (m_lpBufferList)
    {
        m_lpBufferList = node->lpNext;
        delete node;
        node = m_lpBufferList;
    }
}
