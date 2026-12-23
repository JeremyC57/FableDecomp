#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONFLYINGBASE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONFLYINGBASE_H

#include "engine/CTCCreatureModeManager.h"
#include "engine/CCardinalSpline.h"

class CAnimateThing;
namespace NCreatureMode {
// Ego_r layouts and FableWin TPI 0x2B550. Retail CCardinalSpline is four bytes smaller than Ego_r's.
class CModeDragonFlyingBase : public CTCCreatureModeManager::CModeBase {
public:
#ifdef FABLE_RETAIL_CMODEDRAGONFLYINGBASE_INLINE_CTOR
    // Retail opt-in (editor ED2, 2026-12-23, rows 0x00743780, 0x007437C0, 0x007438A0, 0x008DDFB0): FableWin ??0CModeDragonFlyingBase@NCreatureMode@@QAE@AAVCThing@@@Z (0x024BFB00); retail has it
    // expanded in the constructors of the derived modes (0x007437C0: CModeBase 0x0073EAC0, then the spline). Needs FABLE_RETAIL_CMODEBASE_CTOR.
    CModeDragonFlyingBase(CThing& thing) : CTCCreatureModeManager::CModeBase(thing) { }
#else
    CModeDragonFlyingBase(CThing& thing);
#endif
    virtual void AnimUpdate(CAnimateThing& anim);
#ifndef FABLE_RETAIL_CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR
    // Retail opt-in (editor ED2, 2026-12-23, rows 0x00742FD0, 0x00743780 and the constructors of the derived modes): both PDBs flag this destructor as compiler-generated (tpi_flags.py: COMPGEN in Ego_r and
    // FableWin), and retail's 0x00742FD0 stores no table of its own class. Defined, the class declares none. No layout change.
    virtual ~CModeDragonFlyingBase();
#endif
protected:
    CCardinalSpline FlightSpline;
    float SplinePercentageComplete;
    float LegAnimAlpha;
};

FABLE_STATIC_ASSERT(sizeof(CModeDragonFlyingBase) == 0x38);
}
#endif
