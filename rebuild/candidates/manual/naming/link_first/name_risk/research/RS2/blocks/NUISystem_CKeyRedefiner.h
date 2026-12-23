// NUISystem::CKeyRedefiner: class body of headers/NUISystem_CKeyRedefiner.h (complete header there)
class CKeyRedefiner : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CKeyRedefiner();
    virtual void Initialise();
    virtual void ChangeState(unsigned long);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void SetAction(const CActionInputControl &, const CCharString &);
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void OnLeftClicked();
    virtual void OnLeftUnclicked();

public:
    CKeyRedefiner(long);
    CKeyRedefiner(const CKeyRedefiner&);
#ifdef FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
    enum EGameActionSubType { ACTION_SUBTYPE_NONE, ACTION_SUBTYPE_1, ACTION_SUBTYPE_2,
        ACTION_SUBTYPE_3, ACTION_SUBTYPE_4, ACTION_SUBTYPE_5, ACTION_SUBTYPE_6,
        ACTION_SUBTYPE_7, ACTION_SUBTYPE_8, ACTION_SUBTYPE_9, ACTION_SUBTYPE_UP,
        ACTION_SUBTYPE_DOWN, ACTION_SUBTYPE_LEFT, ACTION_SUBTYPE_RIGHT };
    EGameActionSubType GetSubType() const { return SubType; }
    EGameAction GetAction() const { return Actions.front(); }
    void AddAlias(EGameAction action) { Actions.push_back(action); }
#else
    void AddAlias(EGameAction);
#endif
protected:
    CText* PActionText;                                     // +0x194
    CText* PKeyText;                                        // +0x198
    std::list<EGameAction,std::allocator<EGameAction> > Actions;   // +0x19c
    EGameActionSubType SubType;                             // +0x1a0
#ifdef FABLE_RETAIL_CKEYREDEFINER_CTOR
    CActionInputControl Definition;                         // +0x1a4, typed for the constructor 0x00558540 (same 28 bytes)
#else
    unsigned char Definition[0x1c];                         // +0x1a4 CActionInputControl (GameAction, ControllerType,
                                                            // KeyboardKey, XboxButton, MouseButton, ControlDirection)
#endif
};
