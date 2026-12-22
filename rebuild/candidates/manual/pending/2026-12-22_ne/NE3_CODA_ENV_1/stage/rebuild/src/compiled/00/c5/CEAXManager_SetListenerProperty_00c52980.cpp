// CEAXManager::SetListenerProperty(const void* set, unsigned long id, void* data, unsigned long size) -- write a global (listener) EAX property: in software mode create the listener state on first use (from the manager's block), set the property on the listener effect and queue the commit of the flags it reports; in hardware mode forward to the hardware EAX object; 0 for any other mode
// Leaf: ?SetListenerProperty@CEAXManager@@QAEJPBXKPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C52980, length 134 bytes (+ int3 padding); `ret 10h`; thiscall on the
// EAX manager (the class of this chunk's 0x00C4E380 / 0x00C51F00; global @ 0x0143BB70). No direct callers (a vtable or
// pointer use).
// Callees: CCodaContext::CreateEnvironment 0x00C3DDE0 on CODA 0x0143BB58, CCodaEnvironment::SetParams 0x00C40830 (copies the
// 0x6c-byte parameters) and Commit 0x00C40D10, the listener effect's 0x00C68F90 (manifest "CDrawGuildSeal_SetPropertyEx"), QueueCommit 0x00C51A20
// with a null voice, and in hardware mode a tail jump to 0x00C3EB60 on the pointer 0x0143BB5C (landed
// "CScriptThing::func_00c3eb60").
// The catalog label "NormalizeProjectionAndSerialize" is propagated; descriptive name (libpk, no PDB/RTTI); "listener"
// is inferred from the null voice handed to the effect and to QueueCommit.
// Shape: the result accumulator with `break`s gives retail's `xor eax,eax ; sub ecx,eax` dispatch and the shared
// `ret 10h`; case 1 becomes `pop esi ; jmp` (identical stack arguments); `dirty` is homed in the unused `set` slot.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"                        // CODA 0x0143BB58

struct CHardwareEAX {
    long SetProperty(const void* set, unsigned long id, void* data, unsigned long size);   // 0x00C3EB60
};
extern CHardwareEAX* g_pHardwareEAX;                // 0x0143BB5C

struct _CHANGES;
class CEAXListener {
public:
    int EAX4FXSlot(unsigned long slot, unsigned long property, void* value, unsigned long size, _CHANGES** changes);   // 0x00C68F90 (GameCODA 2.10 CODAApi.lib ?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z; naming kit n07)
};

struct CEAXVoice;

struct CEAXManager {
    unsigned char       _pad0[4];
    CCodaEnvironment*   m_pEnvironment;             // +0x04
    CENVIRONMENT        m_environmentParams;        // +0x08
    unsigned char       _pad74[0xe4 - 0x74];
    CEAXListener*       m_pListenerEffect;          // +0xe4
    long                m_mode;                     // +0xe8 (0: software EAX, 1: hardware)
    void QueueCommit(unsigned long dirty, CEAXVoice* voice);   // 0x00C51A20
    long SetListenerProperty(const void* set, unsigned long id, void* data, unsigned long size);
};

long CEAXManager::SetListenerProperty(const void* set, unsigned long id, void* data, unsigned long size)
{
    long result = 0;
    switch (m_mode) {
    case 0: {
        if (!m_pEnvironment) {
            m_pEnvironment = CODA.CreateEnvironment();
            m_pEnvironment->SetParams(m_environmentParams);
            m_pEnvironment->Commit();
        }
        unsigned long dirty = 0;
        result = m_pListenerEffect->EAX4FXSlot(0, id, data, size, (_CHANGES**)&dirty);
        QueueCommit(dirty, 0);
        break;
    }
    case 1:
        result = g_pHardwareEAX->SetProperty(set, id, data, size);
        break;
    }
    return result;
}