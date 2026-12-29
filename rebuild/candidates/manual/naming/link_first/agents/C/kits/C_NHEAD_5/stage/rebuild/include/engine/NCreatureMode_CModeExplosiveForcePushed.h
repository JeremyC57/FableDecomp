#ifndef FABLE_NCREATUREMODE_EXPLOSIVEFORCEPUSHED_H
#define FABLE_NCREATUREMODE_EXPLOSIVEFORCEPUSHED_H
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
namespace NCreatureMode {
class CModeExplosiveForcePushed: public CTCCreatureModeManager::CModeBase {
public:
    CModeExplosiveForcePushed(CThing& parent,CThing& explosion,const CCharString& filter): CModeBase(parent),Filter(filter),PExplosion(&explosion) {}
#ifdef FABLE_RETAIL_CMODEEXPLOSIVEFORCEPUSHED_GETTYPE_UNSIGNED_LONG
    // Opt-in (rows 0x00867200, 0x008D6770): the type of the PDBs; both functions have a row of their own, so an object with the class table refers to them.
    virtual unsigned long GetType()const;                                        // 0x008680E0 ?GetType@CModeExplosiveForcePushed@NCreatureMode@@UBEKXZ
    virtual const CAnimFilterBase& GetAnimFilter()const;                         // 0x008680F0
#else
    virtual EMode GetType()const {return MODE_EXPLOSIVE_FORCE_PUSHED;}
    virtual const CAnimFilterBase& GetAnimFilter()const {return Filter;}
#endif
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void FrameUpdate();
    virtual void AnimUpdate(CAnimateThing&);
private:
    CAnimFilterOfGroup Filter;
    CIntelligentPointer<CThing> PExplosion;
};
}
#endif
