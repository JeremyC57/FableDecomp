"""hed.py: the header edits of C_NMIX_24 (all behind switches that are off by default) -> hdr/engine; lays them over t and x"""
import os,shutil
B='SCRATCH/lanes/CD2/'; W=B+'tree/rebuild/include/'; H=B+'x24/hdr/'; os.makedirs(H+'engine',exist_ok=True); T={}
def ed(f,*p):
    t=open(W+'engine/'+f,newline='').read()
    for a,b in p:
        assert t.count(a)==1,(f,t.count(a),a[:80]); t=t.replace(a,b)
    T[f]=t
ed('C3DAnimationStats.h',(""" bool HasEvent(const class CCharString& name) const;
#endif
""",""" bool HasEvent(const class CCharString& name) const;
#endif
#ifdef FABLE_RETAIL_C3DANIMATIONSTATS_EVENTTIME
 // Opt-in (rows 0x006F9130 0x006F9790 0x00A36DF0): GetEventTime Ego_r.pdb, FableWin.pdb, Ego_d.pdb, out of line; GetDuration FableWin.pdb, Ego_d.pdb, inline.
 float GetEventTime(const class CCharString& name) const;   // 0x00A4EAE0
 float GetDuration() const { return Duration; }
#endif
"""))
ed('C3DMeshObject.h',(""" bool HasEvent(const CCharString&, const C3DAnimationBlendState&, const C3DAnimationManager&) const;
#endif
""",""" bool HasEvent(const CCharString&, const C3DAnimationBlendState&, const C3DAnimationManager&) const;
#endif
#ifdef FABLE_RETAIL_C3DMESHOBJECT_GETEVENTTIME
 // Opt-in (row 0x00A36DF0): Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declaration only.
 float GetEventTime(const CCharString& name, const C3DAnimationBlendState& blend_state, const C3DAnimationManager& manager) const;   // 0x00A36DF0
#endif
"""))
ed('CTCShopKeeper.h',("""    CThingCreatureBase* GetCustomer() const;                             // 0x00798D80
""","""    CThingCreatureBase* GetCustomer() const;                             // 0x00798D80
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_REPRESSOPINIONS
    // Opt-in (row 0x00773C00): ?RepressOpinions@CTCShopKeeper@@QAEX_N@Z, Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declaration only.
    void RepressOpinions(bool repress);                                  // 0x007996B0
#endif
"""))
t=open(W+'engine/CTCTavernBar.h').read(); n=t.split('\n').index('FABLE_STATIC_ASSERT(sizeof(CTCTavernBar)==0x20);')+1
ed('CTCTavernBar.h',("""    virtual void OnInitialActivate();
private:
""","""    virtual void OnInitialActivate();
#ifdef FABLE_RETAIL_CTCTAVERNBAR_JUGS
    // Opt-in (rows 0x007B9F60 0x00969470): both public in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
    CIntelligentPointer<CThingObject> GetJug(long slot);                 // 0x007B9F60
    bool GetEmptyJugSlot(CThing& creature, class C3DVector& pos, class CRightHandedSet& rh_set, long& action_point, long& slot);   // 0x007BA1D0
#endif
private:
"""),('FABLE_STATIC_ASSERT(sizeof(CTCTavernBar)==0x20);','FABLE_STATIC_ASSERT_AT(%d, sizeof(CTCTavernBar)==0x20);'%n))
ed('CAIStateGroupBase.h',("""    void Terminate();                                                    // 0x008FCF40 ?Terminate@CAIStateGroupBase@@QAEXXZ
""","""    void Terminate();                                                    // 0x008FCF40 ?Terminate@CAIStateGroupBase@@QAEXXZ
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
    // Opt-in (rows 0x0088B870 0x0088BAC0 0x0088BCB0 0x008FCF50): the calls of CAIBrain, public in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
    bool IsRunnableMain();                                               // 0x008FCF10
    void ClearTerminateFlag();                                           // 0x008FCF50
    void CleanupMain();                                                  // 0x008FD050
#endif
"""))
ed('CAIBrain.h',("""    CBrainUpdateZone*   PCurrentUpdateZone;                  // +0xa0
""","""#ifdef FABLE_RETAIL_CAIBRAIN_UPDATE
    const CBrainUpdateZone* PCurrentUpdateZone;              // +0xa0, what GetUpdateZone gives back
#else
    CBrainUpdateZone*   PCurrentUpdateZone;                  // +0xa0
#endif
"""),("""#ifdef FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL
""","""#ifdef FABLE_RETAIL_CAIBRAIN_UPDATE
    // Opt-in (rows 0x0088B910 0x0088BCB0): Update public, GetUpdateZone private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
public:
    bool Update(long distance, class CBrainOutput& output);              // 0x0088BCB0
private:
    const CBrainUpdateZone* GetUpdateZone(long distance) const;          // 0x0088B910
#endif
#ifdef FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL
"""))
S='FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_SEEK'
ed('CAIStateGroup_StealthSeekEnemy.h',("""class CThing;
#include "engine/CIntelligentPointer.h"
#endif
""","""class CThing;
#include "engine/CIntelligentPointer.h"
#endif
#ifdef %s
#include "engine/C3DVector.h"
class CTCPerceiveThing;
#endif
"""%S),("""    unsigned char PEnemy[0x8];                               // +0x14 CIntelligentPointer<CThing>
#endif
    float         DetectedPos_X;                             // +0x1c C3DVector::X
    float         DetectedPos_Y;                             // +0x20 C3DVector::Y
    float         DetectedPos_Z;                             // +0x24 C3DVector::Z
""","""    unsigned char PEnemy[0x8];                               // +0x14 CIntelligentPointer<CThing>
#endif
#ifdef %s
    // Opt-in (rows 0x0093C4E0 0x0093C6D0 0x0093C7B0): the vector with its type (the same bytes) and three private members of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
    C3DVector     DetectedPos;                               // +0x1c
private:
    bool IsStillRunnable(const CTCPerceiveThing& perceive) const;         // 0x0093C4E0
    void SetWhatsThatAnimation(const CTCPerceiveThing* perceive);         // 0x0093C6D0
    void MoveTowardsEnemy(const CTCPerceiveThing* perceive);              // 0x0093C7B0
#else
    float         DetectedPos_X;                             // +0x1c C3DVector::X
    float         DetectedPos_Y;                             // +0x20 C3DVector::Y
    float         DetectedPos_Z;                             // +0x24 C3DVector::Z
#endif
"""%S),("""FABLE_STATIC_ASSERT_AT(42, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos_X) == 0x1c);
FABLE_STATIC_ASSERT_AT(43, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos_Y) == 0x20);
FABLE_STATIC_ASSERT_AT(44, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos_Z) == 0x24);
""","""#ifdef %s
FABLE_STATIC_ASSERT_AT(42, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos) == 0x1c);
#else
FABLE_STATIC_ASSERT_AT(42, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos_X) == 0x1c);
FABLE_STATIC_ASSERT_AT(43, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos_Y) == 0x20);
FABLE_STATIC_ASSERT_AT(44, offsetof(CAIStateGroup_StealthSeekEnemy, DetectedPos_Z) == 0x24);
#endif
"""%S))
ed('CAIStateGroup_TavernKeeper.h',(""" bool ReceivePayment();                                       // 0x009692C0 ?ReceivePayment@CAIStateGroup_TavernKeeper@@QAE_NXZ
#endif
""",""" bool ReceivePayment();                                       // 0x009692C0 ?ReceivePayment@CAIStateGroup_TavernKeeper@@QAE_NXZ
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_UPDATE
 // Opt-in (row 0x00969470): Ego_r.pdb, FableWin.pdb and Ego_d.pdb; Update is slot 12 and protected. Declarations only.
 bool GetPaymentPoint();                                      // 0x00968860
 bool LeanOnBar();                                            // 0x009689C0
protected:
 virtual void Update();                                       // 0x00969470
#endif
"""))
ed('C3DGroup2.h',("""    long GetBoneIndex() const { return BoneIndex; }
""","""#ifdef FABLE_RETAIL_C3DGROUP2_ADDVERTEXBLEND
    // Opt-in (rows 0x00AE37D0 0x00AE8490): Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
    C3DGroup2();                                             // 0x00AC40C0
    void AddVertexBlend(const C3DVertexBlend2& blend);       // 0x00AC4110
    // FableWin.pdb and Ego_d.pdb, inline.
    long GetVertexBlendCount() const { return VertexBlends.size(); }
    const C3DVertexBlend2& PeekVertexBlend(unsigned long index) const { return VertexBlends[index]; }
#endif
    long GetBoneIndex() const { return BoneIndex; }
"""))
ed('CParticleProgram.h',("""    void ApplyTransform(const CMatrix3x4&);
    void OptimiseSpringOrder""","""#ifdef FABLE_RETAIL_CPARTICLEPROGRAM_ADDGROUP
    // Opt-in (row 0x00AE37D0): ?AddGroup@CParticleProgram@@QAEXABVC3DGroup2@@@Z, Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declaration only.
    void AddGroup(const C3DGroup2& group);                              // 0x00AE37D0
#endif
    void ApplyTransform(const CMatrix3x4&);
    void OptimiseSpringOrder"""))
ed('CThingAICreature.h',("""    bool IsAISuspended() const { return AISuspended; }
#endif
""","""    bool IsAISuspended() const { return AISuspended; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_REQUIRESAUTOPLACEMENT
    // Opt-in (row 0x0088BCB0): ?RequiresAutoPlacement@CThingAICreature@@QAE_NXZ, Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declaration only.
    bool RequiresAutoPlacement();                                        // 0x00833710
#endif
"""))
HC=open(W+'engine/CCombatActionBase.h').read(); q=HC.index('public: class CStrikeEvent;\n'); q2=HC.index('\n',q)+1; PX=HC[HC.rindex('\n',0,q-1)+1:q]
ed('CCombatActionBase.h',(PX+HC[q:q2]+HC[q2:HC.index('\n',q2)+1],PX+"""#ifdef FABLE_RETAIL_COMBAT_STRIKE_EVENT_MEMBERS
    // Opt-in (row 0x00859A70): the nested class with its members, 0x28 bytes, as in the branch above; the constructor is public in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
public:
    class CStrikeEvent {
    public:
        bool Legacy, PrimaryLegacy, Weapon;                              // +0x00
        CCharString HelperPointName;                                     // +0x04
        long StrikeEventIndex, StartFrame, EndFrame;                     // +0x08
        CIntelligentPointer<const CThing> PWeapon;                       // +0x14
        std::vector<class CThingGameObject*> StruckThingList;            // +0x1c
        CStrikeEvent(CThing* weapon, long strike_event_index, const CCharString& helper_point_name, long start_frame, bool is_weapon, bool legacy, bool primary_legacy);   // 0x0085ADB0
    };
#else
"""+HC[q:q2]+"#endif\n"+HC[q2:HC.index('\n',q2)+1]))
ed('CTCWeaponTrail.h',("""public:
    void SetLastProjectileWeaponTrailPoint(const C3DVector& point);
""","""public:
    void SetLastProjectileWeaponTrailPoint(const C3DVector& point);
#ifdef FABLE_RETAIL_CTCWEAPONTRAIL_STRIKEEVENTINDEX
    // Opt-in (row 0x00859A70): ?GetStrikeEventIndexFromEventName@CTCWeaponTrail@@QAEJABVCCharString@@@Z, Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declaration only.
    long GetStrikeEventIndexFromEventName(const CCharString& event_name);   // 0x0076DF90
#endif
"""))
NH={}
def new(f,t):
    assert not os.path.exists(W+'engine/'+f),f; T[f]=t
import sys; sys.path.insert(0,B+'x24'); import hed2; hed2.go(ed,new)
SA=B+'../../swarm/hdr/C_NTEXT_1/CTCSoundAtmosphere.h.diff'; new('CTCSoundAtmosphere.h',''.join(l[1:] for l in open(SA) if l[:1]=='+' and l[:3]!='+++'))   # the text of C_NTEXT_1, which brings this header
for f,t in T.items():
    open(H+'engine/'+f,'w',newline='').write(t)
    for d in('t','x'):
        q=B+f'x24/{d}/rebuild/include/engine/{f}'
        if d=='x' and not os.path.isdir(B+'x24/x'): continue
        if d=='x' and os.path.realpath(q)==os.path.realpath(B+f'x24/t/rebuild/include/engine/{f}'): continue
        if os.path.exists(q): os.remove(q)
        shutil.copy(H+'engine/'+f,q)
print(len(T),'headers')
