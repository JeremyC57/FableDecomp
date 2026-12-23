// NUISystem::CMenuEntry: class body of headers/NUISystem_CMenuEntry.h (complete header there)
class CMenuEntry : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMenuEntry();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void Update(float);
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent> &);
    virtual void AddChild(CCountedPointer<NUISystem::CComponent> &);
    virtual void RemoveChild(unsigned long);
    virtual void AddThingActionParam(long);
    virtual void AddUIActionParam(NUISystem::CActionParam *);
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void AddAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnSelected(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnUnselected(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnBack(CCountedPointer<NUISystem::CAction> &);
    virtual void AddPreAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnVisible(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsClickable() const;
    virtual void OnLeftClicked();
    virtual void OnLeftUnclicked();
    virtual void OnRightClicked();
    virtual void OnRightUnclicked();
    virtual std::list<CCountedPointer<NUISystem::CAction>,std::allocator<CCountedPointer<NUISystem::CAction> > > *GetActions();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void OnObserverRemove();
    virtual void GoForward();
    virtual void GoBackwards();

public:
    CMenuEntry(long);
    CMenuEntry(const CMenuEntry&);
    void GetDataFromDef();                                          // 0x0053DA30
#ifdef FABLE_RETAIL_CMENUENTRY_ACTION
    // Retail opt-in (chunk 886, row 0x0041E6D3 CManager::Action): FableWin.pdb ?IsMenuEntryAvailable@CMenuEntry@NUISystem@@QBE_NXZ,
    // inline in retail (LOAD_WEAPON_MENU_ENTRY_NAME 0x004242A8 tests +0x198 in place), and ?GSetForceProcessing@CMenuEntry@NUISystem@@SIX_N@Z,
    // inline in retail (WIELD 0x0041E7A6 / SCROLL_PHOTO_UP 0x00426571 store the byte 0x013B8AA8 in place). The static's own name is
    // not in the name sets (GForceProcessing is descriptive). No layout change.
    // (Agent DEF32: it is: Ego_d.pdb ?GForceProcessing@CMenuEntry@NUISystem@@1_NA, a protected static; FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
    // below declares it there, and this public declaration stays only for includers that do not define that macro.)
    bool IsMenuEntryAvailable() const { return IsAvailable; }
    static void FABLE_FASTCALL GSetForceProcessing(bool force) { GForceProcessing = force; }
#ifndef FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
    static bool GForceProcessing;                                   // 0x013B8AA8
#endif
#endif
protected:
    float LastInputTime;                                            // +0x194
    bool IsAvailable;                                               // +0x198
    std::list<CActionParam*>* PUIActionParams;                      // +0x19c
    std::list<long>* PThingActionParams;                            // +0x1a0
    std::list<CCountedPointer<CAction> >* PActions;                 // +0x1a4
    std::list<CCountedPointer<CAction> >* PActionsOnSelected;       // +0x1a8
    std::list<CCountedPointer<CAction> >* PActionsOnBack;           // +0x1ac
    std::list<CCountedPointer<CAction> >* PPreActions;              // +0x1b0
    std::list<CCountedPointer<CAction> >* PActionsOnUnselected;     // +0x1b4
    std::list<CCountedPointer<CAction> >* PActionsOnVisible;        // +0x1b8
#ifdef FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME
    // Opt-in (agent DEF31, rows 0x0053D720 GoForward / 0x0053DDD0 GoBackwards / 0x0053D200 ProcessEvent): the double at 0x013B8AA0,
    // Ego_d.pdb ?GLastInputTime@CMenuEntry@NUISystem@@1NA (protected static; ghidra_out/egod_carved_names.tsv, one PDB), next to the
    // CMenuEntry static GForceProcessing 0x013B8AA8. GoForward / GoBackwards store GFGetTime() there (`fstp qword ptr ds:13B8AA0h`),
    // ProcessEvent waits InputDelay after it. Static: no layout change. (It replaced DEF30's descriptive extern g_MenuTimer, which agent
    // DEF32 removed once no landed row used it.)
    static double GLastInputTime;                                   // 0x013B8AA0
#endif
#ifdef FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
    // Opt-in (agent DEF32, rows 0x0041E6D3 CManager::Action / 0x0053D200 CMenuEntry::ProcessEvent): the bool at 0x013B8AA8 with its retail
    // access, Ego_d.pdb ?GForceProcessing@CMenuEntry@NUISystem@@1_NA (protected static; ghidra_out/egod_carved_names.tsv PUB32, one PDB),
    // next to GLastInputTime 0x013B8AA0. ProcessEvent reads it (skips the input delay); non-members store it only through the inline public
    // GSetForceProcessing (FableWin.pdb ?GSetForceProcessing@CMenuEntry@NUISystem@@SIX_N@Z, FABLE_RETAIL_CMENUENTRY_ACTION), which is why
    // the protected access compiles in CManager::Action. Replaces the public declaration in the ACTION block. Static: no layout change.
    static bool GForceProcessing;                                   // 0x013B8AA8
#endif
};
