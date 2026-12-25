#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_H
// NCreatureMode::CModeBriarRoseTeleportIntangible : CModeStandBase (Ego_r.pdb / FableWin.pdb names; the members are the ones the landed
// constructor row 0x008C3700 fills; 0x80 bytes, the operator new size at 0x008C1F70). Needs FABLE_RETAIL_CINTELLIGENTPOINTER. Declarations only.
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CThingCreatureBase;
namespace NCreatureMode {
class CModeBriarRoseTeleportIntangible : public CModeStandBase {
public:
    CModeBriarRoseTeleportIntangible(CThing& thing, CThingCreatureBase& target);   // 0x008C3700
    virtual unsigned long GetType() const;
    virtual bool IsRemoveOnDeactivate() const;                           // 0x008C37B0
    virtual void FrameUpdate();                                          // 0x008E8940
#ifdef FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE
    // Opt-in (account C, 2026-12-24, rows 0x008C3700 and 0x008C37C0, which emit the class table 0x0128026C): slots 4 to 6, names Ego_r.pdb + FableWin.pdb. Declarations only.
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008C37A0
    virtual void OnActivate();                                           // slot 5, 0x008E7B90
    virtual void OnDeactivate();                                         // slot 6, 0x008E7CF0
#endif
protected:
    CAnimFilterOfGroup AnimFilter;                                       // +0x68
    unsigned long Timer;                                                 // +0x74
    CIntelligentPointer<CThingCreatureBase> PTarget;                     // +0x78
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeBriarRoseTeleportIntangible) == 0x80);
#endif
