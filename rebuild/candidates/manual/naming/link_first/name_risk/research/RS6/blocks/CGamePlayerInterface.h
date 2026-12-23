// engine/CGamePlayerInterface.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CGamePlayerInterface
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_GETACTIONNAME_DECL
public:
    static bool __fastcall GetActionName(CActionInputControl const&, CWideString&, bool);
#endif
// class CGamePlayerInterface
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_ISREQUIREATTACKBUTTONHELDFORFLOURISH_DECL
public:
    bool IsRequireAttackButtonHeldForFlourish() const;
#endif
// class CGamePlayerInterface
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_ISTOGGLEEXPRESSIONSHIFT_DECL
public:
    bool IsToggleExpressionShift() const;
#endif
// class CGamePlayerInterface
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_ISTOGGLESNEAK_DECL
public:
    bool IsToggleSneak() const;
#endif
// class CGamePlayerInterface
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_ISTOGGLESPELLS_DECL
public:
    bool IsToggleSpells() const;
#endif
