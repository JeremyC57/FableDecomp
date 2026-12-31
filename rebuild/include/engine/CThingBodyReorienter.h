#ifndef FABLE_ENGINE_CTHINGBODYREORIENTER_H
#define FABLE_ENGINE_CTHINGBODYREORIENTER_H
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
class CThingBodyReorienter {
public:
    void ReorientBodyYZForSlopes();
#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_SETSTILLCHECKINGFORREORIENTATIONANGLE_ONE
    void SetStillCheckingForReorientationAngle(bool checking);   // opt-in (row 0x00863260): both PDBs, 0x00863260. Declaration only.
#endif
#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_CTOR_ONE
    CThingBodyReorienter(CThing& body);                                 // opt-in (rows 0x00663490, 0x00863750): both PDBs, 0x00863750. Declaration only.
#endif
#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
    // NFB7 opt-in (row 0x00668ED0 boost::checked_delete<CThingBodyReorienter>): Ego_r.pdb 0x00832BB0 / FableWin.pdb 0x02834080 ??1CThingBodyReorienter@@QAE@XZ, out of
    // line in retail at 0x00863790 (landed under that spelling). Declaration only.
    ~CThingBodyReorienter();                                            // 0x00863790
#endif
#ifdef FABLE_RETAIL_CHECK_BODY_REORIENTATION_PASS30
    void UpdateBodyReorienation();                                      // 0x00863E10
#endif
private:
#ifdef FABLE_RETAIL_CHECK_BODY_REORIENTATION_PASS30
    // Ego_r 008325F0 and FableWin 02834530 identify this private method.
    void CheckForNewBodyReorientationAngle();                           // 0x008637D0
#endif
#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_FILL
    // Opt-in (row 0x00863CA0): ?FillBodyReorientationPossibleIntersecting@CThingBodyReorienter@@AAEXXZ (private) and the accessor GetThingSearchTools, which
    // Fable.exe expands (private): both in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Needs engine/CMainGameComponent.h and engine/CWorld.h before. No layout change.
    class CThingSearchTools& GetThingSearchTools() const { return CMainGameComponent::Get()->GetWorld().GetThingSearchTools(); }
    void FillBodyReorientationPossibleIntersecting();                   // 0x00863CA0
#endif
    enum ERotationDirection { RD_NULL, RD_CLOCKWISE, RD_ANTI_CLOCKWISE };
    bool BodyReorientationDone, ReorientingBody;
    long ReorientationCount;
    bool StillCheckingForNewBodyReorientationAngle, HaveFinalReorientationAngle;
    float FinalReorientationAngleXY;
    ERotationDirection RotationDirection;
    bool HasPossibleIntersectingThings;
    std::vector<CIntelligentPointer<CThing> > PossibleIntersectingThings;
    CThing* Body;
};
#endif
