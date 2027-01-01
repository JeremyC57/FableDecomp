// CStreamingFontBank::~CStreamingFontBank() -- streaming font bank destructor: unregister the bank from its font slot, drop its entries from the global glyph cache, free the glyph-bank memory, the bank cache and the texture, then ~CFontBank (Name) and ~CBaseClassNonCopyable
// Leaf: ??1CStreamingFontBank@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A1090, 170 bytes, tail jump to ~CBaseClassNonCopyable 0x0099A300.
// Identity (proven): sole caller 0x009A4E40, slot 0 (scalar deleting dtor) of vtable 0x0129AB54, RTTI `.?AVCStreamingFontBank@@`
//   (CStreamingFontBank : CFontBank : CBaseClassNonCopyable : CBaseClass); the body stores that vtable first (user dtor) and,
//   after the body, CFontBank's vtable 0x0129AB38 (??_7CFontBank@@6B@ in the bindings) with CFontBank::Name's ~CCharString:
//   ~CFontBank is a user-written inline dtor. Ego_r.pdb / FableWin.pdb ??1CStreamingFontBank@@UAE@XZ, ??1CFontBank@@UAE@XZ.
//   The manifest label (CTextureScreen_dtor) is propagated and wrong.
// Members: Ego_r.pdb CStreamingFontBank (0x3034; retail uses the same offsets: glyphBankCache +0x14, GlyphBankMemory +0x28,
//   fontIndex +0x302c, PTexture +0x3030) over CFontBank {FontHeight +0x04, Name +0x08, PManager +0x0c}.
// Callees: operator delete[] 0x00BFEB1C (GlyphBankMemory), operator delete 0x00BFE9BC (glyphBankCache; PTexture after
//   CTexture's inline dtor = Uninitialise 0x009F9F70, ?Uninitialise@CTexture@@QAEXXZ in both PDBs), ~CCharString 0x0099EAE0,
//   ~CBaseClassNonCopyable 0x0099A300.
// Globals: 0x013BDA50 = streamingFontBankList (Anniversary publics, anonymous namespace; FAM13), the 8 font-slot bank pointers indexed by fontIndex,
//   0x013BDA70 = the 256 x 8 table of 16-byte glyph-cache entries whose first ushort carries the owning font slot in its low
//   4 bits (cleared together with the second ushort): CStreamingGlyphLookup of the PDBs (font:4, cachePos:12, ch), as in GlyphLookup 0x009A1140.
// Shape: the cache walk is one entry pointer advanced inside two counted loops (256, 8): an indexed [i][j] form is folded into
//   a single 0x8000-byte loop and keeps fontIndex in a register (probe 1); the pointer form reloads fontIndex after the
//   ushort stores (they may alias) as retail does. `entry->ch = 0` precedes `entry->font = 0` (retail store order).
//   `delete PTexture; PTexture = 0;` (the zero store sits after the null-tested delete).
// Layout: the shared engine/CStreamingFontBank.h, CFontBank.h and CTexture.h. The empty ~CFontBank stands in the class
//   (FABLE_RETAIL_CFONTBANK_DTOR_INLINE); this unit also emits it as 0x009A0B00, whose row includes this file.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CFONTBANK_DTOR_INLINE
#define FABLE_RETAIL_CSTREAMINGFONTBANK
#define FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR
#include "engine/CStreamingFontBank.h"
#include "engine/CStreamingGlyphLookup.h"
#include "engine/CTexture.h"
void __cdecl operator delete(void* block);       // 0x00BFE9BC
void __cdecl operator delete[](void* block);     // 0x00BFEB1C
namespace { extern CStreamingFontBank* streamingFontBankList[8]; }   // 0x013BDA50 (FAM13) Anniversary publics ?streamingFontBankList@?A0x..@@3PAPAVCStreamingFontBank@@A
                                                                      // (the only CStreamingFontBank* array global, anonymous namespace of the font-bank TU)
namespace { extern CStreamingGlyphLookup glyphLookup[256][8]; }       // 0x013BDA70: Ego_d.pdb public ?glyphLookup@?A0x..@@3PAY07UCStreamingGlyphLookup@@A, file static in Ego_r.pdb and FableWin.pdb
CStreamingFontBank::~CStreamingFontBank()
{
    if (streamingFontBankList[fontIndex] == this)
        streamingFontBankList[fontIndex] = 0;
    CStreamingGlyphLookup* entry = &glyphLookup[0][0];
    for (long i = 0; i < 256; ++i) {
        for (long j = 0; j < 8; ++j, ++entry) {
            if (entry->font == fontIndex) {
                entry->ch = 0;
                entry->font = 0;
            }
        }
    }
    delete [] GlyphBankMemory;
    delete glyphBankCache;
    delete PTexture;
    PTexture = 0;
}