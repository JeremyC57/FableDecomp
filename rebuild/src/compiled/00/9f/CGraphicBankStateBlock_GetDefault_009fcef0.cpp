// CGraphicBankStateBlock::GetDefault(CBankStateBlock&) -- fill a graphic bank state block with the default formats and limits
// Leaf: ?GetDefault@CGraphicBankStateBlock@@UAEXAAVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FCEF0; vftable 0x0129C888 slot 1 (retail RTTI .?AVCGraphicBankStateBlock@@). PDB 0x00B56490 (Ego_r).
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; CPixelFormat::Initialise(long,long,long,long,bool) is 0x009E3790.
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?GetDefault@CGraphicBankStateBlock@@UAEXAAVCBankStateBlock@@@Z (Ego_r + FableWin
//   name sets), the slot-1 virtual of engine/CGraphicBankStateBlock.h under FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK, whose nested CStateBlock /
//   CPixelFormats carry the Ego_r.pdb member names. Was the row-local subclass CGraphicBankStateBlockMethods (self
//   ?GetDefault@CGraphicBankStateBlockMethods@@QAEXAAVCBankStateBlock@@@Z) over local GraphicState / PixelFormats / CPixelFormat models.
//   The block is the caller's state block of this class: the body clears its State and writes the defaults (the store order is retail's).
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#include "engine/CGraphicBankStateBlock.h"
#include <string.h>

void CGraphicBankStateBlock::GetDefault(CBankStateBlock& block)
{
    CGraphicBankStateBlock& b = static_cast<CGraphicBankStateBlock&>(block);
    memset(&b.State, 0, sizeof(b.State));
    b.State.BankFormats.NonAlphaPixelFormat.Initialise(8, 8, 8, 8, false);
    b.State.BankFormats.AlphaPixelFormat.Initialise(8, 8, 8, 8, false);
    b.State.BankFormats.InterpolatedAlphaPixelFormat.Initialise(8, 8, 8, 8, false);
    b.State.BankFormats.BooleanAlphaPixelFormat.Initialise(8, 8, 8, 8, false);
    b.State.BankFormats.BumpMapPixelFormat.Initialise(8, 8, 8, 8, false);
    b.State.BankFormats.BumpMapAlphaPixelFormat.Initialise(8, 8, 8, 8, false);
    b.State.BankFormats.SignedPixelFormat.Initialise(D3DFMT_V8U8);
    b.State.CompressedBankFormats.NonAlphaPixelFormat.Initialise(D3DFMT_DXT1);
    b.State.CompressedBankFormats.AlphaPixelFormat.Initialise(D3DFMT_DXT3);
    b.State.CompressedBankFormats.InterpolatedAlphaPixelFormat.Initialise(D3DFMT_DXT5);
    b.State.CompressedBankFormats.BooleanAlphaPixelFormat.Initialise(D3DFMT_DXT1);
    b.State.CompressedBankFormats.BumpMapPixelFormat.Initialise(D3DFMT_DXT1);
    b.State.CompressedBankFormats.BumpMapAlphaPixelFormat.Initialise(D3DFMT_DXT3);
    b.State.CompressedBankFormats.SignedPixelFormat.Initialise(D3DFMT_V8U8);
    b.State.CompressionType = 4;
    b.State.CompressionQuality = 75;
    b.State.MinTextureWidth = 32;
    b.State.MinTextureHeight = 32;
    b.State.MaxTextureWidth = 1024;
    b.State.MaxTextureHeight = 1024;
    b.State.ResourceSelectionIndex = -1;
    b.State.BumpmapFactor = -1;
    b.State.ResourceIsSprite = false;
    b.State.ResourceIsMultiFile = false;
    b.State.ResourceIsBumpMapWithAlpha = false;
    b.State.EnableSizeReduction = false;
    b.State.EnableSurfaceSection = false;
    b.State.EnableSignedFormats = false;
    b.State.EnableDXT1Format = true;
    b.State.EnableCompression = true;
}
