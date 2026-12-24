// CThingGameObject::~CThingGameObject() -- take the object off the thing manager's game-object list, destroy PThingStandingOn, then run ~CThingPhysical
// Leaf: ??1CThingGameObject@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00838A00, 40 bytes, thiscall, tail `jmp` to the base destructor.
// Identity (proven): the body stores vtable 0x01244F7C = .?AVCThingGameObject@@ (RTTI COL base array CThingGameObject -> CThingPhysical
//   -> CThing -> CClass -> CBaseObject -> CBaseClass) and chains to 0x006A5D50, which stores the CThingPhysical vtable 0x01244E84 (so it is
//   ~CThingPhysical); its callers are the ??_G of CThingGameObject (0x005298C0, vtable 0x01244F7C slot 0) and the derived destructors
//   (12 sites). Name: Ego_r.pdb ??1CThingGameObject@@UAE@XZ (landed callers already bind this spelling at 0x00529BA0).
// Callees: CThingManager::RemoveFromGameObjectList(CThingGameObject&) 0x0051DFF0 (an empty `ret 4` in the release build: Ego_r donor
//   order AddToPhysicalList, AddToGameObjectList, AddToRenderList, RemoveFromPhysicalList, RemoveFromGameObjectList, RemoveFromRenderList
//   = retail 0x0051DF60, 0x0051DF70, AddToRenderList 0x0051DF80, 0x0051DFE0 (called only by ~CThingPhysical), 0x0051DFF0 (called only
//   here), RemoveFromRenderList 0x0051E000), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PThingStandingOn +0xC0),
//   CThingPhysical::~CThingPhysical 0x006A5D50. Global: CThing::PCurrentThingManager 0x013B8A1C (private static, read through the
//   protected inline accessor CThing::GetThingManager()).
// Layout: engine/CThingGameObject.h (retail STLport sizes): PThingStandingOn +0xC0, the AddToComboMultiplierOnHit.. bitfield byte +0xC8,
//   sizeof 0xD0; engine/CThingPhysical.h gives sizeof CThingPhysical 0xC0. Both headers flatten the vptr, so the polymorphic chain is a
//   local model sized from them (the CThingDeadCreature 0x00835FD0 include pattern).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#define CThingPhysical CThingPhysicalFields
#include "engine/CThingPhysical.h"
#undef CThingPhysical
#define CThingGameObject CThingGameObjectFields
#include "engine/CThingGameObject.h"
#undef CThingGameObject
class CThingGameObject;
class CThingManager {
public:
    void RemoveFromGameObjectList(CThingGameObject& thing);      // 0x0051DFF0
};
class CCharString;
class C3DVector;
class CCharString;
class CEditEngineDrawInfo;
class CEnginePrimitivePrepareInfo;
class CHitParameters;
class CInterpolationInfo;
class CMaterialDef;
class CMemoryDataInputStream;
class CPersistContext;
class CThing;
class CThingBaseDef;
class CThingDrawInformation;
class CThingInfo;
class CThingPhysical;
class CThingPhysicalDebugInfo;
enum ECollideType;
template<class> class CDefPointer;
class CClass : public CBaseObject {
public:
    virtual ~CClass() { }                                                                         // slot 0  0x00A379E0
    virtual void Save(CCharString &);                                                          // slot 2  0x00A19AB0
};
class CThing : public CClass { public: class CSerialiseInfo; 
protected:
    virtual ~CThing();                                                                         // slot 0  0x004CD3E0
public:
    virtual void Save(CCharString &);                                                          // slot 2  0x004C9120
    virtual bool SerialiseGameState(CPersistContext &);                                        // slot 3  0x004CD1A0
    virtual bool ConstructFromLevelScript(const char *);                                       // slot 4  0x004CAA00
    virtual bool ConstructAlreadyExistingThingFromLevelScript(const char *);                   // slot 5  0x004C72B0
    virtual bool ConstructFromGameStateScript(const char *);                                   // slot 6  0x004C72C0
    virtual void CopyGameState(const CThing &);                                                // slot 7  0x004C72A0
    virtual bool OnCreate();                                                                   // slot 8  0x004C9560
    virtual void InitialActivate();                                                            // slot 9  0x004C9690
    virtual void OnInitialActivate();                                                          // slot 10  0x004C97B0
protected:
    virtual void OnDie();                                                                      // slot 11  0x004C7D50
    virtual void OnKill();                                                                     // slot 12  0x004C7CF0
    virtual bool PreOnKill();                                                                  // slot 13  0x004CD1B0
    virtual void OnSetInLimbo(bool);                                                           // slot 14  0x004CD1C0
    virtual void CreateFromDef(const CThingBaseDef &);                                         // slot 15  0x004CA930
public:
    virtual void ConstructFromBinarySave(CMemoryDataInputStream &, const CThing::CSerialiseInfo &); // slot 16  0x004CA390
    virtual bool IsToBePlacedInMap() const;                                                    // slot 17  0x004C7B80
    virtual bool ValidateThing(CCharString &) const;                                           // slot 18  0x004C7470
    virtual bool WorldUpdate();                                                                // slot 19  0x004C8050
    virtual void WorldUpdateBulletTime();                                                      // slot 20  0x004C8BA0
    virtual bool RenderUpdate(const CInterpolationInfo *);                                     // slot 21  0x004C7460
    virtual bool IsEntitySerialisable() const;                                                 // slot 22  0x004C7870
    virtual unsigned long GetChecksum() const;                                                 // slot 23  0x004C7DA0
    virtual void GetInfo(CThingInfo *) const;                                                  // slot 24  0x004C7B00
    virtual bool DrawGetEditDrawInfo(float, CEditEngineDrawInfo *) const;                      // slot 25  0x004C74B0
    virtual void DrawUpdate(const CInterpolationInfo *);                                       // slot 26  0x004CD1D0
    virtual bool DrawIsDrawable() const;                                                       // slot 27  0x004C7790
    virtual void SetAsDrawable(bool);                                                          // slot 28  0x004C8E50
    virtual bool DrawIsEditDrawable() const;                                                   // slot 29  0x004C77B0
    virtual bool DrawIsInDrawList() const;                                                     // slot 30  0x004CD1E0
    virtual unsigned long DrawGetPhysicsMesh() const;                                          // slot 31  0x004CD1F0
    virtual bool DrawIsShowingFacingDirection() const;                                         // slot 32  0x004CD200
    virtual bool DrawIsDisplayingInformation() const;                                          // slot 33  0x004CD210
    virtual bool DrawGetThingDisplayInformation(CThingDrawInformation *) const;                // slot 34  0x004CD220
    virtual bool DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &) const;                     // slot 35  0x004CD230
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);       // slot 36  0x004C7540
    virtual void SetThingStandingOn(CThing *);                                                 // slot 37  0x004CD240
    virtual const CThing *GetThingStandingOn() const;                                          // slot 39  0x004CD250
    virtual CThing *GetThingStandingOn();                                                      // slot 38  0x004CD260
    virtual long GetFloorMaterial() const;                                                     // slot 40  0x004CD270
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);    // slot 41  0x004C8DA0
    virtual void OnNonKillingLevelUnload();                                                    // slot 42  0x004CD280
    virtual void OnLevelUnload();                                                              // slot 43  0x004C77D0
    virtual bool IsFrameUpdated() const;                                                       // slot 44  0x004C7BF0
    virtual void SetPositionUsingBrain();                                                      // slot 45  0x004CD290
protected:
    CThingManager& GetThingManager() { return *PCurrentThingManager; }   // Ego_r / FableWin ?GetThingManager@CThing@@IAEAAVCThingManager@@XZ (inline)
private:
    static CThingManager* PCurrentThingManager;                  // 0x013B8A1C ?PCurrentThingManager@CThing@@0PAVCThingManager@@A
};
typedef char CThingPhysicalExtent[sizeof(CThingPhysicalFields) == 0xC0 ? 1 : -1];
class CThingPhysical : public CThing {
public:
    virtual ~CThingPhysical();
protected:
    virtual void Save(CCharString &);                                                          // slot 2  0x006A4BA0
public:
    virtual bool SerialiseGameState(CPersistContext &);                                        // slot 3  0x006A5AF0
    virtual bool ConstructFromLevelScript(const char *);                                       // slot 4  0x006A5D90
    virtual void CopyGameState(const CThing &);                                                // slot 7  0x006A4B70
protected:
    virtual bool OnCreate();                                                                   // slot 8  0x006A4D20
    virtual void InitialActivate();                                                            // slot 9  0x006A5230
    virtual void OnDie();                                                                      // slot 11  0x006A4CF0
public:
    virtual bool WorldUpdate();                                                                // slot 19  0x006A6880
    virtual bool DrawGetEditDrawInfo(float, CEditEngineDrawInfo *) const;                      // slot 25  0x006A4E90
    virtual bool DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &) const;                     // slot 35  0x006A4E70
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);       // slot 36  0x006A64D0
    virtual bool IsSolidToThing(const CThingPhysical *) const;                                 // slot 46  0x00529720
    virtual bool IsAffectedByDamage() const;                                                   // slot 47  0x00529730
    virtual unsigned long GetProperties() const;                                               // slot 48  0x00529740
    virtual bool IsCrop() const;                                                               // slot 49  0x00529750
    virtual bool IsHidden() const;                                                             // slot 50  0x00529760
    virtual bool IsTargetedByPlayer(long) const;                                               // slot 51  0x00529770
    virtual void SetTargetedByPlayer(long);                                                    // slot 52  0x00529780
    virtual void ClearTargetedByPlayer(long);                                                  // slot 53  0x00529790
    virtual bool IsFragile() const;                                                            // slot 54  0x005297A0
    virtual bool CanBlockNavigatingCreature() const;                                           // slot 55  0x006A4D90
    virtual bool CanBlockUpperLevelNavigatingCreature() const;                                 // slot 56  0x005297B0
    virtual bool UseHighDetailQuadTree() const;                                                // slot 57  0x005297C0
    virtual CDefPointer<CMaterialDef const > PeekPMaterial() const;                            // slot 58  0x005297F0
    virtual void ModifyHealth(float, bool);                                                    // slot 59  0x006A68F0
private:
    unsigned char _pad_members[sizeof(CThingPhysicalFields) - sizeof(CClass)];
};
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingGameObject : public CThingPhysical {
public:
    virtual ~CThingGameObject();
    virtual bool ConstructFromLevelScript(const char *);                                       // slot 4  0x00838930
    virtual void CopyGameState(const CThing &);                                                // slot 7  0x00838940
protected:
    virtual bool OnCreate();                                                                   // slot 8  0x00838A40
    virtual void InitialActivate();                                                            // slot 9  0x008389E0
public:
    virtual bool WorldUpdate();                                                                // slot 19  0x00838BA0
    virtual void SetThingStandingOn(CThing *);                                                 // slot 37  0x005298E0
    virtual CThing *GetThingStandingOn();                                                      // slot 38  0x00529940
    virtual const CThing *GetThingStandingOn() const;                                          // slot 39  0x00529930
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);    // slot 41  0x00839080
    virtual bool DrawIsTargeted() const;                                                       // slot 60  0x00838990
    virtual bool IsUsingTriggerRadius() const;                                                 // slot 61  0x00529830
    virtual float GetTriggerRadius() const;                                                    // slot 62  0x00529840
    virtual void SetTriggerRadius(float);                                                      // slot 63  0x00529850
    virtual bool IsCover() const;                                                              // slot 64  0x00529860
    virtual void OnHit(CHitParameters &);                                                      // slot 65  0x00839940
    virtual bool IsGameObject() const;                                                         // slot 66  0x00529870
    virtual bool IsIndestructible() const;                                                     // slot 67  0x00529880
    virtual void ForceAnim(const CCharString &, bool);                                         // slot 69  0x00529890
    virtual void ForceAnim(long, bool);                                                        // slot 68  0x005298A0
    virtual long GetMaterialOnHitByMelee() const;                                              // slot 70  0x005298B0
public:
    
    CIntelligentPointer<CThing> PThingStandingOn;                // +0xC0
    unsigned char AddToComboMultiplierOnHit : 1;                 // +0xC8
    unsigned char AddToComboMultiplierOnHitOverrideSet : 1;
    unsigned char GiveHeroStatChangesOnBeingHit : 1;
    unsigned char GiveHeroStatChangesOnBeingHitOverrideSet : 1;
};

CThingGameObject::~CThingGameObject()
{
    GetThingManager().RemoveFromGameObjectList(*this);
}