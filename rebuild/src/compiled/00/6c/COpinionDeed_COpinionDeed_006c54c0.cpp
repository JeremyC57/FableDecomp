// COpinionDeed::COpinionDeed(EOpinionDeedType, long handle, const C3DVector& position, const CThing* target, bool happening, bool isCrime, long extraData) -- record a deed: type, handle, where, the world frame it happened on, the target, the witness/happening flags (both from one argument), not yet reported, crime flag and extra data
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C54C0, length 109 bytes.
// Callees: GetWorldFrame @ 0x0049D870 (returns the global @ 0x013B89BC; manifest "GFGetPreMainMemoryUsed" is wrong),
//          CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Vtables: CIntelligentPointer<const CThing> 0x01237F1C.
// Layout: PDB COpinionDeed (0x28 bytes): DeedType +0, DeedHandle +4, Position +8, FrameHappened +0x14,
// PTarget +0x18 (CIntelligentPointer, 8 bytes), WasSearchingForWitnesses +0x20, IsStillHappening +0x21,
// IsCrimeReportedToVillage +0x22, IsCrime +0x23, ExtraData +0x24.
// Shape: the position copy goes through two alternating registers (memberwise user copy constructor of
// C3DVector); the intelligent pointer is built by its inline (T*) constructor: out-of-line base ctor, own
// vtable store, SetPItem(target). The same bool argument initialises both +0x20 and +0x21.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007bb1f0/respell/006c54c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0COpinionDeed@@QAE@W4EOpinionDeedType@@JABVC3DVector@@PBVCThing@@_N3J@Z
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
class CThing;
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionDeed.h"

COpinionDeed::COpinionDeed(EOpinionDeedType type, long handle, const C3DVector& position,
    const CThing* target, bool happening, bool crime, long extra)
    : DeedType(type), DeedHandle(handle), Position(position), FrameHappened(CWorld::GetFrame()),
      PTarget(target), WasSearchingForWitnesses(happening), IsStillHappening(happening),
      IsCrimeReportedToVillage(false), IsCrime(crime), ExtraData(extra)
{
}
