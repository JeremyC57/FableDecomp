// NCreatureMode::CModeDazed::CModeDazed(CThing*) -- out-of-action mode ctor: CModeOutOfActionBase (counter 0, flag set, empty attacker pointer) then the DAZED CAnimFilterOfGroup at +0x78
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00740250, 160 bytes (padding included).
// Leaf: ??0CModeDazed@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeDazed@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeDazed@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Shape: base mode ctor @ 0x00861E00, then the inline CModeOutOfActionBase ctor (vtable 0x0126743C):
// +0x68 = 0, +0x6c = true and the CIntelligentPointer<CThing> at the unaligned +0x6d (out-of-line
// CBaseIntelligentPointer ctor 0x00A01B10, then its vtable 0x01238C6C), then this class's vtable
// 0x01267CC4 and the CAnimFilterOfGroup at +0x78 from the literal @ 0x01267D04 (default string
// 0x0099E4B0, assign 0x0099EFB0, CRC 0x004014A0 via the GetPString/GetLength accessors, temporary
// freed by 0x0099EAE0). The base is byte-packed (#pragma pack(1)): that is the real layout, the
// pointer sits at +0x6d in retail.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeOutOfActionBase.h in place of the local copies; the class table 0x01267cc4 has retail's 16 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeOutOfActionBase.h"
namespace NCreatureMode {
class CModeDazed : public CModeOutOfActionBase {
public:
    CModeDazed(CThing& thing);                                           // 0x00740250
    virtual unsigned long GetType() const;                               // slot 1, 0x007402F0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00740300
private:
    virtual long GetParticleEffectIndex() const;                         // slot 13, 0x008D6650
    virtual float GetModeDurationSeconds() const;                        // slot 14, 0x008D6660
    virtual void Recover();                                              // slot 15, 0x008DE620
    CAnimFilterOfGroup Filter;                                           // +0x78
};
CModeDazed::CModeDazed(CThing& thing)
    : CModeOutOfActionBase(thing), Filter("DAZED")
{
}
}
