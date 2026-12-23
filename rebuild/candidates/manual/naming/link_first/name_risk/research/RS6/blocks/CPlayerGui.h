// engine/CPlayerGui.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CPlayerGui
#ifdef FABLE_RETAIL_CPLAYERGUI_ADDGUILDSEALMESSAGE_DECL
public:
    void AddGuildSealMessage(CCharString const&, long, bool);
#endif
// class CPlayerGui
#ifdef FABLE_RETAIL_CPLAYERGUI_DRAW2DTEXT_DECL
public:
    void Draw2DText(C2DVector const&, CWideString const&, CFontBank const&, CRGBColour const&, float, EEngine2DLayer, bool);
#endif
// class CPlayerGui
#ifdef FABLE_RETAIL_CPLAYERGUI_FORCECLOSE_DECL
public:
    void ForceClose();
#endif
// class CPlayerGui
#ifdef FABLE_RETAIL_CPLAYERGUI_FORCEOPEN_DECL
public:
    void ForceOpen();
#endif
// class CPlayerGui
#ifdef FABLE_RETAIL_CPLAYERGUI_HIDESCREENSHOTMESSAGE_DECL
public:
    void HideScreenshotMessage();
#endif
// class CPlayerGui
#ifdef FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF_DECL
public:
    static CPlayerGuiDef const& __fastcall PeekGuiDef();
#endif
