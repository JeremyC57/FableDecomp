#ifndef FABLE_ENGINE_CSHADERBANKSTATEBLOCK_H
#define FABLE_ENGINE_CSHADERBANKSTATEBLOCK_H
// New header (HP37, F-HP36-1, row 0x00A62580). Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CShaderBankStateBlock = 0xc.
// Retail layout: only the opt-in class below (no generated model; the generator's RETAIL_MARK keeps it).
#include <stddef.h>
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CSHADERBANKSTATEBLOCK
// Retail opt-in (HP37, F-HP36-1, row 0x00A62580 CreateCRC): RTTI .?AVCShaderBankStateBlock@@ : CBankStateBlock, vtable 0x0129D630 (rtti-vtables.tsv: slot 0 ??_G
// 0x00A61F70, slot 1 GetDefault 0x00A61F20, slot 2 CreateCRC 0x00A62580, slot 3 Set 0x00A61F40); FableWin.pdb ?CreateCRC@CShaderBankStateBlock@@UAEKXZ (0x0336E880) / Ego_r.pdb
// (0x00BDFA60), ?GetDefault@CShaderBankStateBlock@@UAEXAAVCBankStateBlock@@@Z, ?Set@CShaderBankStateBlock@@MAEXPBVCBankStateBlock@@@Z (protected), ??1CShaderBankStateBlock@@UAE@XZ. Ego_r.pdb
// members: State (nested CStateBlock, 0x8 bytes, members not recovered: kept opaque) at +0x04; sizeof 0xc. Same layout as the
// generated model below.
#include "engine/CBankStateBlock.h"
class CShaderBankStateBlock : public CBankStateBlock {
public:
#ifndef FABLE_RETAIL_CSHADERBANKSTATEBLOCK_IMPLICIT_DTOR
    virtual ~CShaderBankStateBlock();
#else
    // B1 (B_BANKSTATEGDEL_1): no destructor declared, so VC7.1 makes the implicit one (FableWin.pdb flags ~CShaderBankStateBlock compgen=1);
    //   its ??_G then stores only the CBankStateBlock vtable, as retail's does. Needs FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR.
#endif
    virtual void GetDefault(CBankStateBlock& block);                     // slot 1  0x00A61F20
    virtual unsigned long CreateCRC();                                   // slot 2  0x00A62580
protected:
    virtual void Set(const CBankStateBlock* block);                      // slot 3  0x00A61F40
public:
    unsigned char State[0x8];                                        // +0x04 CStateBlock
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CShaderBankStateBlock) == 0xc);
#else
#pragma pack(push, 1)
class CShaderBankStateBlock {
public:
    void*         __vftable;                                 // +0x00 vptr
    unsigned char State[0x8];                                // +0x04 CStateBlock
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(33, sizeof(CShaderBankStateBlock) == 0xc);
#endif // FABLE_RETAIL_CSHADERBANKSTATEBLOCK

#endif // FABLE_ENGINE_CSHADERBANKSTATEBLOCK_H
