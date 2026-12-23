// CTCEmoteIcon::CTCEmoteIcon(CThing*) -- CTCBase(thing), the CTCEmoteIcon vtable, timer 0, empty emote text, icon/scale 0, type 2, priority 8, alpha 0xff, replaceable + enabled, and an empty CEnginePrimitiveHandle
// Leaf: ??0CTCEmoteIcon@@QAE@PAVCThing@@@Z
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071AFE0, length 93 bytes (+ int3 padding). Manifest label "CTCHero::CTCHero"
// is propagated; vtable 0x01265ABC = CTCEmoteIcon (rtti-vtables.tsv).
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, CWideString::CWideString() @ 0x0099AED0 (manifest "CCharString" is a
// propagated twin label), CBaseClass::CBaseClass() @ 0x0099A2D0 (base of CEnginePrimitiveHandle; manifest "CBase").
// Shape: Ego_r.pdb layout (0x30 bytes): ActiveTimer +0xc, EmoteText +0x10, EmoteIcon +0x14, EmoteScale +0x18, EmoteType +0x1c,
// EmotePriority +0x20, EmoteAlpha +0x24 (uchar), Replaceable +0x25, Enabled +0x26, PrimitiveHandle +0x28 (vptr + counted
// pointer). Initialisers in declaration order around the out-of-line CWideString constructor (ebx = 0, al = 1 shared by the
// two bools); the handle's inline constructor runs last: CBaseClass(), its vtable 0x0122F598, then the
// CIVCountedPointer member's inline null constructor (`mov [edi+4],ebx` after the vtable store).
// Local model: no engine header exists for CTCEmoteIcon; engine/CTCBase.h is a flattened POD (vptr as a data member), so the
// polymorphic CTCBase is modelled locally.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
class CThing;


class CWideString { public:
    void* PStringData;
    CWideString();                                          // 0x0099AED0
};

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"

class CTCEmoteIcon : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void HandleMessage(const NTCMessages::CMessageBase &);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
 public:                             // vtable 0x01265ABC
    long ActiveTimer;                                       // +0x0c
    CWideString EmoteText;                                  // +0x10
    long EmoteIcon;                                         // +0x14
    float EmoteScale;                                       // +0x18
    long EmoteType;                                         // +0x1c EEmoteType
    long EmotePriority;                                     // +0x20 EEmotePriority
    unsigned char EmoteAlpha;                               // +0x24
    bool Replaceable;                                       // +0x25
    bool Enabled;                                           // +0x26
    CEnginePrimitiveHandle PrimitiveHandle;                 // +0x28
    CTCEmoteIcon(CThing* thing);
};

CTCEmoteIcon::CTCEmoteIcon(CThing* thing)
    : CTCBase(*thing), ActiveTimer(0), EmoteIcon(0), EmoteScale(0.0f), EmoteType(2), EmotePriority(8),
      EmoteAlpha(0xff), Replaceable(true), Enabled(true)
{
}