#ifdef FABLE_RETAIL_CSURFACE
#ifndef FABLE_ENGINE_CSURFACE_H
#define FABLE_ENGINE_CSURFACE_H
#include "fable_compiler.h"
struct IDirect3DSurface9;
// Layout: original size16; real virtual destructor, fields4/8/12. Last pointer is not initialized by default ctor.
class CSurface {
public:
 CSurface() :PD3DSurface(0),AllocationSource(0) {}
#ifdef FABLE_RETAIL_SHADOW_BUFFERS_PASS27
public:
 bool InitialiseAsDepthBuffer(const C2DExtentsI&,const CPixelFormat&,ESurfaceMultisampleType,bool);
#endif
#ifdef FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
 // Retail opt-in (chunk 792, row 0x00AB8E10 CStaticFontBank::CStaticFontBank): the destructor is inline in retail (the
 // GetSurfaceLevel temporary is destroyed in place: vtable 0x0122F84C stored, then ?Uninitialise@CSurface@@QAEXXZ 0x009F2E20
 // called; no out-of-line ??1CSurface is bound) and Ego_r.pdb ?CopyFromMemory@CSurface@@QAEXPBVC2DBoxI@@PBX0ABVCPixelFormat@@JK@Z
 // (0x009F4390, six arguments: destination box, source pixels, source box, source format, source pitch, colour key).
#ifdef FABLE_RETAIL_CSURFACE_FORCEINLINE_DTOR
 // Per-TU inline opt-in (chunk 886, row 0x0041E6D3 NUISystem::CManager::Action): the GetSurfaceLevel temporary of LOAD_PHOTO is destroyed in
 // place at 0x00426747 (vtable stored, Uninitialise 0x009F2E20 called) past VC7.1's caller-size inline budget, which calls ??1CSurface there.
 FABLE_FORCEINLINE
#endif
 virtual ~CSurface() { Uninitialise(); }
 void CopyFromMemory(const class C2DBoxI* destRect, const void* source, const class C2DBoxI* sourceRect,
                     const class CPixelFormat& sourceFormat, long sourcePitch, unsigned long colourKey);   // 0x009F4390
#else
 virtual ~CSurface();
#endif
#ifdef FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
 void Uninitialise() {if(PD3DSurface){PD3DSurface->Release();PD3DSurface=0;AllocationSource=0;}}
 void CopyToMemoryB8G8R8A8(unsigned char* dest,const class C2DBoxI* psrc_area);
#ifndef FABLE_RETAIL_CSURFACE_LOADGRAPHICFRAME
 bool InitialiseAsImage(const class C2DExtentsI& size,const class CPixelFormat& format,bool);
#endif
#else
 void Uninitialise();                                     // 0x009F2E20
#endif
#ifdef FABLE_RETAIL_CSURFACE_PREALLOCATED
 // Opt-in (hand3c2, row 0x009BF7E0 CDisplayManager::CreateDevice): Ego_r.pdb / Ego_d.pdb / FableWin.pdb
 // ?InitialiseFromPreallocatedSurface@CSurface@@QAEXPAUIDirect3DSurface9@@_N@Z (landed 0x009F2EC0; Ego_d parameters d3dsurface, add_ref).
 // Declaration only.
 void InitialiseFromPreallocatedSurface(IDirect3DSurface9* d3dsurface, bool add_ref);   // 0x009F2EC0
#endif
#ifdef FABLE_RETAIL_CSURFACE_GETD3DSURFACE
 // Retail opt-in (wf19, row 0x0055D180 CTCPhotojournalCapture::TakeQuickScreenshot): FableWin.pdb ?GetD3DSurface@CSurface@@QBEPAUIDirect3DSurface9@@XZ
 // (debug only, inline in release: the row reads BackBufferSurface.PD3DSurface, +0x30 of the display manager, in place).
 IDirect3DSurface9* GetD3DSurface() const { return PD3DSurface; }
#endif
#ifdef FABLE_RETAIL_CSURFACE_READONLYLOCK
 // Retail opt-in (chunk Q9, row 0x009F3010): Ego_r.pdb / FableWin.pdb ?ReadOnlyLock@CSurface@@QBE?AVCSurfaceLockedRect@@K@Z (hidden result,
 // `ret 8`). Needs CSurfaceLockedRect complete (engine/CSurfaceLockedRect.h) before the include; GetDimensions comes from
 // FABLE_RETAIL_CSURFACE_BITMAP. Declaration only.
 CSurfaceLockedRect ReadOnlyLock(unsigned long flags) const;            // 0x009F3010
#endif
#ifdef FABLE_RETAIL_CSURFACE_LOADGRAPHICFRAME
 // Retail opt-in (chunk 2004, row 0x009FED30 CGraphicDataBank::LoadGraphicFrame; with FABLE_RETAIL_CSURFACE_COPYFROMMEMORY for the inline
 // destructor): Ego_r.pdb / FableWin.pdb ?GetByteLength@CSurface@@QBEKXZ (0x009F2FC0), ?Lock@CSurface@@QAE?AVCSurfaceLockedRect@@K@Z
 // (0x009F33E0, hidden result), ?Unlock@CSurface@@QBEXXZ (0x009F2DC0: Ego_r order GetRefCount 0x00B46A60 / Unlock 0x00B46A90 = retail
 // 0x009F2DA0 / 0x009F2DC0), ?InitialiseAsImage@CSurface@@QAE_NABVC2DExtentsI@@ABVCPixelFormat@@_N@Z (0x009F3230) and
 // ?CopyFromSurface@CSurface@@QAEXPBVC2DBoxI@@ABV1@0K@Z (0x009F37E0), all out of line in retail. Declarations only.
 unsigned long GetByteLength() const;                     // 0x009F2FC0
 class CSurfaceLockedRect Lock(unsigned long flags);      // 0x009F33E0
 void Unlock() const;                                     // 0x009F2DC0
#ifdef FABLE_RETAIL_CSURFACE_SETPIXEL
 // NF63 (round 7, row 0x00B4F420): Ego_r.pdb 0x00B46EC0 / FableWin.pdb 0x030C9BB0
 // ?SetPixel@CSurface@@QAEXJJABVCRGBColour@@ABVCSurfaceLockedRect@@@Z, out of line in retail at 0x009F31C0. Declaration only.
 void SetPixel(long x, long y, const class CRGBColour& colour, const class CSurfaceLockedRect& rect);   // 0x009F31C0
#endif
 bool InitialiseAsImage(const class C2DExtentsI& size, const class CPixelFormat& format, bool);   // 0x009F3230
 void CopyFromSurface(const class C2DBoxI* destRect, const CSurface& source, const class C2DBoxI* sourceRect,
                      unsigned long filter);              // 0x009F37E0
#endif
#ifdef FABLE_RETAIL_CSURFACE_SETPIXEL_COLOUR
 // hand3c opt-in (row 0x0066CD50 CRegionMinimap::BuildRegionMinimapTGA): Ego_r.pdb 0x00B47DF0 / FableWin.pdb 0x030C9F20
 // ?SetPixel@CSurface@@QAEXJJABVCRGBColour@@@Z, out of line in retail at 0x009F4120 (call at 0x0066CE8F). Declaration only.
 void SetPixel(long x, long y, const class CRGBColour& colour);   // 0x009F4120
#endif
#ifdef FABLE_RETAIL_CSURFACE_SAVEASTGA
 // Opt-in (wfA2, row 0x00435530 CDisplayEngine::DoRender): Ego_r.pdb ?SaveAsTGA@CSurface@@QBE_NABVCWideString@@PBVC2DExtentsI@@_N@Z, out of
 // line in retail at 0x009F4590 (DoRender 0x00435E24 / 0x00435EF1, ecx = GPDisplayManager + 0x2C). Parameter names descriptive. Declaration only.
 bool SaveAsTGA(const class CWideString& filename, const class C2DExtentsI* extents, bool flag) const;   // 0x009F4590
#endif
#ifdef FABLE_RETAIL_CSURFACE_AUTOSWIZZLE
 // Opt-in (chunk 2001, row 0x00B3C5D0): Ego_r.pdb ?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z (0x009F3470; the stipple texture's
 // level 0 is filled with `push 80h ; push data` = (data, pitch)). Declaration only.
 void CopyFromMemoryAutoSwizzle(void* data, long pitch);  // 0x009F3470
#endif
#ifdef FABLE_RETAIL_CSURFACE_AUTOUNSWIZZLE
 // Opt-in (B2 kit B_SURFLOCK_1, row 0x009F3520): Ego_r.pdb / FableWin.pdb ?CopyToMemoryAutoUnswizzle@CSurface@@QAEXPAXJ@Z, the
 // locked surface copied row by row into a linear buffer (the PC build does no unswizzling). Declaration only.
 void CopyToMemoryAutoUnswizzle(void* data, long pitch);  // 0x009F3520
#endif
#ifdef FABLE_RETAIL_CSURFACE_ASSIGN
 // Retail opt-in (chunk 2008, row 0x00B665E0): Ego_r.pdb / FableWin.pdb ??4CSurface@@QAEAAV0@ABV0@@Z, out of line in retail at
 // 0x009F2E70 (the GetSurfaceLevel result assigned, then the temporary destroyed in place). Declaration only.
 CSurface& operator=(const CSurface& other);              // 0x009F2E70
#endif
#if defined(FABLE_RETAIL_CSURFACE_COPYFROMSURFACE) && !defined(FABLE_RETAIL_CSURFACE_LOADGRAPHICFRAME)
 // Retail opt-in (chunk 2018, row 0x00B2B180): Ego_r.pdb / FableWin.pdb ?CopyFromSurface@CSurface@@QAEXPBVC2DBoxI@@ABV1@0K@Z (0x009F37E0,
 // out of line; the same declaration as chunk 2004's FABLE_RETAIL_CSURFACE_LOADGRAPHICFRAME block). Declaration only.
 void CopyFromSurface(const class C2DBoxI* destRect, const CSurface& source, const class C2DBoxI* sourceRect,
                      unsigned long filter);              // 0x009F37E0
#endif
#ifdef FABLE_RETAIL_CSURFACE_BITMAP
 // Retail opt-in (chunk 858, row 0x00494900 CFrontendGameComponent::Output): Ego_r.pdb ?GetDimensions@CSurface@@QBE?AVC2DExtentsI@@XZ
 // (0x00B46C70 = the landed retail 0x009F2F90, hidden result) and ?LoadFromBitmapFileToPreallocatedSurface@CSurface@@QAE_NABVCWideString@@K@Z
 // (0x00B46AA0 = the landed retail 0x009F2DD0). Needs C2DExtentsI / CWideString complete at the call. Declarations only.
#ifdef FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
 // Per-TU inline opt-in (workflow wf10, row 0x009F4390 CSurface::CopyFromMemory): CSurface.cpp expands GetDimensions in place (the
 // GetDesc call and the desc read; one GetDesc per GetWidth / GetHeight at 0x009F43C5 / 0x009F43DB). Needs engine/Direct3DSurface9.h.
 C2DExtentsI GetDimensions() const {_D3DSURFACE_DESC desc;PD3DSurface->GetDesc(&desc);return C2DExtentsI(desc.Width,desc.Height);}
#else
 C2DExtentsI GetDimensions() const;                       // 0x009F2F90
#endif
 bool LoadFromBitmapFileToPreallocatedSurface(const class CWideString& filename, unsigned long filter);   // 0x009F2DD0
 // FableWin.pdb ?GetWidth@CSurface@@QBEKXZ / ?GetHeight@CSurface@@QBEKXZ (debug only, inline in release: Output 0x00494900 calls
 // GetDimensions 0x009F2F90 once per extent and keeps the one field). Needs C2DExtentsI complete before the include.
#ifdef FABLE_RETAIL_CSURFACE_SIZE_OUTOFLINE
 // Retail opt-in (agentNF20, 2026-11-11, rows 0x00415BD0 / 0x00415BF0): retail also keeps out-of-line copies (`sub esp,8 ; push
 // the temporary ; call 0x009F2F90 ; mov eax,[eax] / [eax+4]`), Ego_r.pdb (0x00414F70 / 0x00414F90) + FableWin.pdb ?GetWidth@CSurface@@QBEKXZ / ?GetHeight@CSurface@@QBEKXZ;
 // CMainGameComponent::AppReinitFunc 0x004167DA calls GetHeight 0x00415BF0. Declarations only; the rows define them.
 unsigned long GetWidth() const;                          // 0x00415BD0
 unsigned long GetHeight() const;                         // 0x00415BF0
#else
#ifdef FABLE_RETAIL_CSURFACE_GETWIDTH_FORCEINLINE
 // Per-TU inline opt-in (agentNF20, 2026-11-11, row 0x004167DA CMainGameComponent::AppReinitFunc): the size-optimised TU expands
 // GetWidth in place (its C2DExtentsI temporary keeps its own slot) while it calls the out-of-line GetHeight 0x00415BF0.
 FABLE_FORCEINLINE
#endif
 unsigned long GetWidth() const { return GetDimensions().X; }
#ifdef FABLE_RETAIL_CSURFACE_GETHEIGHT_OUTOFLINE
 // Per-TU opt-in (agentNF20, 2026-11-11, row 0x004167DA): the call to the out-of-line copy 0x00415BF0 (see SIZE_OUTOFLINE above).
 unsigned long GetHeight() const;                         // 0x00415BF0
#else
 unsigned long GetHeight() const { return GetDimensions().Y; }
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CSURFACE_COPYFROMMEMORY_BODY
 // Retail opt-in (workflow wf10, row 0x009F4390 CSurface::CopyFromMemory): CSurface.cpp expands GetPixelFormat (out-of-line copy
 // 0x009F2F60) in place: GetDesc, then the CPixelFormat(_D3DFORMAT) constructor (Initialise 0x009E3830, no -1 store). Ego_r.pdb
 // private ?CanDoProperSignedConversion@CSurface@@AAE_NPBVC2DBoxI@@0ABVCPixelFormat@@@Z (0x009F35D0) and
 // ?CopyFromUnsignedDataToSignedSurface@CSurface@@AAEXPBXABVCPixelFormat@@J@Z (0x009F36E0), public
 // ?CopyFromMemory@CSurface@@QAEXPBVC2DBoxI@@PBX0J@Z (0x009F3B00). Needs CPixelFormat complete and engine/Direct3DSurface9.h.
 CPixelFormat GetPixelFormat() const {_D3DSURFACE_DESC desc;PD3DSurface->GetDesc(&desc);return CPixelFormat(desc.Format);}
 void CopyFromMemory(const class C2DBoxI* destRect, const void* source, const class C2DBoxI* sourceRect, long sourcePitch);   // 0x009F3B00
private:
 bool CanDoProperSignedConversion(const class C2DBoxI* destRect, const class C2DBoxI* sourceRect, const class CPixelFormat& sourceFormat);   // 0x009F35D0
 void CopyFromUnsignedDataToSignedSurface(const void* source, const class CPixelFormat& sourceFormat, long sourcePitch);   // 0x009F36E0
public:
#elif defined(FABLE_RETAIL_CSURFACE_PIXELFORMAT)
 // chunk 751 (row 0x009BEE40): Ego_r.pdb ?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ (0x009F2F60, by value through the hidden
 // pointer). Needs CPixelFormat complete (engine/CPixelFormat.h) before the include.
 CPixelFormat GetPixelFormat() const;
#endif
#ifdef FABLE_RETAIL_CSURFACE_CLEARCOLOUR
 // Retail opt-in (wfE7, row 0x00B3CB30): Ego_r.pdb / FableWin.pdb ?Clear@CSurface@@QAEXABVCRGBColour@@@Z (retail 0x009F3FF0). Declaration only.
 void Clear(const class CRGBColour& colour);                          // 0x009F3FF0
#endif
#ifdef FABLE_RETAIL_CSURFACE_CLEAR
 // Retail opt-in (Codex pass 17): original SDK interface and PDB methods, complete native fields unchanged.
 CSurfaceLockedRect Lock(unsigned long);
 void Clear();
 void Unlock()const{PD3DSurface->UnlockRect();}
 unsigned long GetByteLength()const {
  _D3DSURFACE_DESC desc;PD3DSurface->GetDesc(&desc);
  return GetPixelFormat().GetColourDepth()*desc.Width*desc.Height/8;
 }
#endif
#ifdef FABLE_RETAIL_CSURFACE_COPYTOMEMORY
 // Add-only opt-in (w22 b1208 row 0x009F39A0): Ego_r.pdb / FableWin.pdb ?CopyToMemory@CSurface@@QAEXPBVC2DBoxI@@PAX0J@Z (Ego_r
 // 0x00B476B0, between CopyFromSurface and CopyFromMemory; FableWin 0x030C7BC0 parameters dest_area, pdest, src_area, dest_pitch).
 // Out of line in retail. Declaration only, no layout change.
 void CopyToMemory(const class C2DBoxI* dest_area, void* pdest, const class C2DBoxI* src_area, long dest_pitch);   // 0x009F39A0
#endif
#ifdef FABLE_RETAIL_CSURFACE_LOCK
 // Retail opt-in (wf16, row 0x009F3B00 CSurface::CopyFromMemory 4-arg): Lock 0x009F33E0 + inline Unlock, GetByteLength 0x009F2FC0
 // called out of line (Ego_r.pdb ?GetByteLength@CSurface@@QBEKXZ). Declarations only (no inline GetByteLength body, unlike _CLEAR).
 CSurfaceLockedRect Lock(unsigned long);
 void Unlock()const{PD3DSurface->UnlockRect();}
 unsigned long GetByteLength()const;                      // 0x009F2FC0
#endif
#ifdef FABLE_RETAIL_CSURFACE_GETBYTELENGTH
 // Retail opt-in (agentNF32, 2026-11-12, row 0x009F2FC0 itself): Ego_r.pdb 0x00B46CA0 / FableWin.pdb 0x030C5F90 ?GetByteLength@CSurface@@QBEKXZ;
 // the row defines it beside GetPixelFormat (FABLE_RETAIL_CSURFACE_PIXELFORMAT). Declaration only; do not combine with _LOCK / _CLEAR.
 unsigned long GetByteLength()const;                      // 0x009F2FC0
#endif
#ifdef FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
 // Retail opt-in (egod e02, row 0x009FAF70 CTexture::GenerateMipmapsWithGPU): Ego_r.pdb 0x00B46BF0 / FableWin.pdb
 // ?InitialiseFromTextureMipmap@CSurface@@QAEXPAUIDirect3DSurface9@@@Z (retail 0x009F2F10, bound) and the user copy constructor
 // ??0CSurface@@QAE@ABV0@@Z (retail 0x009F2D60, bound; called for CTexture::GetSurfaceLevel's by-value result, 0x009FB03D).
 // Declarations only; no layout change.
 CSurface(const CSurface& other);                         // 0x009F2D60
 void InitialiseFromTextureMipmap(IDirect3DSurface9* surface);   // 0x009F2F10
#endif
#ifdef FABLE_RETAIL_CSURFACE_SWIZZLE
 // Retail opt-in (agentNF20, 2026-11-11, rows 0x009F4330 / 0x009F4360): Ego_r.pdb (0x00B48030 / 0x00B48060, the order of retail) +
 // FableWin.pdb ?Swizzle@CSurface@@QAEXK@Z / ?Unswizzle@CSurface@@QAEXK@Z; the PC bodies only lock (Lock 0x009F33E0) and Unlock.
 // Needs FABLE_RETAIL_CSURFACE_CLEAR (Lock / Unlock). Declarations only.
 void Swizzle(unsigned long lockFlags);                   // 0x009F4330
 void Unswizzle(unsigned long lockFlags);                 // 0x009F4360
#endif
private:
 IDirect3DSurface9* PD3DSurface;
 unsigned long AllocationSource;
 void* PAllocatedMemory;
#ifdef FABLE_RETAIL_CSURFACE_HP7_DECLS   // HP8 (2026-11-29): add-only member declarations (both PDB sets), defined by no landed row
public:
    void Swizzle(class CSurfaceLockedRect &);   // 0x009F2E40 Ego_r.pdb / FableWin.pdb (the overload beside Swizzle(unsigned long) 0x009F4330)
public:
    void Unswizzle(class CSurfaceLockedRect &);   // 0x009F2E50 Ego_r.pdb / FableWin.pdb (the overload beside Unswizzle(unsigned long) 0x009F4360)
#endif
};
#ifdef FABLE_RETAIL_CSURFACE_LOCK_BODY
#ifndef FABLE_RETAIL_C2DEXTENTSI_INITIALISE
// Guard (HP6, 2026-11-29): without the owner's C2DExtentsI spelling the copy below is 135 B, not the owner's 141 B body (HP5).
#error engine/CSurface.h: FABLE_RETAIL_CSURFACE_LOCK_BODY needs FABLE_RETAIL_C2DEXTENTSI_INITIALISE defined before the include
#endif
// Add-only opt-in (HP5, 2026-11-29; RHP4-5, the CSurface pair 0x009F40A0 / 0x009F3B00): the landed owner 0x009F33E0's Lock body,
// verbatim, as a noinline inline (one pick-any COMDAT per TU, never expanded: retail calls 0x009F33E0). Ego_r.pdb / FableWin.pdb
// ?Lock@CSurface@@QAE?AVCSurfaceLockedRect@@K@Z. Needs: Lock declared (_CLEAR or _LOCK), GetDimensions inline (_DIMENSIONS_INLINE),
// engine/Direct3DSurface9.h and engine/CSurfaceLockedRect.h before the include. The owner's C2DExtentsI is the Initialise spelling:
// the includer defines FABLE_RETAIL_C2DEXTENTSI_INITIALISE (engine/C2DExtentsI.h), or the copy is not the owner's body.
__declspec(noinline) inline CSurfaceLockedRect CSurface::Lock(unsigned long flags)
{
    C2DExtentsI dimensions = GetDimensions();
    tagRECT rect; rect.top = 0; rect.left = 0; rect.bottom = dimensions.Y; rect.right = dimensions.X;
    _D3DLOCKED_RECT locked;
    if (PD3DSurface->LockRect(&locked, &rect, flags) >= 0) {
        CSurfaceLockedRect result; result.Dimensions = dimensions; result.Pitch = locked.Pitch; result.PMem = (unsigned char*)locked.pBits; return result;
    }
    CSurfaceLockedRect result; result.Pitch = 0; result.PMem = 0; result.Dimensions = C2DExtentsI(0, 0); return result;
}
#endif
#ifdef FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
FABLE_STATIC_ASSERT_AT(195, sizeof(CSurface)==0x10);
#endif
#endif
#else
#ifndef FABLE_ENGINE_CSURFACE_H
#define FABLE_ENGINE_CSURFACE_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CSurface = 0x10.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct IDirect3DSurface9;

#pragma pack(push, 1)
class CSurface {
public:
#ifdef FABLE_RETAIL_CSURFACE_GETNEXTVALIDDIMENSIONS_ONE
    // Opt-in (row 0x009F3220) for the flattened view: both PDBs. Declaration only.
    static class C2DExtentsI __fastcall GetNextValidDimensions(const class C2DExtentsI& size, const class CPixelFormat& format);
#endif
#ifdef FABLE_RETAIL_CSURFACE_GETPITCH
    // NF378 add-only opt-in (flattened layout; row 0x009F3390): Ego_r.pdb / FableWin.pdb ?GetPitch@CSurface@@QBEKXZ (public const, out of
    // line). Declaration only: no layout change.
    unsigned long GetPitch() const;                          // 0x009F3390
#endif
    void*              __vftable;                            // +0x00 vptr, or first dword of a flattened base subobject
    IDirect3DSurface9* PD3DSurface;                          // +0x04
    unsigned long      AllocationSource;                     // +0x08
    void*              PAllocatedMemory;                     // +0x0c
#ifdef FABLE_RETAIL_CSURFACE_HP7_DECLS   // HP8 (2026-11-29): add-only member declarations (both PDB sets), defined by no landed row
public:
    void Swizzle(class CSurfaceLockedRect &);   // 0x009F2E40 Ego_r.pdb / FableWin.pdb (the overload beside Swizzle(unsigned long) 0x009F4330)
public:
    void Unswizzle(class CSurfaceLockedRect &);   // 0x009F2E50 Ego_r.pdb / FableWin.pdb (the overload beside Unswizzle(unsigned long) 0x009F4360)
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(177, sizeof(CSurface) == 0x10);
FABLE_STATIC_ASSERT_AT(178, offsetof(CSurface, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(179, offsetof(CSurface, PD3DSurface) == 0x4);
FABLE_STATIC_ASSERT_AT(180, offsetof(CSurface, AllocationSource) == 0x8);
FABLE_STATIC_ASSERT_AT(181, offsetof(CSurface, PAllocatedMemory) == 0xc);

#endif // FABLE_ENGINE_CSURFACE_H

#endif
