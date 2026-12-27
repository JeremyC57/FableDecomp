// CGraphicDataBank::CGraphicDataBank() -- empty lists, the default state block, no pixel formats and no blank textures; makes the texture manager of the bank
// Leaf: ??0CGraphicDataBank@@QAE@XZ
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FEA20, 337 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBankFileAsync::CBankFileAsync 0x009D5F80, CResourceBank::CResourceBank 0x009FC5F0, operator new 0x00BFEA1A, CTextureManager::CTextureManager 0x00A6A360,
//   CCountedPointer<CTextureManager>::Reset 0x00A002E0.
// Unit: with CloseGraphics 0x009FEB80, Close 0x009FECE0 and the destructor 0x009FEBC0. The compiler adds the deleting destructor 0x00A01800. The class tables are 0x0129C8CC and 0x0129C938 (CGraphicDataBank), 0x0129C888
//   (CGraphicBankStateBlock) and 0x0129C82C (CBankStateBlock).
// Compiled with /Gr: Fable.exe calls STLport's helpers in this file with arguments in ecx and edx (__destroy_aux); STLport gives these functions no calling convention.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#define FABLE_RETAIL_CGRAPHICDATABANK_STATEBLOCK
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CGRAPHICINFO_DTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTUREMANAGER_CLASS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CTextureManager.h"

// 0x009FEB80
void CGraphicDataBank::CloseGraphics()
{
    GraphicList.clear();
    GraphicFrameBuffer.clear();
    CBankFile::Close();
}

// 0x009FECE0
void CGraphicDataBank::Close()
{
    CloseGraphics();
    CBankFileAsync::Close();
}

// 0x009FEA20
CGraphicDataBank::CGraphicDataBank() : Initialised(false)
{
    TextureManager.Reset(new CTextureManager);
}

// 0x009FEBC0
CGraphicDataBank::~CGraphicDataBank()
{
    CloseGraphics();
}
