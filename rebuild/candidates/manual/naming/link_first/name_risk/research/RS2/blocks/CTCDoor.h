// CTCDoor: class body of headers/CTCDoor.h (complete header there)
class CTCDoor : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void BulletTimeFrameUpdate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual void Copy(const CTCBase &);

public:
#ifdef FABLE_RETAIL_CTCDOOR_CTOR
    // Nested opt-in (agentNF10, row 0x00730630): Ego_r.pdb / FableWin.pdb ??0CTCDoor@@QAE@AAVCThing@@@Z, out of line in retail at
    // 0x00730630 (CTCBase ctor 0x00686800, the vptr 0x01266DE4, the member zeroing, then GetSubDef<CDoorDef> 0x00655D28 into PDef).
    CTCDoor(CThing& thing);                                              // 0x00730630
#endif
#ifdef FABLE_RETAIL_CTCDOOR_VANDALISM
    // Nested opt-in (chunk 794, row 0x007039A0 CThingObject::OnHit): Ego_r.pdb ?PostVandalismCrimeIfDestroyed@CTCDoor@@QBE_NXZ, out of line in
    // retail at 0x007305F0 (the landed row), and the interface key. Declarations only: no layout change.
#ifdef FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
    bool IsLockPickable() const; // Both donor PDBs, retail 0x00730AE0.
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_DOOR; }
    bool PostVandalismCrimeIfDestroyed() const;                          // 0x007305F0
#endif
#ifdef FABLE_RETAIL_CTCDOOR_OPENCLOSE
    // Nested opt-in (agentNF12, 2026-11-11, rows 0x007306C0 / 0x00730C00 / 0x00730DD0 / 0x007310C0): Ego_r.pdb / FableWin.pdb
    // ?OnInitialActivate@CTCDoor@@UAEXXZ (CTCBase slot 6, vtable 0x01266DE4), ?Open@CTCDoor@@IAEX_N@Z (retail 0x00730C00),
    // ?Close@CTCDoor@@IAEXXZ (0x00730DD0) and ?UpdateOpenStatusTriggerTypeScript@CTCDoor@@IAEXXZ (0x007310C0), all protected but the
    // virtual. Declarations only: no layout change.
protected:
    void Open(bool fireEvent);                                           // 0x00730C00
    void Close();                                                        // 0x00730DD0
    void UpdateOpenStatusTriggerTypeScript();                            // 0x007310C0
public:
#endif
    long                     Jammed;                                     // +0x0c
    bool                     CurrentOpen;                                // +0x10
    bool                     OldOpen;                                    // +0x11
    bool                     Opening;                                    // +0x12
    bool                     Closing;                                    // +0x13
    long                     LastCreatureFoundWF;                        // +0x14
    long                     UpdateID;                                   // +0x18
    EDoorTriggerType         TriggerType;                                // +0x1c
    CDefPointer<const CDoorDef> PDef;                                    // +0x20
};

class CTCDoor {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    long             m4;                                     // +0x04 retail-only long (previous header)
    unsigned char    _pad_0x08[0x4];                         // +0x08
    long             Jammed;                                 // +0x0c
    bool             CurrentOpen;                            // +0x10
    bool             OldOpen;                                // +0x11
    bool             Opening;                                // +0x12
    bool             Closing;                                // +0x13
    long             LastCreatureFoundWF;                    // +0x14
    long             UpdateID;                               // +0x18
    unsigned char    TriggerType[0x4];                       // +0x1c EDoorTriggerType
    CDefPointeeBase* PDef_Object;                            // +0x20 CDefPointer<CDoorDef_const_>::Object
#ifdef FABLE_RETAIL_CTCDOOR_FLAT_UPDATEOPENSTATUSTRIGGERTYPESCRIPT
    // Add-only opt-in (naming agent NF292, 2026-11-23, binder 0x007311F0 CTCDoor::FrameUpdate): Ego_r.pdb / FableWin.pdb
    // ?UpdateOpenStatusTriggerTypeScript@CTCDoor@@IAEXXZ (retail 0x007310C0, protected), as FABLE_RETAIL_CTCDOOR_OPENCLOSE declares it
    // in the retail branch. Declaration only: no layout change.
protected:
    void UpdateOpenStatusTriggerTypeScript();                            // 0x007310C0
public:
#endif
#ifdef FABLE_RETAIL_CTCDOOR_FLAT_ISLOCKPICKABLE
    // Add-only opt-in (naming agent NF386, 2026-11-24, binder 0x0089A2D0 CGameScriptInterface::IsEntityPickLockable): Ego_r.pdb /
    // FableWin.pdb ?IsLockPickable@CTCDoor@@QBE_NXZ (retail 0x00730AE0, public const), as FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
    // declares it in the retail branch. Declaration only: no layout change.
    bool IsLockPickable() const;                                         // 0x00730AE0
#endif
};
