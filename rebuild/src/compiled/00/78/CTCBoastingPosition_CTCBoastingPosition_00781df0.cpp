// CTCBoastingPosition::~CTCBoastingPosition() -- kill the still-alive particle effect, destroy both intelligent pointers, then ~CTCBase
// Leaf: ??1CTCBoastingPosition@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//
// Retail 0x00781DF0, 80 bytes (ends in the tail jump to ~CTCBase). Callees:
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times on +0x2e), CThing::Kill(bool) @ 0x004C9B80,
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (+0x2e then +0x0c),
// CTCBase::~CTCBase @ 0x00686830 (tail jump; the chunk label "~CChunkedFileChunk" is propagated).
// Vtable 0x0126B24C = CTCBoastingPosition, stored first (a concrete class with a destructor body).
// Body: `if (effect && !effect->IsDead()) effect->Kill(true);` with every use of the pointer going
// through the out-of-line GetPItem (three calls, nothing cached); `test byte ptr [eax+91h],1` is the
// CThing::Dead bit (retail CThing sits 0x10 bytes below the PDB offset 0xa1). The member pointer
// objects are destroyed in reverse declaration order with no CIntelligentPointer vtable store, so the
// derived pointer template has no user-declared destructor. Byte-packed layout (PParticleEffect at
// +0x2e) as in the constructor 0x00781DA0; modelled locally because the engine header declares the
// pointer members as opaque byte arrays.

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBOASTINGPOSITION_PODIUM
#define FABLE_RETAIL_CTCBASE
class CBaseObject;

#include "engine/CThing.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;

class CBaseObjectPointer;

#include "engine/C3DVector.h"
#include "engine/CTCBoastingPosition.h"

#pragma pack(push, 1)

#pragma pack(pop)

CTCBoastingPosition::~CTCBoastingPosition()
{
    if (PParticleEffect.Get() && !PParticleEffect.Get()->IsDead())
        PParticleEffect.Get()->Kill(true);
}