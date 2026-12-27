// CGraphicDataBank::NotifyBankSize(unsigned long count, const CArray<CBankFileDataTypeCount>&) -- makes room for count graphics
// Leaf: ?NotifyBankSize@CGraphicDataBank@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FF8B0, 19 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Slot 10 of the class table 0x0129C8CC.
// Callee: std::vector<CGraphicInfo>::resize 0x00A01820 on GraphicList (+0x1E0).
// Compiled with /Gr: Fable.exe calls STLport's helpers in this file with arguments in ecx and edx; STLport gives these functions no calling convention.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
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
#define FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
#define FABLE_RETAIL_CGRAPHICINFO_DEFAULT_CTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTUREMANAGER_CLASS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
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
void CGraphicDataBank::NotifyBankSize(unsigned long count, const CArray<CBankFileDataTypeCount>&)
{
    GraphicList.resize(count);
}
