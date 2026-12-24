#ifdef FABLE_RETAIL_CTEXT
#ifndef FABLE_ENGINE_CTEXT_H
#define FABLE_ENGINE_CTEXT_H
#if defined(FABLE_RETAIL_CTEXT_OVERRIDES) && !defined(FABLE_RETAIL_CTEXT_FORWARDS)
#define FABLE_RETAIL_CTEXT_FORWARDS
#endif
// Retail opt-in (chunk 735, rows 0x005729D8 / 0x00573792 CTCInventoryExperience::AddStatToList(PC)): the PDB class
// NUISystem::CText (RTTI .?AVCText@NUISystem@@, single base NUISystem::CChangingStateComponent at +0, rtti_bases.tsv), sizeof
// 0x18C. Retail vtable 0x01249CCC adds nine slots (142..150) after CChangingStateComponent's 141. The three SetValue
// overloads sit at 143..145, which VC7.1 lays out in reverse declaration order: retail slot 145 = 0x0054F370, 144 =
// 0x0054F410, 143 = 0x0054FBC0, the same address order as Ego_r.pdb's SetValue(const CCharString&,bool,bool) 0x005C9460 <
// SetValue(const CWideString&,bool,bool) 0x005C94D0 < SetValue(unsigned long,const CWideString&,bool) 0x005C9DB0; the rows
// call slot 144 (+0x240) with (text, true, true).
// Chunk 749 (row 0x0054EF00 CText::Draw): slot 142 (0x0054FF10, `lea eax,[ecx+15Ch]`) returns &Value: it is FableWin.pdb
// ?GetValue@CText@NUISystem@@UAEABVCWideString@@XZ (chunk 735 had called it GetAlignment). Slots 146..150 from their
// retail bodies: 146 GetFont 0x0054FF20 (&PFont, +0x160), 147 SetTextWindow 0x0054FFB0 (landed), 148 GetTextWindow
// 0x0054FFE0 (&Window, +0x178), 149 ForceWidth 0x0054FB10 (landed), 150 GetAlignment 0x0054FFF0 (landed; Draw calls +0x258
// and branches on 1 / 2). Draw / Update / the destructor are overrides (slots 2 / 1 / 0) and add no slot.
// FABLE_RETAIL_CTEXT_LAYOUT (chunk 749) types the members (Ego_r.pdb minus 0x30, the landed ctor 0x0054F5C0 / dtor
// 0x0054F6E0); it needs engine/CEnginePrimitiveHandle.h, so the opaque default stays for the chunk-735 rows.
#include "engine/NUISystem_CChangingStateComponent.h"
#ifdef FABLE_RETAIL_CTEXT_LAYOUT
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/C2DBoxF.h"
#endif
class CFontBank;
class C2DBoxF;
namespace NUISystem {
enum ETextAlignement;                                             // MS forward enum (engine/NUISystem_CUIDef.h retail branch)
class CText : public CChangingStateComponent {
public:
#ifdef FABLE_RETAIL_CTEXT_LAYOUT
    CText(long);
    CText(const CText&);
    virtual ~CText();
    virtual void Update(float);                                      // slot 1
    virtual void Draw(CIEngine&, CEnginePrimitiveHandle*, long, long*, CComponent*);   // slot 2
#endif
#ifdef FABLE_RETAIL_CTEXT_OVERRIDES
    // Opt-in (kit C_UITABLES_1): the other slots in which the table 0x01249CCC differs from CChangingStateComponent's, as in Fable.exe; Ego_r.pdb /
    // FableWin.pdb spellings. Declarations only, no layout change. It takes FABLE_RETAIL_CTEXT_FORWARDS (Initialise, slot 43) along.
    virtual C2DVector GetSize() const;                                  //  23 0x0054FF30
    virtual float CanScroll(bool, C2DBoxF&);                            //  88 0x0054ECB0
    virtual void MakeUnavailable();                                     //  92 0x0054FF70
    virtual void MakeUnavailableDynamically();                          //  93 0x0054FF80
    virtual void MakeAvailable();                                       //  94 0x0054FF90
    virtual void MakeAvailableDynamically();                            //  95 0x0054FFA0
    virtual C2DVector GetDynamicSize() const;                           // 111 0x0054FF50
    void GetDataFromDef();                                              // not virtual, 0x0054ED90
#endif
    virtual const CWideString& GetValue();                           // slot 142
    virtual void SetValue(const CCharString&, bool, bool);           // slot 145
    virtual void SetValue(const CWideString&, bool, bool);           // slot 144
    virtual void SetValue(unsigned long, const CWideString&, bool);  // slot 143
    virtual CCountedPointer<CFontBank>& GetFont();                   // slot 146
    virtual void SetTextWindow(C2DBoxF&);                            // slot 147
    virtual C2DBoxF& GetTextWindow();                                // slot 148
    virtual void ForceWidth(float);                                  // slot 149
    virtual ETextAlignement GetAlignment() const;                    // slot 150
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
#ifdef FABLE_RETAIL_CTEXT_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_NUIFWD; F1-H1, override of an existing NUISystem::CChangingStateComponent slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?Initialise@CText@NUISystem@@UAEXXZ: vtable slot 43 = 0x0054EC90, a jmp to the base body.
public:
    virtual void Initialise();                                          // 43 0x0054EC90
#endif
};
}
FABLE_STATIC_ASSERT_AT(66, sizeof(NUISystem::CText) == 0x18c);
#endif
#else
#ifndef FABLE_ENGINE_CTEXT_H
#define FABLE_ENGINE_CTEXT_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CText = 0x1bc.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CText = 0x18c.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCPPointerInfo;
class CFontBank;
class CWideStringData;

#pragma pack(push, 1)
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
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(178, sizeof(CText) == 0x18c);
FABLE_STATIC_ASSERT_AT(179, offsetof(CText, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(180, offsetof(CText, Value_PStringData) == 0x15c);
FABLE_STATIC_ASSERT_AT(181, offsetof(CText, PFont_Data) == 0x160);
FABLE_STATIC_ASSERT_AT(182, offsetof(CText, PFont_Info) == 0x164);
FABLE_STATIC_ASSERT_AT(183, offsetof(CText, Handle) == 0x168);
FABLE_STATIC_ASSERT_AT(184, offsetof(CText, HandleDropShadowBottomRight) == 0x170);
FABLE_STATIC_ASSERT_AT(185, offsetof(CText, Window_TLX) == 0x178);
FABLE_STATIC_ASSERT_AT(186, offsetof(CText, Window_TLY) == 0x17c);
FABLE_STATIC_ASSERT_AT(187, offsetof(CText, Window_BRX) == 0x180);
FABLE_STATIC_ASSERT_AT(188, offsetof(CText, Window_BRY) == 0x184);
FABLE_STATIC_ASSERT_AT(189, offsetof(CText, ScaleText) == 0x188);
FABLE_STATIC_ASSERT_AT(190, offsetof(CText, Unavailable) == 0x189);
FABLE_STATIC_ASSERT_AT(191, offsetof(CText, NoRenderNextFrame) == 0x18a);

#endif // FABLE_ENGINE_CTEXT_H
#endif
