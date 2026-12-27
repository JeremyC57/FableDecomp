// CStaticFontBank::~CStaticFontBank() -- static font bank destructor: free every glyph bank's glyph array, release the font texture when the display manager is still up, then ~CFontBank (Name) and ~CBaseClassNonCopyable
// Leaf: ??1CStaticFontBank@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB7A70, 143 bytes, thiscall, tail jump to ~CBaseClassNonCopyable 0x0099A300.
// Identity (proven): the first store is vtable 0x0129EAD4 (rtti-vtables.tsv: CStaticFontBank, RTTI .?AVCStaticFontBank@@ :
//   CFontBank : CBaseClassNonCopyable : CBaseClass); the sole caller 0x00AB9993 is the scalar deleting destructor 0x00AB9990,
//   slot 0 of that vtable. Ego_r.pdb / FableWin.pdb ??1CStaticFontBank@@UAE@XZ; the catalog label is right. After the body,
//   CFontBank's vtable 0x0129AB38 is stored with CFontBank::Name's ~CCharString: ~CFontBank is an inline user dtor (as in the
//   chunk 665 ~CStreamingFontBank 0x009A1090).
// Callees: operator delete[] 0x00BFEB1C (each GlyphBank::Glyphs), GFGetSystemManager 0x009A4EC0 (?GFGetSystemManager@@YIPAVCSystemManager@@XZ,
//   three calls), CInitBaseClass::IsValid() const 0x0099A330 (`mov al,[ecx+4]`), CTexture::Uninitialise 0x009F9F70 (inline
//   ~CTexture), operator delete 0x00BFE9BC, ~CCharString 0x0099EAE0, ~CBaseClassNonCopyable 0x0099A300.
// Classes: engine/CStaticFontBank.h, CFontBank.h, CTexture.h and CSystemManager.h. ~CFontBank and ~CTexture stand in their classes and are expanded here.
// Shape: `if (Glyphs) { delete [] Glyphs; Glyphs = 0; }` for each bank; the texture is freed only while the system manager, its valid flag and the display manager are there.
// Unit: the deleting destructor 0x00AB9990 comes with the class table 0x0129EAD4; its row includes this file.
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CFONTBANK_DTOR_INLINE
#define FABLE_RETAIL_CSTATICFONTBANK
#define FABLE_RETAIL_CSTATICFONTBANK_CTOR
#include "engine/CSystemManager.h"
#include "engine/CTexture.h"
#include "engine/CStaticFontBank.h"
void __cdecl operator delete[](void* memory);                  // 0x00BFEB1C (MSVCR71 import thunk): the glyph arrays

CStaticFontBank::~CStaticFontBank()
{
    for (long i = 0; i < 1024; ++i) {
        if (GlyphBanks[i].Glyphs) {
            delete [] GlyphBanks[i].Glyphs;
            GlyphBanks[i].Glyphs = 0;
        }
    }
    if (GFGetSystemManager() && GFGetSystemManager()->IsValid() && GFGetSystemManager()->GetDisplayManager()) {
        delete PTexture;
        PTexture = 0;
    }
}
