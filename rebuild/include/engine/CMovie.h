#ifdef FABLE_RETAIL_CMOVIE
#ifndef FABLE_ENGINE_CMOVIE_H
#define FABLE_ENGINE_CMOVIE_H
// Retail opt-in (chunk 735, rows 0x005729D8 / 0x00573792 / 0x00570332 / 0x00571280 CTCInventoryExperience): the PDB class
// NUISystem::CMovie (RTTI .?AVCMovie@NUISystem@@, single base NUISystem::CChangingStateComponent at +0, rtti_bases.tsv),
// sizeof 0x198 (the generated retail layout below; members opaque). Its two new virtuals in Ego_r.pdb order:
// ?SetMovie@CMovie@NUISystem@@UAEXAAVCWideString@@@Z slot 142 (+0x238, the rows' call with the movie name) and
// ?IsPlaying@CMovie@NUISystem@@UAE_NXZ slot 143 (retail vtable 0x0124881C: slot 142 = 0x00548510, 143 = 0x00548520, the
// table ends there; same order as Ego_r 0x005C20E0 / 0x005C20F0).
#include "engine/NUISystem_CChangingStateComponent.h"
#ifdef FABLE_RETAIL_CMOVIE_MEMBERS
#include "engine/CEnginePrimitiveHandle.h"
class CIEngine;
#ifdef FABLE_RETAIL_CMOVIE_FREETEXTURES
#include "engine/CIEngine.h"                                         // with FABLE_RETAIL_CIENGINE: the virtual list
#endif
class CXMVPlaybackInfo {                                             // Ego_r.pdb CXMVPlaybackInfo (24 bytes); only its out-of-line ctor
public:
    CXMVPlaybackInfo();                                              // 0x009BC7D0 ??0CXMVPlaybackInfo@@QAE@XZ
    unsigned char _body[0x18];
};
#endif
namespace NUISystem {
class CMovie : public CChangingStateComponent {
public:
    virtual void SetMovie(CWideString&);                             // slot 142
    virtual bool IsPlaying();                                        // slot 143
#ifdef FABLE_RETAIL_CMOVIE_MEMBERS
    // Nested opt-in (chunk 765, rows 0x00548510 SetMovie and the adjustor thunks 0x00548530 / 0x00548540): the Ego_r.pdb members
    // (struct_layouts_egor.tsv, 456 bytes) 0x30 lower in retail, as the constructor 0x005482D0 builds them: Playing +0x15C (cleared),
    // Handle +0x160 (CBaseClass ctor + vptr 0x0122F598, PEngineObject cleared), Width +0x168, Height +0x16C, PositionIsCenter +0x170,
    // Movie +0x174 (??0CWideString@@QAE@XZ 0x0099AED0; SetMovie assigns it), Playback +0x178 (??0CXMVPlaybackInfo@@QAE@XZ 0x009BC7D0,
    // 24 bytes), Angle +0x190, AttempToPlay +0x194 (cleared); then the static engine ?PEngine@CMovie@NUISystem@@2PAVCIEngine@@A
    // 0x013B8AB8 and GetDataFromDef 0x00547C10. Name set: ??0CMovie@NUISystem@@QAE@AAVCIEngine@@J@Z, ??0..QAE@ABV01@@Z, ??1..UAE@XZ.
    CMovie(CIEngine& engine, long def);                              // 0x005482D0
    CMovie(const CMovie&);                                           // 0x00548350
    virtual ~CMovie();                                               // 0x005483C0
    void GetDataFromDef();                                           // 0x00547C10
    static CIEngine* PEngine;                                        // 0x013B8AB8
protected:
    bool Playing;                                                    // +0x15c
    CEnginePrimitiveHandle Handle;                                   // +0x160
    unsigned long Width;                                             // +0x168
    unsigned long Height;                                            // +0x16c
    bool PositionIsCenter;                                           // +0x170
    CWideString Movie;                                               // +0x174
    CXMVPlaybackInfo Playback;                                       // +0x178
    float Angle;                                                     // +0x190
    bool AttempToPlay;                                               // +0x194
#ifdef FABLE_RETAIL_CMOVIE_FREETEXTURES
    // Nested opt-in (kit C_UITABLES_3, row 0x005483C0 ~CMovie): the protected ?FreeTextures@CMovie@NUISystem@@IAEXXZ (Ego_r.pdb / FableWin.pdb; own
    // body 0x00547B90), which Fable.exe expands in the destructor, and the two statics it and the destructor use. No layout change.
public:
    static CMovie* PlayingMovie;                                     // 0x013B8AB4
    static CTexture* MovieTexture;                                   // 0x013B8AC0
protected:
    void FreeTextures()
    {
        if (MovieTexture) {
            PEngine->FreeTextureFromEngineResourcePools(MovieTexture);
            MovieTexture = 0;
        }
    }
#endif
#else
    unsigned char _pad_0x15c[0x198 - 0x15c];                         // +0x15c CMovie members (generated layout below)
#endif
#ifdef FABLE_RETAIL_CMOVIE_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_NUIFWD; F1-H1, override of an existing NUISystem::CChangingStateComponent slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?Initialise@CMovie@NUISystem@@UAEXXZ: vtable slot 43 = 0x00547BD0, a jmp to the base body.
public:
    virtual void Initialise();                                          // 43 0x00547BD0
#endif
#ifdef FABLE_RETAIL_CMOVIE_OVERRIDES
    // Opt-in (row 0x005482D0, which emits the class table 0x0124881C): the class's other overrides of base slots, Ego_r.pdb and FableWin.pdb. Declarations only,
    // no new slot, no layout change. Use together with FABLE_RETAIL_CMOVIE_FORWARDS (slot 43).
public:
    virtual void Update(float);                                         // 1 0x00547E40
    virtual void Draw(CIEngine&, CEnginePrimitiveHandle*, long, long*, CComponent*);   // 2 0x00547F60
    virtual C2DVector GetSize() const;                                  // 23 0x00547BE0
    virtual void ChangeState(unsigned long);                            // 48 0x00547C90
    virtual C2DVector GetDynamicSize() const;                           // 111 0x005484F0
#endif
};
}
FABLE_STATIC_ASSERT_AT(58, sizeof(NUISystem::CMovie) == 0x198);
#endif
#else
#ifndef FABLE_ENGINE_CMOVIE_H
#define FABLE_ENGINE_CMOVIE_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CMovie = 0x1c8.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CMovie = 0x198.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CTexture;
class CWideStringData;
struct XMVDecoder;

#pragma pack(push, 1)
struct CMovie {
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
    unsigned char    _pad_0x134[0x4];                        // +0x134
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
    bool             Playing;                                // +0x15c
    unsigned char    _pad_0x15d[0x3];                        // +0x15d
    unsigned char    Handle[0x8];                            // +0x160 CEnginePrimitiveHandle
    unsigned long    Width;                                  // +0x168
    unsigned long    Height;                                 // +0x16c
    bool             PositionIsCenter;                       // +0x170
    unsigned char    _pad_0x171[0x3];                        // +0x171
    CWideStringData* Movie_PStringData;                      // +0x174 CWideString::PStringData
    unsigned char    Playback[0x18];                         // +0x178 CXMVPlaybackInfo
    float            Angle;                                  // +0x190
    bool             AttempToPlay;                           // +0x194
    unsigned char    _pad_0x195[0x3];                        // +0x195
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(168, sizeof(CMovie) == 0x198);
FABLE_STATIC_ASSERT_AT(169, offsetof(CMovie, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(170, offsetof(CMovie, Playing) == 0x15c);
FABLE_STATIC_ASSERT_AT(171, offsetof(CMovie, Handle) == 0x160);
FABLE_STATIC_ASSERT_AT(172, offsetof(CMovie, Width) == 0x168);
FABLE_STATIC_ASSERT_AT(173, offsetof(CMovie, Height) == 0x16c);
FABLE_STATIC_ASSERT_AT(174, offsetof(CMovie, PositionIsCenter) == 0x170);
FABLE_STATIC_ASSERT_AT(175, offsetof(CMovie, Movie_PStringData) == 0x174);
FABLE_STATIC_ASSERT_AT(176, offsetof(CMovie, Playback) == 0x178);
FABLE_STATIC_ASSERT_AT(177, offsetof(CMovie, Angle) == 0x190);
FABLE_STATIC_ASSERT_AT(178, offsetof(CMovie, AttempToPlay) == 0x194);

#endif // FABLE_ENGINE_CMOVIE_H
#endif
