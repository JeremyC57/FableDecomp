#!/usr/bin/env python3
# hdr2.py [TREE] : inc/engine/CThingAICreature.h and CThingPlayerCreature.h from the tree's present headers
import sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=(sys.argv[1] if len(sys.argv)>1 else S+'wt_cb2_h')+'/rebuild/include/engine/'; O=S+'lanes/CB2/r/C_THINGTAB_2/inc/engine/'
def ed(name,reps):
    t=open(W+name).read()
    for a,b in reps:
        assert t.count(a)==1,(name,a[:60],t.count(a)); t=t.replace(a,b)
    open(O+name,'w').write(t)
P='#ifdef FABLE_RETAIL_CTHINGAICREATURE_'
V=lambda s: '    virtual %s;'%s
def vl(L): return ''.join((V(d)).ljust(100)+' // slot %d, 0x%s\n'%(n,a) for n,a,d in L)
ed('CThingAICreature.h',[
('class CThingAICreature : public CThingCreatureBase {\n#ifdef FABLE_RETAIL_FOOD',P+'''TYPED_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
class CThingBuilding; class CBrainOutput; class CAIBrain; class CVillageTask;
#endif
class CThingAICreature : public CThingCreatureBase {
#ifdef FABLE_RETAIL_FOOD'''),
('    unsigned char _pad_0x160[0x68];                                      // +0x160 RelationshipsInit .. MaxFlyingSpeed (Ego_r.pdb members, opaque)\n',P+'''TYPED_MEMBERS
    // Opt-in (account C, 2026-12-26, rows 0x00831F80 / 0x008320C0): the members of both PDBs with their types, at the retail offsets the
    // constructor and the destructor read. Same size as the opaque bytes. Not with FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING.
    class CRelationshipsInit;
    CCountedPointer<CRelationshipsInit> RelationshipsInit;               // +0x160
    CIntelligentPointer<CThingBuilding> HomeBuilding;                    // +0x168
    CIntelligentPointer<CThingBuilding> WorkBuilding;                    // +0x170
    CIntelligentPointer<CThingAICreature> FatherCreature;                // +0x178
    CIntelligentPointer<CThingAICreature> MotherCreature;                // +0x180
    CIntelligentPointer<CThingAICreature> SpouseCreature;                // +0x188
    CCharString OverridingBrainName;                                     // +0x190
    std::list<CEnginePrimitiveHandle> DebugRenderHandles;                // +0x194
    unsigned long MoodSprite;                                            // +0x198
    unsigned long MoodSpriteCounter;                                     // +0x19C
    CCountedPointer<CBrainOutput> PCurrentBrainOutput;                   // +0x1A0
    CCountedPointer<CAIBrain> PBrain;                                    // +0x1A8
    float WFTimeLastDamaged;                                             // +0x1B0
    CVillageTask* VillageTaskPerforming;                                 // +0x1B4
    float MaxWalkingSpeed;                                               // +0x1B8
    float MaxJoggingSpeed;                                               // +0x1BC
    float MaxRunningSpeed;                                               // +0x1C0
    float MaxFlyingSpeed;                                                // +0x1C4
#else
    unsigned char _pad_0x160[0x68];                                      // +0x160 RelationshipsInit .. MaxFlyingSpeed (Ego_r.pdb members, opaque)
#endif
'''),
('};\n#ifdef FABLE_RETAIL_CTHINGAICREATURE_WIFE_QUERIES\ninline bool',''''''+P+'''OVERRIDES
    // Opt-in (account C, 2026-12-26, rows 0x00831F80 / 0x008320C0): the whole class table 0x0127293C (93 slots), with
    // FABLE_RETAIL_CTHING_ORIGINAL_VTABLE (slots 90, 91, 92) and FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION (slot 41). Slots from Fable.exe,
    // spellings and access from both PDBs. Declarations only, no layout change. Not with _VSLOTS / _VSLOTS2.
public:
    virtual ~CThingAICreature();                                         // 0x008320C0 (written in both PDBs, public)
'''+vl([(2,'008304A0','void Save(CCharString&)'),(3,'00830FE0','bool SerialiseGameState(class CPersistContext&)'),(4,'008315C0','bool ConstructFromLevelScript(const char*)'),(9,'00832260','void InitialActivate()'),(11,'00832E60','void OnDie()'),(12,'00830D80','void OnKill()'),(19,'00834760','bool WorldUpdate()'),(20,'0082FD90','void WorldUpdateBulletTime()'),(22,'00835900','bool IsEntitySerialisable() const'),(25,'00830150','bool DrawGetEditDrawInfo(float, class CEditEngineDrawInfo*) const'),(33,'0082FE90','bool DrawIsDisplayingInformation() const'),(34,'00830CB0','bool DrawGetThingDisplayInformation(class CThingDrawInformation*) const'),(36,'00833C00','bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&)'),(42,'0082FE00','void OnNonKillingLevelUnload()'),(43,'00833BA0','void OnLevelUnload()'),(45,'00830350','void SetPositionUsingBrain()'),(47,'00835910','bool IsAffectedByDamage() const'),(48,'00830140','unsigned long GetProperties() const'),(65,'008329B0','void OnHit(class CHitParameters&)'),(76,'00835950','bool IsControlled() const'),(77,'00835940','bool IsPlayerCharacter() const'),(78,'00830310','float GetMaxPushingSpeed(const C3DVector&) const'),(79,'00830000','float GetMaxWalkingSpeed(const C3DVector&) const'),(80,'0082FF70','float GetMaxJoggingSpeed(const C3DVector&) const'),(81,'0082FED0','float GetMaxRunningSpeed(const C3DVector&) const'),(82,'0082FF60','float GetMaxSprintingSpeed(const C3DVector&) const'),(83,'00830090','float GetMaxFlyingSpeed(const C3DVector&) const'),(84,'008300A0','float GetMaxHoverSpeedSlow(const C3DVector&) const'),(85,'008300B0','float GetMaxHoverSpeedMedium(const C3DVector&) const'),(86,'008300C0','float GetMaxHoverSpeedFast(const C3DVector&) const'),(87,'00830300','float GetMaxAcceleration() const'),(88,'00835930','bool IsToUnsheatheItemsAfterCutscenes() const')])+'protected:\n'+vl([(8,'00833A70','bool OnCreate()'),(14,'008337B0','void OnSetInLimbo(bool)'),(73,'00830F20','bool AnimExists(const CCharString&, bool) const'),(74,'00830110','bool IsNewAttackerGreaterThreat(const CThingCreatureBase&, const CThingCreatureBase&) const')])+'''public:
#endif
'''+P+'''CONSTRUCT
    // Opt-in (account C, 2026-12-26, row 0x00830360): both PDBs ?ConstructFromParams@CThingAICreature@@IAE_NJABVC3DVector@@JABVCThingAICreatureInit@@@Z,
    // protected. Declaration only.
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& position, long creationType, const CThingAICreatureInit& init);   // 0x00830360
public:
#endif
};
#ifdef FABLE_RETAIL_CTHINGAICREATURE_WIFE_QUERIES
inline bool'''),
])
P='#ifdef FABLE_RETAIL_CTHINGPLAYERCREATURE_'
ed('CThingPlayerCreature.h',[
(P+'VSLOTS\n',P+'''OVERRIDES
    // Opt-in (account C, 2026-12-26, rows 0x0052AB20 / 0x006AA230): the whole class table 0x012457FC (93 slots), with _ONDIE, _PREONKILL,
    // _ONHIT_PASS26, _ONCOLLISION, _WORLDUPDATE and _WORLDUPDATEBULLETTIME. Slots from Fable.exe, spellings and access from both PDBs.
    // Declarations only, no layout change. Not with _VSLOTS / _VSLOTS2 (those two together put FeelsGravity in front of GetCurrentGraphic).
public:
    virtual ~CThingPlayerCreature();                                     // 0x006AA230 (written in both PDBs, public)
'''+vl([(3,'006A98F0','bool SerialiseGameState(class CPersistContext&)'),(4,'006A9960','bool ConstructFromLevelScript(const char*)'),(7,'006A94B0','void CopyGameState(const CThing&)'),(25,'006A98C0','bool DrawGetEditDrawInfo(float, class CEditEngineDrawInfo*) const'),(26,'006A9550','void DrawUpdate(const class CInterpolationInfo*)'),(33,'006A9560','bool DrawIsDisplayingInformation() const'),(34,'006A9D10','bool DrawGetThingDisplayInformation(class CThingDrawInformation*) const'),(47,'0052ABA0','bool IsAffectedByDamage() const'),(76,'0052ABB0','bool IsControlled() const'),(77,'0052ABE0','bool IsPlayerCharacter() const'),(78,'006A9C20','float GetMaxPushingSpeed(const C3DVector&) const'),(79,'006A98A0','float GetMaxWalkingSpeed(const C3DVector&) const'),(80,'0052ABC0','float GetMaxJoggingSpeed(const C3DVector&) const'),(81,'006A9890','float GetMaxRunningSpeed(const C3DVector&) const'),(82,'006A9880','float GetMaxSprintingSpeed(const C3DVector&) const'),(83,'006A98B0','float GetMaxFlyingSpeed(const C3DVector&) const'),(84,'006A9C30','float GetMaxHoverSpeedSlow(const C3DVector&) const'),(85,'006A9C40','float GetMaxHoverSpeedMedium(const C3DVector&) const'),(86,'006A9C50','float GetMaxHoverSpeedFast(const C3DVector&) const'),(87,'006A9C10','float GetMaxAcceleration() const'),(88,'0052ABD0','bool IsToUnsheatheItemsAfterCutscenes() const')])+'protected:\n'+vl([(8,'006A9EF0','bool OnCreate()'),(90,'006A99C0','const class CEngineGraphic* GetCurrentGraphic() const')])+'public:\n'+vl([(91,'006A9570','bool FeelsGravity() const'),(92,'006A9870','EControlledMovementType GetControlledMovementType() const')])+'#endif\n'+P+'VSLOTS\n'),
])
ed('CCombatManager.h',[('#ifdef FABLE_RETAIL_CCOMBATMANAGER_ISATTACKING\n','''#ifdef FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERDESTROYEDCOMBATANT
    // Opt-in (account C, 2026-12-26, row 0x006AA230): both PDBs ?DeregisterDestroyedCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z.
    // Declaration only.
    void DeregisterDestroyedCombatant(class CThingCreatureBase& creature);   // 0x006ED9E0
#endif
#ifdef FABLE_RETAIL_CCOMBATMANAGER_ISATTACKING
''')])
