// CCodaEAX::SetEAXParams(const GUID* pGuid, int id, void* pData, int size) -- write a global (listener) EAX property: in software mode create the listener state on first use (from the manager's block), set the property on the listener effect and queue the commit of the flags it reports; in hardware mode forward to the hardware EAX object; 0 for any other mode
// Leaf: ?SetEAXParams@CCodaEAX@@QAEHPBU_GUID@@HPAXH@Z
// Name: GameCODA SDK 2.10 CODAApi.lib CodaEAX.obj, public: the same mode switch, the same three calls that make the environment, the same tail call in
//   hardware mode; the SDK body goes on with SetEAX4FXSlot, this one calls the listener and ProcessChanges itself.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C52980, length 134 bytes (+ int3 padding); `ret 10h`; thiscall on the
// EAX manager (the class of this chunk's 0x00C4E380 / 0x00C51F00; global @ 0x0143BB70). No direct callers (a vtable or
// pointer use).
// Callees: CCodaContext::CreateEnvironment 0x00C3DDE0 on CODA 0x0143BB58, CCodaEnvironment::SetParams 0x00C40830 (copies the
// 0x6c-byte parameters) and Commit 0x00C40D10, the listener effect's 0x00C68F90 (manifest "CDrawGuildSeal_SetPropertyEx"), ProcessChanges 0x00C51A20
// with a null voice, and in hardware mode a tail jump to 0x00C3EB60 on the platform of CODA, 0x0143BB58 + 4 (landed
// "CScriptThing::func_00c3eb60").
// Shape: the result accumulator with `break`s gives retail's `xor eax,eax ; sub ecx,eax` dispatch and the shared
// `ret 10h`; case 1 becomes `pop esi ; jmp` (identical stack arguments); `changes` is homed in the unused `pGuid` slot.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODAEAX_SETEAXPARAMS
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"                        // CODA 0x0143BB58
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

struct CCodaSystem {
    long SetEAXProperty(void const*, unsigned long, void*, unsigned long);   // 0x00C3EB60
};

int CCodaEAX::SetEAXParams(const GUID* pGuid, int id, void* pData, int size)
{
    int result = 0;
    switch (m_iMode) {
    case EAX_SW: {
        if (!m_pEnvFX) {
            m_pEnvFX = CODA.CreateEnvironment();
            m_pEnvFX->SetParams(m_EnvState);
            m_pEnvFX->Commit();
        }
        _CHANGES* changes = 0;
        result = m_pEAXListener->EAX4FXSlot(0, id, pData, size, &changes);
        ProcessChanges(changes, 0);
        break;
    }
    case EAX_HW:
        result = ((CCodaSystem&)CODA.GetSal()).SetEAXProperty(pGuid, id, pData, size);
        break;
    }
    return result;
}
