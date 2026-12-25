// CExpressionSubDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CExpressionSubDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4B97.
// Name: slot 20 of the class table 0x0123C2E4; Ego_r.pdb 0x004F28EA, FableWin.pdb 0x01BAE65A.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPRESSIONSUBDEF
#define FABLE_RETAIL_CEXPRESSIONSUBDEF_ALLOC
#define FABLE_RETAIL_CEXPRESSIONSUBDEF_COPY_DECLS
#define FABLE_RETAIL_CEXPRESSIONSUBDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CEXPRESSIONSUBDEF_TRANSFER_DECL
#include "fable_string.h"
#include "engine/CExpressionSubDef.h"
#pragma optimize("s", on)

unsigned long CExpressionSubDef::GetSizeofClass()
{
    return sizeof(CExpressionSubDef);
}
