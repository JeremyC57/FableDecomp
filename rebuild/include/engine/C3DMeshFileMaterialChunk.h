// Contract default (HP8 header health, 2026-11-29): the branch FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK needs FABLE_RETAIL_CCHUNKEDFILECHUNK + FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK; its
// 4 landed includers supply them first (no includer's preprocessed text changes), so the header compiles alone
// (gen_port probe rows 0x00AC0FC0).
#if defined(FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK)
#ifndef FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#endif
#ifndef FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#endif
#endif
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#ifndef FABLE_ENGINE_C3DMESHFILEMATERIALCHUNK_H
#define FABLE_ENGINE_C3DMESHFILEMATERIALCHUNK_H
// Retail opt-in (chunk 851, row 0x00A9BBE0 C3DMeshFileLoader::C3DMeshFileLoader): the polymorphic retail class, RTTI
// .?AVC3DMeshFileMaterialChunk@@ : CChunkedFileSuperChunk (ghidra_out/rtti_bases.tsv); members Ego_r.pdb (struct_layouts_egor.tsv), retail sizeof 0x50
// (12-byte STLport vectors). Default constructor out of line (0x00AC0AB0); no user destructor (the implicit one runs the member destructors and the base's out-of-line one, as retail tears the temporaries down).
// Codex pass 12 (verified_pending/00a9bbe0) class model, rebased onto our CChunkedFileChunk / CChunkedFileSuperChunk retail branches. Needs FABLE_RETAIL_CCHUNKEDFILECHUNK / FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK.
#include "rebuild_abi.h"
#include "engine/CChunkedFileSuperChunk.h"
#include "engine/CRGBColour.h"
#include "fable_string.h"
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#include "engine/CCountedPointer.h"
class C3DMeshFileMapChunk;
class C3DMeshFileMaterialExtChunk;
#endif
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_CREATEMAP
#include "engine/CCountedPointer.h"
class C3DMeshFileMapChunk;
enum EMaterialMapType;
#endif
class C3DMeshFileMaterialChunk : public CChunkedFileSuperChunk {
public:
    C3DMeshFileMaterialChunk();
    virtual const CCharString GetChunkDescription() const;
    virtual const CCharString GetChunkInfo() const;
    virtual void ReadFromFile(CDataInputStream&,unsigned long,CChunkedFileLoader&);
    virtual void WriteToFile(CDataOutputStream&,CChunkedFileSaver&) const;
    virtual CChunkedFileChunk* CreateNewInstance() const;
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_CREATEMAP
    // NF192 opt-in (2026-11-20, q4362, row 0x00AC0C00): Ego_r.pdb 0x00C3D760 / FableWin.pdb 0x0347C780
    // ?CreateMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z.
    CCountedPointer<C3DMeshFileMapChunk> CreateMap(EMaterialMapType);   // 0x00AC0C00
#endif
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_GETMAP
    // Opt-in (row 0x00AC1160): the const lookup by map type, out of line in retail. Needs FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS. Declaration only.
    CCountedPointer<const C3DMeshFileMapChunk> GetMap(enum EMaterialMapType) const;   // 0x00AC1160
#endif
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
    // Opt-in (row 0x00AC53F0): Ego_r.pdb / FableWin.pdb public members; the getters are inline, the finders out of line.
    long GetMaterialIndex() const { return MaterialIndex; }            // ?GetMaterialIndex@C3DMeshFileMaterialChunk@@QBEJXZ
    const CCharString GetName() const { return Name; }                 // ?GetName@C3DMeshFileMaterialChunk@@QBE?BVCCharString@@XZ
    bool GetTwoSided() const { return TwoSided; }                      // ?GetTwoSided@C3DMeshFileMaterialChunk@@QBE_NXZ
    bool HasExtendedProperties() const;                                // 0x00ABFCD0
    CCountedPointer<const C3DMeshFileMaterialExtChunk> GetExtendedProperties() const;   // 0x00AC0B70
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP_BODY
    // Nested opt-in (row 0x00AC1160 GetMap; home rows 0x00AC0E50 / 0x00AC0EE0): the two finders' bodies visible to the caller, kept out of
    // line. Needs C3DMeshFileMapChunk.h (FABLE_RETAIL_C3DMESHFILEMAPCHUNK_STATICCHUNKTYPE) first and FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST.
    #pragma auto_inline(off)
    __declspec(noinline) CCountedPointer<const C3DMeshFileMapChunk> FindFirstMap() const
    {
        CCountedPointer<const C3DMeshFileMapChunk> chunk;
        chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileMapChunk::GetStaticChunkType()));
        return chunk;
    }
    __declspec(noinline) CCountedPointer<const C3DMeshFileMapChunk> FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous) const
    {
        CCountedPointer<const C3DMeshFileMapChunk> chunk;
        chunk.SetStaticCast(FindNextSubChunkOfType(previous));
        return chunk;
    }
    #pragma auto_inline(on)
#else
    CCountedPointer<const C3DMeshFileMapChunk> FindFirstMap() const;   // 0x00AC0E50
    CCountedPointer<const C3DMeshFileMapChunk> FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>&) const;   // 0x00AC0EE0
#endif
#endif
private:
    long MaterialIndex;
    bool TwoSided;
    CRGBColour Ambient;
    CRGBColour Diffuse;
    CRGBColour Specular;
    float Shiny;
    float ShinyStrength;
    float Transparency;
    CCharString Name;
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_HASEXTENDEDPROPERTIES_DECL
    // Retail opt-in (row 0x00ABFCD0): declaration of 0x00ABFCD0 only, under its decided name and types; off by default, no layout change.
public:
    bool HasExtendedProperties() const;   // 0x00ABFCD0
#endif
};
FABLE_STATIC_ASSERT_AT(46, sizeof(C3DMeshFileMaterialChunk) == 0x50);
#endif // FABLE_ENGINE_C3DMESHFILEMATERIALCHUNK_H
#else
#ifndef FABLE_ENGINE_C3DMESHFILEMATERIALCHUNK_H
#define FABLE_ENGINE_C3DMESHFILEMATERIALCHUNK_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof C3DMeshFileMaterialChunk = 0x58.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof C3DMeshFileMaterialChunk = 0x50.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCharStringData;

#pragma pack(push, 1)
class C3DMeshFileMaterialChunk {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned char    _pad_0x0c[0x4];                         // +0x0c
    unsigned char    _pad_0x10[0x18];                        // +0x10
    unsigned char    _pad_0x28[0x4];                         // +0x28
    long             MaterialIndex;                          // +0x2c
    bool             TwoSided;                               // +0x30
    unsigned char    _pad_0x31[0x3];                         // +0x31
    unsigned char    Ambient[0x4];                           // +0x34 CRGBColour
    unsigned char    Diffuse[0x4];                           // +0x38 CRGBColour
    unsigned char    Specular[0x4];                          // +0x3c CRGBColour
    float            Shiny;                                  // +0x40
    float            ShinyStrength;                          // +0x44
    float            Transparency;                           // +0x48
    CCharStringData* Name_PStringData;                       // +0x4c CCharString::PStringData
#ifdef FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_HASEXTENDEDPROPERTIES_DECL
    // Retail opt-in (row 0x00ABFCD0): declaration of 0x00ABFCD0 only, under its decided name and types; off by default, no layout change.
public:
    bool HasExtendedProperties() const;   // 0x00ABFCD0
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(84, sizeof(C3DMeshFileMaterialChunk) == 0x50);
FABLE_STATIC_ASSERT_AT(85, offsetof(C3DMeshFileMaterialChunk, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(86, offsetof(C3DMeshFileMaterialChunk, MaterialIndex) == 0x2c);
FABLE_STATIC_ASSERT_AT(87, offsetof(C3DMeshFileMaterialChunk, TwoSided) == 0x30);
FABLE_STATIC_ASSERT_AT(88, offsetof(C3DMeshFileMaterialChunk, Ambient) == 0x34);
FABLE_STATIC_ASSERT_AT(89, offsetof(C3DMeshFileMaterialChunk, Diffuse) == 0x38);
FABLE_STATIC_ASSERT_AT(90, offsetof(C3DMeshFileMaterialChunk, Specular) == 0x3c);
FABLE_STATIC_ASSERT_AT(91, offsetof(C3DMeshFileMaterialChunk, Shiny) == 0x40);
FABLE_STATIC_ASSERT_AT(92, offsetof(C3DMeshFileMaterialChunk, ShinyStrength) == 0x44);
FABLE_STATIC_ASSERT_AT(93, offsetof(C3DMeshFileMaterialChunk, Transparency) == 0x48);
FABLE_STATIC_ASSERT_AT(94, offsetof(C3DMeshFileMaterialChunk, Name_PStringData) == 0x4c);

#endif // FABLE_ENGINE_C3DMESHFILEMATERIALCHUNK_H
#endif // FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
