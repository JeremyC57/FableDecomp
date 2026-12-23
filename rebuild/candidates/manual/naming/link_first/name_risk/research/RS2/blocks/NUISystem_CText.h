// NUISystem::CText: class body of headers/CText.h (complete header there)
class CText : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
#if !((defined(FABLE_RETAIL_CTEXT_LAYOUT)))
    virtual ~CText();
#endif
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual const CWideString &GetValue();
    virtual void SetValue(const CCharString &, bool, bool);
    virtual void SetValue(const CWideString &, bool, bool);
    virtual void SetValue(unsigned long, const CWideString &, bool);
    virtual void Initialise();
    virtual float CanScroll(bool, C2DBoxF &);
    virtual CCountedPointer< ::CFontBank> &GetFont();
    virtual C2DVector GetSize() const;
    virtual C2DVector GetDynamicSize() const;
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void SetTextWindow(C2DBoxF &);
    virtual C2DBoxF &GetTextWindow();
    virtual void ForceWidth(float);
    virtual void Update(float);
    virtual NUISystem::ETextAlignement GetAlignment() const;

public:
#ifdef FABLE_RETAIL_CTEXT_LAYOUT
    CText(long);
    CText(const CText&);
    virtual ~CText();
#endif
#ifdef FABLE_RETAIL_CTEXT_LAYOUT
protected:
    CWideString Value;                                               // +0x15c
    CCountedPointer<CFontBank> PFont;                                // +0x160
    CEnginePrimitiveHandle Handle;                                   // +0x168
    CEnginePrimitiveHandle HandleDropShadowBottomRight;              // +0x170
    C2DBoxF Window;                                                  // +0x178
    bool ScaleText;                                                  // +0x188
    bool Unavailable;                                                // +0x189
    unsigned char NoRenderNextFrame;                                 // +0x18a
#else
    unsigned char _pad_0x15c[0x18c - 0x15c];                         // +0x15c CText members (FABLE_RETAIL_CTEXT_LAYOUT)
#endif
};

struct CText {
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0xc];                         // +0x08
    unsigned char    _pad_0x14[0x1];                         // +0x14
    unsigned char    _pad_0x15[0x3];                         // +0x15
    unsigned char    _pad_0x18[0x4];                         // +0x18
    unsigned char    _pad_0x1c[0x4];                         // +0x1c
    unsigned char    _pad_0x20[0x4];                         // +0x20
    unsigned char    _pad_0x24[0xc];                         // +0x24
    unsigned char    _pad_0x30[0x4];                         // +0x30
    unsigned char    _pad_0x34[0x4];                         // +0x34
    unsigned char    _pad_0x38[0x4];                         // +0x38
    unsigned char    _pad_0x3c[0x4];                         // +0x3c
    unsigned char    _pad_0x40[0x4];                         // +0x40
    unsigned char    _pad_0x44[0x4];                         // +0x44
    unsigned char    _pad_0x48[0x4];                         // +0x48
    unsigned char    _pad_0x4c[0x4];                         // +0x4c
    unsigned char    _pad_0x50[0x4];                         // +0x50
    unsigned char    _pad_0x54[0x4];                         // +0x54
    unsigned char    _pad_0x58[0x4];                         // +0x58
    unsigned char    _pad_0x5c[0x4];                         // +0x5c
    unsigned char    _pad_0x60[0x4];                         // +0x60
    unsigned char    _pad_0x64[0x4];                         // +0x64
    unsigned char    _pad_0x68[0x4];                         // +0x68
    unsigned char    _pad_0x6c[0x4];                         // +0x6c
    unsigned char    _pad_0x70[0x4];                         // +0x70
    unsigned char    _pad_0x74[0x4];                         // +0x74
    unsigned char    _pad_0x78[0x4];                         // +0x78
    unsigned char    _pad_0x7c[0x4];                         // +0x7c
    unsigned char    _pad_0x80[0x4];                         // +0x80
    unsigned char    _pad_0x84[0x4];                         // +0x84
    unsigned char    _pad_0x88[0x4];                         // +0x88
    unsigned char    _pad_0x8c[0x4];                         // +0x8c
    unsigned char    _pad_0x90[0x4];                         // +0x90
    unsigned char    _pad_0x94[0x4];                         // +0x94
    unsigned char    _pad_0x98[0x4];                         // +0x98
    unsigned char    _pad_0x9c[0x4];                         // +0x9c
    unsigned char    _pad_0xa0[0x4];                         // +0xa0
    unsigned char    _pad_0xa4[0x4];                         // +0xa4
    unsigned char    _pad_0xa8[0x4];                         // +0xa8
    unsigned char    _pad_0xac[0x4];                         // +0xac
    unsigned char    _pad_0xb0[0x18];                        // +0xb0
    unsigned char    _pad_0xc8[0x4];                         // +0xc8
    unsigned char    _pad_0xcc[0x4];                         // +0xcc
    unsigned char    _pad_0xd0[0x4];                         // +0xd0
    unsigned char    _pad_0xd4[0x4];                         // +0xd4
    unsigned char    _pad_0xd8[0x4];                         // +0xd8
    unsigned char    _pad_0xdc[0x4];                         // +0xdc
    unsigned char    _pad_0xe0[0x10];                        // +0xe0
    unsigned char    _pad_0xf0[0x4];                         // +0xf0
    unsigned char    _pad_0xf4[0x4];                         // +0xf4
    unsigned char    _pad_0xf8[0x4];                         // +0xf8
    unsigned char    _pad_0xfc[0x4];                         // +0xfc
    unsigned char    _pad_0x100[0x4];                        // +0x100
    unsigned char    _pad_0x104[0x4];                        // +0x104
    unsigned char    _pad_0x108[0x4];                        // +0x108
    unsigned char    _pad_0x10c[0x4];                        // +0x10c
    unsigned char    _pad_0x110[0x4];                        // +0x110
    unsigned char    _pad_0x114[0x4];                        // +0x114
    unsigned char    _pad_0x118[0x4];                        // +0x118
    unsigned char    _pad_0x11c[0xc];                        // +0x11c
    unsigned char    _pad_0x128[0x4];                        // +0x128
    unsigned char    _pad_0x12c[0x4];                        // +0x12c
    unsigned char    _pad_0x130[0x4];                        // +0x130
    unsigned char    _pad_0x134[0x1];                        // +0x134
    unsigned char    _pad_0x135[0x3];                        // +0x135
    unsigned char    _pad_0x138[0x4];                        // +0x138
    unsigned char    _pad_0x13c[0x4];                        // +0x13c
    unsigned char    _pad_0x140[0x4];                        // +0x140
    unsigned char    _pad_0x144[0x4];                        // +0x144
    unsigned char    _pad_0x148[0x4];                        // +0x148
    unsigned char    _pad_0x14c[0x4];                        // +0x14c
    unsigned char    _pad_0x150[0x4];                        // +0x150
    unsigned char    _pad_0x154[0x1];                        // +0x154
    unsigned char    _pad_0x155[0x3];                        // +0x155
    unsigned char    _pad_0x158[0x4];                        // +0x158
    CWideStringData* Value_PStringData;                      // +0x15c CWideString::PStringData
    CFontBank*       PFont_Data;                             // +0x160 CCountedPointer<CFontBank>::Data
    CCPPointerInfo*  PFont_Info;                             // +0x164 CCountedPointer<CFontBank>::Info
    unsigned char    Handle[0x8];                            // +0x168 CEnginePrimitiveHandle
    unsigned char    HandleDropShadowBottomRight[0x8];       // +0x170 CEnginePrimitiveHandle
    float            Window_TLX;                             // +0x178 C2DBoxF::TLX
    float            Window_TLY;                             // +0x17c C2DBoxF::TLY
    float            Window_BRX;                             // +0x180 C2DBoxF::BRX
    float            Window_BRY;                             // +0x184 C2DBoxF::BRY
    bool             ScaleText;                              // +0x188
    bool             Unavailable;                            // +0x189
    unsigned char    NoRenderNextFrame;                      // +0x18a
    unsigned char    _pad_0x18b[0x1];                        // +0x18b
};
