#ifndef FABLE_ENGINE_CSTEERINGAGENT_H
#define FABLE_ENGINE_CSTEERINGAGENT_H
#include "engine/CNavigatorExternalInterface.h"
class CSB;class CSBInput;class CSBConstraint;
// Layout: original Ego_r private fields, adjusted only for retail4-byte STLport lists.
// Original donor031A9B40/031AC5D0/031AC5F0 confirms Reset and both getters.
class CSteeringAgent {
private:
    const CNavigatorExternalInterface * NavigatorInterface;
    bool DummyObstacle;
    float RepulsionMultiplier;
    std::list<CSB *,std::allocator<CSB *> > SteeringBehaviours;
    std::list<CSBInput *,std::allocator<CSBInput *> > SteeringBehaviourInputs;
    std::list<CSBConstraint *,std::allocator<CSBConstraint *> > SteeringBehaviourConstraints;
    float CurrentMaxSpeed;
    float CurrentSpeed;
    C2DVector Goal;
    C2DVector NextGoal;
    int TimeToReacquireGoal;
    float DistCutoff;
    C2DVector Steer;
    float BestDistLeft;
    float BestDistRight;
    float BestNextDistLeft;
    float BestNextDistRight;
    float ProximityForArrival;
    int TimeSinceBestApproach;
    float BestApproach;
    bool Wandering;
    bool MovingForwards;
    bool RecalcWidth;
    bool AddWaypoint;
    bool AvoidDynamicObstacles;
    bool AvoidDynamicObstaclesUntilNextWaypoint;
    bool HasWanderedDuringThisSection;
    bool FailPath;
    bool OnDirectApproach;
public:
#ifdef FABLE_RETAIL_CSBIAGENTS_PROCESS_PASS28
    CSteeringAgent(const CNavigatorExternalInterface* navigator, bool dummy);
#ifdef FABLE_RETAIL_SB_CORRIDOR_PASS29
    float GetForwardNavigationWidthExtension() const {return NavigatorInterface->GetForwardNavigationWidthExtension();}
    C2DVector GetOrientation() const {return NavigatorInterface->PeekNavigatorOrientation();}
#endif
    float GetDistCutoff() const { return DistCutoff; }
    const C2DVector& GetGoal() const { return Goal; }
    bool IsDead() const { return NavigatorInterface->IsDead(); }
    float PeekBestDistRight() const { return BestDistRight; }
    float PeekBestDistLeft() const { return BestDistLeft; }
#endif
#ifdef FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST
 // Opt-in (row 0x00A1BFC0): Ego_r.pdb and FableWin.pdb ?CreateLineList@CSteeringAgent@@QAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z.
 void CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >& lines);   // 0x00A1B470
#endif
#ifdef FABLE_RETAIL_CSTEERINGAGENT_MOVETOWARD_PASS26
 // Both PDBs and original031ac720 dispatch/accessor chain.
 void SetCurrentMaxSpeed(float speed){CurrentMaxSpeed=speed;}
 void SetAvoidDynamicObstacles(bool avoid){AvoidDynamicObstacles=avoid;}
 void Process();
 const C2DVector& GetSteer()const{return Steer;}
 bool GetRecalcWidth(){return RecalcWidth;}
 bool GetAddWaypoint(){return AddWaypoint;}
 float& GetBestDistLeft(){return BestDistLeft;}
 float& GetBestDistRight(){return BestDistRight;}
#endif
#ifdef FABLE_RETAIL_STEERING_PROCESS_PASS29
 float GetCurrentMaxSpeed() const { return CurrentMaxSpeed; }
 float GetProximityForDirectApproach() const { return NavigatorInterface->GetProximityForDirectApproach(); }
 void SetPathFailed() { FailPath = true; }
#endif
#ifdef FABLE_RETAIL_CSTEERINGAGENT_DTOR_DECL
 // Opt-in (row 0x004D959D): the destructor, out of line in retail (Ego_r.pdb, FableWin.pdb ??1CSteeringAgent@@QAE@XZ). Declaration only.
 ~CSteeringAgent();                                                    // 0x00A1C950
#endif
 bool HasFailedPath() {return FailPath;}
 void Reset() {TimeSinceBestApproach=0;HasWanderedDuringThisSection=false;AvoidDynamicObstaclesUntilNextWaypoint=true;FailPath=false;}
 float GetProximityForArrival() {return ProximityForArrival;}
 void SetProximityForArrival(float proximity) {ProximityForArrival=proximity;}
 void SetGoal(const C2DVector &, const C2DVector &);
 bool IsCurrentNavigabilityBetter();
#ifdef FABLE_RETAIL_NAV_WIDTH_PASS30
    float GetMaxDist() { return GetRadius(false) * 10.0f; }
#endif
#ifdef FABLE_RETAIL_CSTEERINGAGENT_ACCESSORS
 // Retail opt-in (chunk Q17, row 0x00A87700 CSBCAgents::Process): the FableWin.pdb inline accessors (no Ego_r.pdb or Fable.exe copy),
 // the bodies the landed CSBAgents::Process 0x00A873E0 models: ?GetTarget@CSteeringAgent@@QBEPBV1@XZ (slot 14 GetPThingToNotAvoid),
 // ?IsPlayer@CSteeringAgent@@QBE_NXZ (slot 20), ?GetPosition@CSteeringAgent@@QBE?AVC2DVector@@XZ (slot 8 PeekNavigatorPosition2D),
 // ?GetRadius@CSteeringAgent@@QBEM_N@Z (slot 6 PeekNavigatorRadius), ?IsWandering@CSteeringAgent@@QBE_NXZ (+0x5C) and
 // ?GetAvoidDynamicObstacles@CSteeringAgent@@QBE_NXZ (+0x60). No layout change.
 const CSteeringAgent* GetTarget() const {return NavigatorInterface->GetPThingToNotAvoid();}
 bool IsPlayer() const {return NavigatorInterface->IsPlayer();}
 C2DVector GetPosition() const {return NavigatorInterface->PeekNavigatorPosition2D();}
 float GetRadius(bool physical) const {return NavigatorInterface->PeekNavigatorRadius(physical);}
 bool IsWandering() const {return Wandering;}
 bool GetAvoidDynamicObstacles() const {return AvoidDynamicObstacles;}
#endif
};
FABLE_STATIC_ASSERT_AT(59,sizeof(CSteeringAgent)==0x68);
#endif
