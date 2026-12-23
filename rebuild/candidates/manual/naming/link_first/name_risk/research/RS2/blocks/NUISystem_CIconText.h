// NUISystem::CIconText: class body of headers/NUISystem_CIconText.h (complete header there)
class CIconText : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CIconText();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual void Update(float);
    virtual void Initialise();
    virtual C2DVector GetSize() const;
    virtual C2DVector GetDynamicSize() const;
    virtual float CanScroll(bool, C2DBoxF &);
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void ChangeState(unsigned long);
    virtual const CWideString &GetValue();
    virtual void SetValue(const CCharString &);
    virtual void SetValue(const CWideString &);
    virtual void SetValue(unsigned long);
    virtual CCountedPointer< ::CFontBank> &GetFont();
    virtual void SetTextWindow(C2DBoxF &);
    virtual void ClearIcons();
    virtual void AddIcon(long, long, NUISystem::EIconFlags);
    virtual void InitIcons();
    virtual NUISystem::ETextAlignement GetAlignment() const;

public:
    struct CEmbeddedIcon {
        long Graphic;                                                // +0x00
        long CharIndex;                                              // +0x04
        EIconFlags Flags;                                            // +0x08
        C2DVector Size;                                              // +0x0c
        C2DVector Offset;                                            // +0x14
#ifdef FABLE_RETAIL_CICONTEXT_EMBEDDEDICON_CTOR
        // Retail opt-in (chunk Q6, row 0x00542780 AddIcon): the inline constructor (Ego_r.pdb / FableWin.pdb
        // ??0CEmbeddedIcon@CIconText@NUISystem@@QAE@XZ). Retail AddIcon builds the zero Offset, then the 40x40 Size, through
        // C2DVector temporaries (0x00542791..0x005427DF) before storing the arguments.
        CEmbeddedIcon() { Offset = C2DVector(0.0f, 0.0f); Size = C2DVector(40.0f, 40.0f); }
#endif
#ifdef FABLE_RETAIL_CICONTEXT_EMBEDDEDICON_ARGS_CTOR
        // Retail opt-in (chunk Q6, row 0x00542780 AddIcon): an inline (graphic, char index, flags) constructor -- not in the PDB
        // name sets (inline constructors leave no symbol); AddIcon's argument stores precede the Offset / Size temporaries.
        CEmbeddedIcon(long graphic, long charIndex, EIconFlags flags) : Graphic(graphic), CharIndex(charIndex), Flags(flags)
        {
            Offset = C2DVector(0.0f, 0.0f);
            Size = C2DVector(40.0f, 40.0f);
        }
#endif
    };
    CIconText(long);                                                 // 0x00542330
    CIconText(const CIconText&);
    void GetDataFromDef();                                           // Ego_r ?GetDataFromDef@CIconText@NUISystem@@QAEXXZ
protected:
    long FitInWindow(CWideString&, const C2DBoxF&);                  // Ego_r ?FitInWindow@CIconText@NUISystem@@IAEJAAVCWideString@@ABVC2DBoxF@@@Z
    CWideString Text;                                                // +0x15c
    CWideString DisplayText;                                         // +0x160
    CCountedPointer<CFontBank> PFont;                                // +0x164
    bool Unavailable;                                                // +0x16c
    CEnginePrimitiveHandle TextHandle;                               // +0x170
    CEnginePrimitiveHandle DropShadowHandle;                         // +0x178
    std::vector<CEnginePrimitiveHandle> IconHandles;                 // +0x180
    std::vector<CEmbeddedIcon> Icons;                                // +0x18c
    C2DBoxF Window;                                                  // +0x198
    C2DVector PositionOffset;                                        // +0x1a8
    unsigned char NoRenderNextFrame;                                 // +0x1b0
};
