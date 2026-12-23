// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_MEMBERS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_MEMBERS
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DVIEWPORT_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DVIEWPORT_H
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_MEMBERS
// Retail opt-in (chunk 892, row 0x00BE1C10 Update): the typed class over the polymorphic CEngineInternalPrimitiveBase
// (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS), own members in Ego_r.pdb order and names with retail offsets (0x00BE1C10 writes
// Viewport +0x48, the FOVs +0x58 / +0x5C, Use2DFOV +0x60, AlphaMaskInfo +0x64.., Layer +0x90; Primitives +0x94 is a 12-byte STLport
// vector). Update is the public virtual ?Update@CEngineInternalPrimitive2DViewport@@UAEXABVCEnginePrimitive@@K@Z (Ego_r.pdb).
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS
#endif
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C2DBoxF.h"
#include "engine/C2DAlphaMaskInfo.h"
#include "engine/CArray.h"
class CEnginePrimitive;
class CEnginePrimitiveHandle;
#if defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_CLEARCHILD) || defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_CTOR)
#include "engine/CEnginePrimitiveHandle.h"
#endif
enum EEngine2DLayer;
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
class CEnginePersistentPrimitiveBase;
class CEnginePrimitive;
#endif
class CEngineInternalPrimitive2DViewport : public CEngineInternalPrimitiveBase {
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
public:
    virtual unsigned long AddChildPrimitive(const CEnginePrimitive&, unsigned long);                                         // slot 6 0x00BE2310
    virtual void SetChildPrimitive(unsigned long, const CEnginePrimitive&, unsigned long);                                   // slot 8 0x00BE23F0
    virtual void ClearChildPrimitive(unsigned long);                                                                         // slot 10 0x00BE2120
    virtual void ClearAllChildPrimitives();                                                                                  // slot 11 0x00BE22C0
    virtual CEnginePersistentPrimitiveBase* GetChildPrimitive(unsigned long);                                                // slot 12 0x00BE1DF0
    virtual void PostRender();                                                                                               // slot 14 0x00BE1DB0
    virtual unsigned long GetRenderLayerMask() const;                                                                        // slot 28 0x00BE1B80
private:
#endif
public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_CTOR
    // Opt-in (row 0x00BE21F0): the constructor; the destructor is compiler-made in both PDBs, so it is not declared.
    CEngineInternalPrimitive2DViewport();                          // 0x00BE21F0
    void Render();                                                 // 0x00BE1E70 (declaration for the unit's manager function 0x00BE2190)
#else
    virtual ~CEngineInternalPrimitive2DViewport();
#endif
    virtual void Update(const CEnginePrimitive& primitive, unsigned long flags);   // 0x00BE1C10
    C2DBoxF                        Viewport;                       // +0x48
    float                          HorizontalFOV;                  // +0x58
    float                          VerticalFOV;                    // +0x5c
    bool                           Use2DFOV;                       // +0x60
    C2DAlphaMaskInfo               AlphaMaskInfo;                  // +0x64
    EEngine2DLayer                 Layer;                          // +0x90
    CArray<CEnginePrimitiveHandle> Primitives;                     // +0x94
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_CLEARCHILD
    // hand2c opt-in (row 0x00BE2120): Ego_r.pdb / FableWin.pdb ?ClearChildPrimitive@CEngineInternalPrimitive2DViewport@@UAEXK@Z (virtual),
    // FableWin.pdb ?HasChildPrimitive@...@@QBE_NK@Z (public const inline; body as CEngineInternalPrimitiveGroup's, whose landed twin
    // 0x00BC62D0 is the same code with Primitives at +0x50) and ?UpdateRenderLayerMask@...@@QAEXXZ (0x00BE1D80). No layout change.
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
    virtual void ClearChildPrimitive(unsigned long index);         // 0x00BE2120
#endif
    bool HasChildPrimitive(unsigned long index)const {return index<Primitives.size() && !Primitives[index].IsNull();}
    void UpdateRenderLayerMask();                                  // 0x00BE1D80
#endif
};
FABLE_STATIC_ASSERT_AT(30, sizeof(CEngineInternalPrimitive2DViewport) == 0xa0);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEngineInternalPrimitive2DViewport = 0xa4.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEngineInternalPrimitive2DViewport = 0xa0.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CGraphicDataBank;

#pragma pack(push, 1)
class CEngineInternalPrimitive2DViewport {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char _pad_0x14[0x4];                            // +0x14
    unsigned char _pad_0x18[0x4];                            // +0x18
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char _pad_0x20[0x4];                            // +0x20
    unsigned char _pad_0x24[0x4];                            // +0x24
    unsigned char _pad_0x28[0x4];                            // +0x28
    unsigned char _pad_0x2c[0x4];                            // +0x2c
    unsigned char _pad_0x30[0x4];                            // +0x30
    unsigned char _pad_0x34[0x4];                            // +0x34
    unsigned char _pad_0x38[0x4];                            // +0x38
    unsigned char _pad_0x3c[0x4];                            // +0x3c
    unsigned char _pad_0x40[0x4];                            // +0x40
    unsigned char _pad_0x44[0x4];                            // +0x44
    float         Viewport_TLX;                              // +0x48 C2DBoxF::TLX
    float         Viewport_TLY;                              // +0x4c C2DBoxF::TLY
    float         Viewport_BRX;                              // +0x50 C2DBoxF::BRX
    float         Viewport_BRY;                              // +0x54 C2DBoxF::BRY
    float         HorizontalFOV;                             // +0x58
    float         VerticalFOV;                               // +0x5c
    bool          Use2DFOV;                                  // +0x60
    unsigned char _pad_0x61[0x3];                            // +0x61
    unsigned char AlphaMaskInfo[0x2c];                       // +0x64 C2DAlphaMaskInfo
    unsigned char Layer[0x4];                                // +0x90 EEngine2DLayer
    unsigned char Primitives[0xc];                           // +0x94 CArray<CEnginePrimitiveHandle>
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(78, sizeof(CEngineInternalPrimitive2DViewport) == 0xa0);
FABLE_STATIC_ASSERT_AT(79, offsetof(CEngineInternalPrimitive2DViewport, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(80, offsetof(CEngineInternalPrimitive2DViewport, Viewport_TLX) == 0x48);
FABLE_STATIC_ASSERT_AT(81, offsetof(CEngineInternalPrimitive2DViewport, Viewport_TLY) == 0x4c);
FABLE_STATIC_ASSERT_AT(82, offsetof(CEngineInternalPrimitive2DViewport, Viewport_BRX) == 0x50);
FABLE_STATIC_ASSERT_AT(83, offsetof(CEngineInternalPrimitive2DViewport, Viewport_BRY) == 0x54);
FABLE_STATIC_ASSERT_AT(84, offsetof(CEngineInternalPrimitive2DViewport, HorizontalFOV) == 0x58);
FABLE_STATIC_ASSERT_AT(85, offsetof(CEngineInternalPrimitive2DViewport, VerticalFOV) == 0x5c);
FABLE_STATIC_ASSERT_AT(86, offsetof(CEngineInternalPrimitive2DViewport, Use2DFOV) == 0x60);
FABLE_STATIC_ASSERT_AT(87, offsetof(CEngineInternalPrimitive2DViewport, AlphaMaskInfo) == 0x64);
FABLE_STATIC_ASSERT_AT(88, offsetof(CEngineInternalPrimitive2DViewport, Layer) == 0x90);
FABLE_STATIC_ASSERT_AT(89, offsetof(CEngineInternalPrimitive2DViewport, Primitives) == 0x94);

#endif // FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_MEMBERS
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DVIEWPORT_H
