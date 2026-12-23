// CTCPhysicsStandard: class body of headers/CTCPhysicsStandard.h (complete header there)
class CTCPhysicsStandard : public CTCPhysicsBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void UpdateOnSurface(std::vector<CThing *,std::allocator<CThing *> > &, C3DVector &);
    virtual C2DVector GetOffsetVector() const;
    virtual C3DVector GetOffsetVector3D() const;
    virtual C2DBoxI GetPossibleCollidedWithArea() const;
public:
    virtual ~CTCPhysicsStandard();
    virtual void SetPhysicsMeshBankIndex(long);
    virtual void SetScaleFromOwner();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void Move();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void EnablePhysics(bool);
    virtual bool IsPhysicsEnabled() const;
    virtual void EnableGravity(bool);
    virtual bool IsGravityEnabled() const;
    virtual void SetInteractionFlags(long);
    virtual void ReturnToDefaultInteractionFlags();
    virtual bool HasNavigationLayers() const;
    virtual float GetFacingAngleXY() const;
    virtual float GetFacingAngleYZ() const;
    virtual float GetFacingAngleXZ() const;
    virtual void SetFacingAngleXY(float);
    virtual void SetFacingAngleYZ(float);
    virtual void SetFacingAngleXZ(float);
    virtual C3DVector GetFacingVector(float) const;
    virtual C3DVector GetFacingVector() const;
    virtual void SetFacingAnglesFromRHSet(const CRightHandedSet &);
    virtual void SetRHSet(const CRightHandedSet &);
    virtual CRightHandedSet GetRHSet(float) const;
    virtual const CRightHandedSet &GetRHSet() const;
    virtual const CRightHandedSet &GetLastRHSet() const;
    virtual void ResetRHSet(const CRightHandedSet &);
    virtual void ResetInterpolation();
    virtual void SetRHSetAsFlushOnNormal(const C3DVector &);
    virtual void SetRHSetAsFlushOnGround();
    virtual bool IsAlwaysFacingMovementDirection() const;
    virtual bool IsAffectedByGravity() const;
    virtual bool IsAffectedByAir() const;
    virtual bool IsAffectedByWind() const;
    virtual bool IsAngledWithGround() const;
    virtual bool IsImmoveable() const;
    virtual bool IsOnAnySurface() const;
    virtual bool IsOnAnyStationarySurface() const;
    virtual bool IsOnMeshSurface() const;
    virtual bool IsOnGroundSurface() const;
    virtual bool CanCollideWithThings() const;
    virtual bool CanCollideWithThingsOneWay() const;
    virtual bool CanCollideWithLandscape() const;
    virtual bool CanInteractWithThings() const;
    virtual bool IsExcludingCreatures() const;
    virtual bool IsPhysicsMeshImpassable() const;
    virtual bool IsPushableByHero() const;
    virtual void SetAsPushableByHero(bool);
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual const CThingPhysicsMeshInfo *GetPhysicsMeshInfo() const;
protected:
    virtual void UpdateInterpolation();
    virtual void UpdateOldRHSet();

#ifdef FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
    // Both original PDBs: protected const reference signature, no virtual slot.
protected:
    void CalculateNoStepsForStepBasedMovement(float speed, C3DVector& velocity_step,
                                              long& no_interaction_steps, long no_steps_already_performed) const;
#endif
public:
#ifdef FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
    // Retail opt-in (agentNF55, row 0x00725C40 CTCPhysicsControlled::Move): the movement steps Move calls. Ego_r.pdb
    // ?UpdateOnSurface@CTCPhysicsStandard@@MAEXAAV?$vector@PAVCThing@@...@std@@AAVC3DVector@@@Z and
    // ?GetPossibleCollidedWithArea@CTCPhysicsStandard@@MBE?AVC2DBoxI@@XZ are the two virtuals CTCPhysicsStandard introduces
    // (slots 97 / 98 of 0x01265F84, the row's `call [eax+184h]` / `call [eax+188h]`), declared first here so they take those
    // slots; ?PerformForceUpdates@ / ?UpdateIsMoving@ ...@@IAEXXZ (0x008E5670 / 0x008E5270),
    // ?PerformStepBasedMovement@ ...@@IAEXAAV?$vector@PAVCThing@@...@AAVC3DVector@@@Z (0x008E5880) and
    // ?GetPossibleInteractedWithList@ ...@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThing@@...@M@Z (0x008E57D0) are protected and out of
    // line. Declarations only (the vtable already has the two slots; no layout change).
protected:
    void PerformForceUpdates();                                                              // 0x008E5670
#ifdef FABLE_RETAIL_CTCPHYSICSNAVIGATOR_MOVE_PASS27
    // 00726CE0: protected const RemoveIntersectingCreaturesFromList per both donors and native 00724240.
    void RemoveIntersectingCreaturesFromList(std::vector<CThing*>& thing_list) const;
#endif
    void UpdateIsMoving();                                                                   // 0x008E5270
    void PerformStepBasedMovement(std::vector<CThing*>& things, C3DVector& pos);             // 0x008E5880
    void GetPossibleInteractedWithList(const C2DBoxI& area, std::vector<CThing*>& things, float range) const;   // 0x008E57D0
public:
#endif
#ifdef FABLE_RETAIL_CTCPHYSICSSTANDARD_IMPULSE
    // Retail opt-in (chunk 2004, row 0x00725500 CTCPhysicsControlled::PerformImpulseBasedMovement): Ego_r.pdb / FableWin.pdb protected
    // ?UpdateVelocityForImpassability@CTCPhysicsStandard@@IAEXABVC3DVector@@AAV2@@Z (0x007243C0, inside the CTCPhysicsStandard range),
    // ?IsCollisionWithThingToCauseResponse@CTCPhysicsStandard@@IBE_NABVCTCPhysicsBase@@@Z (0x008E5750, catalog row) and
    // ?UpdateCollisionGameInteractions@CTCPhysicsStandard@@IAEXAAVCThing@@ABVCPhysicsCollideResponse@@@Z (0x00723AC0, landed). All out
    // of line in retail; declarations only.
protected:
    void UpdateVelocityForImpassability(const C3DVector& pos, C3DVector& velocity);                     // 0x007243C0
    bool IsCollisionWithThingToCauseResponse(const CTCPhysicsBase& other) const;                        // 0x008E5750
    void UpdateCollisionGameInteractions(CThing& thing, const CPhysicsCollideResponse& response);         // 0x00723AC0
public:
#endif
#ifdef FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS
    // Add-only opt-in (HP23, 2026-11-30, F514-5; rows 0x008E5F00 / 0x008E5FB0): FableWin.pdb (tc_physics_standard_movement.obj,
    // 0x02AE28A0 / 0x02AE2990, right after PerformForceUpdates 0x02AE2870, which calls them environmental first)
    // ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ and ?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ: protected,
    // non-virtual, out of line in retail (PerformForceUpdates 0x008E5670 inlines both). Ego_r.pdb has neither name (one PDB). Declarations only.
protected:
    void ApplyGravitationalForces();                                                         // 0x008E5F00
    void ApplyEnvironmentalForces();                                                         // 0x008E5FB0
public:
#endif
protected:
    CThingPhysicsMeshInfo* PPhysicsMeshInfo;                 // +0x40
    C3DVector              OffsetVector3D;                   // +0x44
    CRightHandedSet        RHSet;                            // +0x50
    CRightHandedSet        OldRHSet;                         // +0x68
    long                   RHSetLastFrameSet;                // +0x80
#ifndef FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS // agentFAM04 (2026-11-11)
    unsigned char          CollidesWithThings[0x1];          // +0x84 bitfield group: bool:1
    unsigned char          Impassable[0x3];                  // +0x85 bitfield group: bool:1
#else // FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
    // Ego_r.pdb CTCPhysicsStandard flag bits (struct_layouts_egor.tsv, `bool : 1` at +0x84 / +0x85, in declaration order); the
    // retail getters test the same bits (IsAlwaysFacingMovementDirection 0x00724BF0 bit 0 of +0x84 .. IsPhysicsMeshImpassable
    // 0x00724CE0 bit 7 of +0x85). Same layout as the opaque bytes (sizeof stays 0x88).
    bool AlwaysFacingMovementDirection : 1;                  // +0x84 bit 0
    bool AngledWithGround : 1;                               // bit 1
    bool FeelsGravity : 1;                                   // bit 2
    bool FeelsAirResistance : 1;                             // bit 3
    bool OnGround : 1;                                       // bit 4
    bool OnMesh : 1;                                         // bit 5
    bool InteractsWithThings : 1;                            // bit 6
    bool CollidesWithThings : 1;                             // bit 7
    bool CollidesWithThingsOneWay : 1;                       // +0x85 bit 0
    bool CollidesWithLandscape : 1;                          // bit 1
    bool PhysicsEnabled : 1;                                 // bit 2
    bool Immoveable : 1;                                     // bit 3
    bool NavigationLayers : 1;                               // bit 4
    bool PushableByHero : 1;                                 // bit 5
    bool ExcludingCreatures : 1;                             // bit 6
    bool Impassable : 1;                                     // bit 7
#endif // FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
};

struct CTCPhysicsStandard {
    void*                  __vftable;                        // +0x00 vptr, or first dword of a flattened base subobject
    long                   owner;                            // +0x04 retail-only long (previous header)
    unsigned char          _pad_0x08[0x4];                   // +0x08
    long                   ground;                           // +0x0c retail-only long (previous header)
    unsigned char          _pad_0x10[0x4];                   // +0x10
    unsigned char          _pad_0x14[0x4];                   // +0x14
    unsigned char          _pad_0x18[0x4];                   // +0x18
    unsigned char          _pad_0x1c[0x4];                   // +0x1c
    unsigned char          _pad_0x20[0x4];                   // +0x20
    unsigned char          _pad_0x24[0x4];                   // +0x24
    unsigned char          _pad_0x28[0x4];                   // +0x28
    unsigned char          _pad_0x2c[0x4];                   // +0x2c
    unsigned char          _pad_0x30[0x4];                   // +0x30
    unsigned char          _pad_0x34[0x4];                   // +0x34
    unsigned char          _pad_0x38[0x4];                   // +0x38
    unsigned char          _pad_0x3c[0x4];                   // +0x3c
    CThingPhysicsMeshInfo* PPhysicsMeshInfo;                 // +0x40
    float                  OffsetVector3D_X;                 // +0x44 C3DVector::X
    float                  OffsetVector3D_Y;                 // +0x48 C3DVector::Y
    float                  OffsetVector3D_Z;                 // +0x4c C3DVector::Z
    unsigned char          RHSet[0x18];                      // +0x50 CRightHandedSet
    unsigned char          OldRHSet[0x18];                   // +0x68 CRightHandedSet
    long                   RHSetLastFrameSet;                // +0x80
    unsigned char          CollidesWithThings[0x1];          // +0x84 bitfield group: bool:1
    unsigned char          Impassable[0x3];                  // +0x85 bitfield group: bool:1
};
