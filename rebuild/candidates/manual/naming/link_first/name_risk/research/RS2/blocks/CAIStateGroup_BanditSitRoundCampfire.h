// CAIStateGroup_BanditSitRoundCampfire: class body of headers/CAIStateGroup_BanditSitRoundCampfire.h (complete header there)
class CAIStateGroup_BanditSitRoundCampfire:public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void Update();
    virtual bool IsRunnable();
    virtual bool IsStillValid() const;
    virtual void OnReplace();
    virtual bool InitCreaturePosition();

private:
 CThingObject* GetPNearCampfire()const;
 CIntelligentPointer<CThingObject> PCampfire;
 long SeatPosIndex;bool GotSeatPos;bool Sitting;
 unsigned long FrameToNextSitOnSeat,FrameToNextCheckIsRunnable;
 bool WasCarryingWeapon;
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009022AA CAIStateGroup_BanditSitRoundCampfire::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FF4A2 ??0CAIStateGroup_BanditSitRoundCampfire@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static
    // factory ?Alloc@CAIStateGroup_BanditSitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Also the vtable-slot-12
    // override ?Update@CAIStateGroup_BanditSitRoundCampfire@@UAEXXZ (Ego_r.pdb + FableWin.pdb; public virtual): CAIStateGroupBase::Update
    // is pure, so without it the class is abstract. Declarations only, no layout change.
public:
    CAIStateGroup_BanditSitRoundCampfire();                               // 0x008FF4A2
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
    public: 
#endif
};
