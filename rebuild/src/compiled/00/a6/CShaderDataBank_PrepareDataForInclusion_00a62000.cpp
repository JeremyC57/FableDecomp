// CShaderDataBank::PrepareDataForInclusion(..) -- does nothing; the state block that is passed by value is released
// Leaf: ?PrepareDataForInclusion@CShaderDataBank@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62000, 42 bytes; slot 16 of the class table 0x0129D644.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: the delete function of the counted pointer, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_CSHADERDATABANK_CTOR
#define FABLE_RETAIL_VT_CSHADERDATABANK
#include "fable_string.h"
#include "engine/CShaderDataBank.h"

void CShaderDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&)
{
}
