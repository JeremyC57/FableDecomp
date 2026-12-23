// CTCBulletTime: class body of headers/CTCBulletTime.h (complete header there)
class CTCBulletTime : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
#if !((defined(FABLE_RETAIL_CTCBULLETTIME_DTOR_DECL)))
    virtual ~CTCBulletTime();
#endif
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();

#ifdef FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
public: void CancelMove();
#endif

#if defined(FABLE_RETAIL_CTCBULLETTIME_CTOR) && !defined(FABLE_RETAIL_CTCBULLETTIME_FRAME_PASS23)
public: CTCBulletTime(CThing&);                                          // 0x0079D360
#endif
#ifdef FABLE_RETAIL_CTCBULLETTIME_DTOR_DECL
    // Opt-in (B6, row 0x0079D360): the destructor, out of line in retail and landed; the class table's deleting destructor calls it. Declaration only.
public: virtual ~CTCBulletTime();                                        // 0x0079D110
#endif
#ifdef FABLE_RETAIL_CTCBULLETTIME_FRAME_PASS23
 // Retail opt-in (Codex pass23): both original PDB virtual FrameUpdate and typed intelligent blur target.
public:CTCBulletTime(CThing&);
#endif
#ifdef FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#ifdef FABLE_RETAIL_CTCBULLETTIME_PLAYEFFECT
private:
    void PlayEffect(CIntelligentPointer<CThing>* effect, const CCharString& name, CThingCreatureBase* target, long attachType);   // 0x0079CC80
#endif
public:
    void Pause();                                                        // 0x0079CF30
private:
    void StopSound(unsigned long sound);                                 // 0x0079CEE0
#ifdef FABLE_RETAIL_CTCBULLETTIME_UNPAUSE
    // Opt-in (wf17 row 0x0079D7E0): Ego_r.pdb ?UnPause@CTCBulletTime@@QAEXXZ and the private
    // ?PlaySoundW@CTCBulletTime@@AAEKABVCCharString@@_N@Z (retail 0x0079CE80).
    unsigned long PlaySoundW(const CCharString& name, bool loop);        // 0x0079CE80
public:
    void UnPause();                                                      // 0x0079D7E0
private:
#endif
public:                                                  // members public as in the generated branch
    long                      BulletTimeRemainingTicks;      // +0x0c
    long                      BulletTimeAbilityLevel;        // +0x10
    CEnginePrimitive2DSprite* DisplacementMask;              // +0x14
#ifdef FABLE_RETAIL_CTCBULLETTIME_CTOR
    CEnginePrimitiveHandle    DisplacementEffectPrimitive;   // +0x18
#else
    unsigned char             DisplacementEffectPrimitive[0x8]; // +0x18 CEnginePrimitiveHandle
#endif
#ifdef FABLE_RETAIL_CTCBULLETTIME_PLAYEFFECT
    CDefPointer<const CSpecialAbilitiesBulletTimeDef> PDef;  // +0x20
#else
    CDefPointeeBase*          PDef_Object;                   // +0x20 CDefPointer<CSpecialAbilitiesBulletTimeDef const>::Object
#endif
    long                      m_nLevel;                      // +0x24
    long                      m_nTimeMultiplier;             // +0x28
    float                     m_fDuration;                   // +0x2c
    CIntelligentPointer<NParticleEngine::CParticleEmitter> m_tpLoopingEffect;   // +0x30
    unsigned long             LoopSound;                     // +0x38
#ifdef FABLE_RETAIL_CTCBULLETTIME_CTOR
    CIntelligentPointer<CThing> PItemRemoved;                // +0x3c
    CIntelligentPointer<CThing> HitCreatureBlur;             // +0x44
#else
    unsigned char             PItemRemoved[0x8];             // +0x3c CIntelligentPointer<CThing>
#ifdef FABLE_RETAIL_CTCBULLETTIME_FRAME_PASS23
    CIntelligentPointer<CThing> HitCreatureBlur;
#else
    unsigned char             HitCreatureBlur[0x8];          // +0x44 CIntelligentPointer<CThing>
#endif
#endif
    void*                     RadialBlurKey;                 // +0x4c
    void*                     ScreenFilterKey;               // +0x50
    bool                      Pausable;                      // +0x54
    bool                      Paused;                        // +0x55
    bool                      CutSceneCancel;                // +0x56
    unsigned char             _pad_0x57[0x1];                // +0x57
#else
private: unsigned char _pad_0x0c[0x4c];
#endif
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_BULLET_TIME; } void PlayCreatureOnHitEffect(CThingCreatureBase*);
    void ImmediateCancel();                                              // 0x0079D020 ?ImmediateCancel@CTCBulletTime@@QAEXXZ (Ego_r + FableWin)
    // chunk 755 (row 0x006A02B0): Ego_r.pdb / FableWin.pdb ?GetTimeMultiplier@CTCBulletTime@@QBEMXZ, out of line at 0x0079C740.
    float GetTimeMultiplier() const;                                     // 0x0079C740
#ifdef FABLE_RETAIL_CTCBULLETTIME_VSLOTS2
// agentFAM04 (2026-11-11): retail virtuals and the non-virtual they call (Ego_r.pdb / FableWin.pdb spellings; TLC vtable slots aligned with the Xbox 360 Test PDB order). Declarations only (no layout change).
public:
private:
    void FinalCleanup();                                                 // 0x0079D2D0 ?FinalCleanup@CTCBulletTime@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCBULLETTIME_VSLOTS2
};

class CTCBulletTime {
public:
#ifdef FABLE_RETAIL_CTCBULLETTIME_TICKS
    // NF378 add-only opt-in (rows 0x0079C5F0 / 0x0079C6D0): Ego_r.pdb / FableWin.pdb
    // ?GetBulletTimeTicksFromAbilityLevel@CTCBulletTime@@ABEJXZ and ?GetBulletTimeElapsedTicks@CTCBulletTime@@ABEJXZ (private const,
    // out of line). Declarations only: no layout change.
private:
    long GetBulletTimeTicksFromAbilityLevel() const;           // 0x0079C5F0
    long GetBulletTimeElapsedTicks() const;                    // 0x0079C6D0
public:
#endif
    void*                     __vftable;                     // +0x00 vptr, or first dword of a flattened base subobject
    long                      f4;                            // +0x04 retail-only long (previous header)
    unsigned char             _pad_0x08[0x4];                // +0x08
    long                      BulletTimeRemainingTicks;      // +0x0c
    long                      BulletTimeAbilityLevel;        // +0x10
    CEnginePrimitive2DSprite* DisplacementMask;              // +0x14
    unsigned char             DisplacementEffectPrimitive[0x8]; // +0x18 CEnginePrimitiveHandle
    CDefPointeeBase*          PDef_Object;                   // +0x20 CDefPointer<CSpecialAbilitiesBulletTimeDef_const_>::Object
    long                      m_nLevel;                      // +0x24
    long                      m_nTimeMultiplier;             // +0x28
    float                     m_fDuration;                   // +0x2c
    unsigned char             m_tpLoopingEffect[0x8];        // +0x30 CIntelligentPointer<NParticleEngine::CParticleEmitter>
    unsigned long             LoopSound;                     // +0x38
    unsigned char             PItemRemoved[0x8];             // +0x3c CIntelligentPointer<CThing>
    unsigned char             HitCreatureBlur[0x8];          // +0x44 CIntelligentPointer<CThing>
    void*                     RadialBlurKey;                 // +0x4c
    void*                     ScreenFilterKey;               // +0x50
    bool                      Pausable;                      // +0x54
    bool                      Paused;                        // +0x55
    bool                      CutSceneCancel;                // +0x56
    unsigned char             _pad_0x57[0x1];                // +0x57
};
