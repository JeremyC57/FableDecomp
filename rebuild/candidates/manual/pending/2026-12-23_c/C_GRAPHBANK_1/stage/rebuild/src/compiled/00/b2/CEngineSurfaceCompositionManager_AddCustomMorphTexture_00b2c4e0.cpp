// CEngineSurfaceCompositionManager::AddCustomMorphTexture(CTexture& texture, const CCharString& name) -- opens the bank of custom textures for update, adds an entry for the name when there is none, and writes the texture into it with sides that are powers of two within the limits
// Leaf: ?AddCustomMorphTexture@CEngineSurfaceCompositionManager@@QAEKAAVCTexture@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2C4E0, 1009 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBankFile::BeginUpdateEntries 0x009CE8D0, FindIndexBySymbol 0x009CCDC0, AddEntry 0x009CD620, EndUpdateEntries 0x009CEA70; CTexture::GetDimensions 0x009F9DB0,
//   GetPixelFormat 0x009F9D80, Initialise 0x009FA280, GetSurfaceLevel 0x009F9E00, GenerateMipmaps 0x009F9E60, Uninitialise 0x009F9F70; CSurface::CopyFromSurface 0x009F37E0,
//   Uninitialise 0x009F2E20; WriteTextureToBank 0x00B2BD80, CGraphicDataBank::SetTextureManager 0x009FD870.
// Class tables: 0x0129C888 (CGraphicBankStateBlock), 0x0129C82C (CBankStateBlock) and 0x0122F84C (CSurface).
// Inline: GFGetTopBit and GFGetNextPowerOfTwo are forced inline by switches of their header, as in 0x00B2D330 and 0x00A68370; Fable.exe expands both calls here.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_GETPTEXTUREMANAGER_INLINE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_ADDCUSTOMMORPHTEXTURE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_GETGRAPHICBANK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_CBANKFILE_EDITOR_ENTRY_UPDATE
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_GFGETNEXTPOWEROFTWO_FORCEINLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#define FABLE_RETAIL_CTEXTURE_EXTENTS_INLINE
#define FABLE_RETAIL_CTEXTURE_GENERATEMIPMAPS
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_COPYFROMSURFACE
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicBankStateBlock.h"
#include "engine/C2DExtentsI.h"
#include "engine/GFGetNextPowerOfTwo.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

unsigned long CEngineSurfaceCompositionManager::AddCustomMorphTexture(CTexture& texture, const CCharString& name)
{
    unsigned long create = 0;
    if (CustomTextureBankFile.Size == 0)
        create = 1;
    CustomTextureBankFile.Close();
    CustomTextureBankFile.OpenFileReadWrite(CustomTextureBankFileName, create, 0x1000);
    CustomTextureBankFile.BeginUpdateEntries();
    unsigned long index = CustomTextureBankFile.FindIndexBySymbol(name);
    if (index == 0) {
        CCountedPointer<CGraphicBankStateBlock> state(new CGraphicBankStateBlock);
        state->GetDefault(*state);
        CustomTextureBankFile.AddEntry(name, 0, "", state);
        index = CustomTextureBankFile.FindIndexBySymbol(name);
    }
    unsigned long width = GFGetNextPowerOfTwo(texture.GetDimensions(0).X);
    unsigned long height = GFGetNextPowerOfTwo(texture.GetDimensions(0).Y);
    if (width < MinRenderTargetSize)
        width = MinRenderTargetSize;
    else if (width > MaxCompositeTextureSize)
        width = MaxCompositeTextureSize;
    if (height < MinRenderTargetSize)
        height = MinRenderTargetSize;
    else if (height > MaxCompositeTextureSize)
        height = MaxCompositeTextureSize;
    bool alpha = texture.GetPixelFormat().GetNoABits() > 0;
    CPixelFormat format;
    if (alpha)
        format = CompressedAlphaPixelFormat;
    else
        format = CompressedOpaquePixelFormat;
    CTexture composite;
    C2DExtentsI size;
    size.X = width;
    size.Y = height;
    composite.Initialise(size, -1, format, 0, SURFACE_POOL_MANAGED, false, false);
    composite.GetSurfaceLevel(0).CopyFromSurface(0, texture.GetSurfaceLevel(0), 0, (unsigned long)-1);
    composite.GenerateMipmaps(5, 0);
    WriteTextureToBank(composite, CustomTextureBankFile, index, alpha);
    CustomTextureBankFile.EndUpdateEntries();
    CustomTextureBankFile.Close();
    CustomTextureBankFile.OpenFileReadOnly(CustomTextureBankFileName, 0x48);
    CustomTextureBankFile.SetTextureManager(NEngineInternal::GPResourceManager->GetGraphicBank((EGraphicBankNo)0)->GetPTextureManager());
    return index | 0x80000000;
}
