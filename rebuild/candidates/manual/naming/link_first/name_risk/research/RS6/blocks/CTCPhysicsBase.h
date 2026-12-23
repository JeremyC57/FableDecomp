// engine/CTCPhysicsBase.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CTCPhysicsBase
#ifdef FABLE_RETAIL_CTCPHYSICSBASE_HASSPHERESPHERECOLLIDEDAT_DECL
public:
    bool HasSphereSphereCollidedAt(CTCPhysicsBase const*, C3DVector const&, CPhysicsCollideResponse*) const;
#endif
// class CTCPhysicsBase
#ifdef FABLE_RETAIL_CTCPHYSICSBASE_ISPHYSICSMESHTYPECYLINDER_DECL
public:
    bool IsPhysicsMeshTypeCylinder() const;
#endif
// class CTCPhysicsBase
#ifdef FABLE_RETAIL_CTCPHYSICSBASE_ISPHYSICSMESHTYPEMESH_DECL
public:
    bool IsPhysicsMeshTypeMesh() const;
#endif
// class CTCPhysicsBase
#ifdef FABLE_RETAIL_CTCPHYSICSBASE_SETTHINGSTANDINGON_DECL
public:
    void SetThingStandingOn(CTCPhysicsBase const*) const;
#endif
