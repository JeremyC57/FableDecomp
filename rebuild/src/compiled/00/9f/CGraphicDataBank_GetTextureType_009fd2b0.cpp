// CGraphicDataBank::GetTextureType(const CGraphicHeader& header, bool param) -- pick the ETextureType for a graphic from its pixel format (signed / compressed) and its transparency type
// Leaf: ?GetTextureType@CGraphicDataBank@@ABE?AW4ETextureType@1@ABVCGraphicHeader@1@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FD2B0, 212 bytes incl. the 4-entry jump table, `ret 8`. Called from 0x009FD76D.
//   Real signature (FableWin.pdb): `CGraphicDataBank::ETextureType CGraphicDataBank::GetTextureType(const CGraphicHeader&, bool) const`.
// Callees: CPixelFormat::IsCompressed 0x009E3940, CPixelFormat::IsSigned 0x009E3970.
// Shape: the Ego_r build of this function (ghidra_out/decomp_localisation.c) keeps four result variables; retail has
//   five: a separate default (transparency 0 or > 4) result, 10/8/4/6/0, beside the case-4 one. All five stay in
//   registers (case 1 edx, 2 esi, 3 edi, 4 eax, default ecx) and the switch on the zero-extended TransparencyType
//   (`movzx ebp` -- a `long` local; an `unsigned char` local is spilled to the frame) returns the chosen one.
//   `!IsCompressed()` gives the `neg ; sbb ; inc` bool. Each branch assigns the default result FIRST in the source:
//   with the case-1 result first VC7.1 swaps their registers (ecx/edx) everywhere, although it still emits the
//   case-1 constant first.
// The nested types and their enumerators come from engine/CGraphicDataBank.h.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_ISCOMPRESSED_DECL
#define FABLE_RETAIL_CPIXELFORMAT_ISSIGNED_DECL
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
#include "engine/CGraphicInfo.h"

CGraphicDataBank::ETextureType CGraphicDataBank::GetTextureType(const CGraphicHeader& header, bool param) const
{
    long transparency = header.TransparencyType;
    bool uncompressed = !header.PixelFormat.IsCompressed();
    ETextureType type1, type2, type3, type4, type0;
    if (header.PixelFormat.IsSigned()) {
        type0 = TEXTURE_TYPE_SIGNED;
        type1 = TEXTURE_TYPE_SIGNED;
        type2 = TEXTURE_TYPE_SIGNED;
        type4 = TEXTURE_TYPE_SIGNED;
        type3 = TEXTURE_TYPE_SIGNED;
    } else if (param) {
        if (uncompressed) {
            type0 = TEXTURE_TYPE_UNCOMPRESSED_BUMP;
            type1 = TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA;
            type2 = TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA;
            type4 = TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA;
            type3 = TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA;
        } else {
            type0 = TEXTURE_TYPE_BUMP;
            type1 = TEXTURE_TYPE_BUMP_ALPHA;
            type2 = TEXTURE_TYPE_BUMP_ALPHA;
            type4 = TEXTURE_TYPE_BUMP_ALPHA;
            type3 = TEXTURE_TYPE_BUMP_ALPHA;
        }
    } else if (uncompressed) {
        type0 = TEXTURE_TYPE_UNCOMPRESSED_OPAQUE;
        type1 = TEXTURE_TYPE_UNCOMPRESSED_ALPHA;
        type2 = TEXTURE_TYPE_UNCOMPRESSED_ALPHA;
        type4 = TEXTURE_TYPE_UNCOMPRESSED_ALPHA;
        type3 = TEXTURE_TYPE_UNCOMPRESSED_ALPHA;
    } else {
        type0 = TEXTURE_TYPE_OPAQUE;
        type1 = TEXTURE_TYPE_ALPHA;
        type2 = TEXTURE_TYPE_BOOLEAN_ALPHA;
        type4 = TEXTURE_TYPE_ALPHA;
        type3 = TEXTURE_TYPE_INTERPOLATED_ALPHA;
    }
    switch (transparency) {
    case 1: return type1;
    case 2: return type2;
    case 3: return type3;
    case 4: return type4;
    default: return type0;
    }
}
