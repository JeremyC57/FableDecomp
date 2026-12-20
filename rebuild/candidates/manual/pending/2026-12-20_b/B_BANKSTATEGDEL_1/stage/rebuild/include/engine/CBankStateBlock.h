#ifndef FABLE_ENGINE_CBANKSTATEBLOCK_H
#define FABLE_ENGINE_CBANKSTATEBLOCK_H
// New header (chunk 2018, row 0x00B2D330). RTTI .?AVCBankStateBlock@@ (no bases; vtable 0x0129C82C, slot 0 scalar deleting dtor
// 0x009FCCA0): the polymorphic root of the bank state blocks. Ego_r.pdb ??0CBankStateBlock@@QAE@XZ, ??1CBankStateBlock@@UAE@XZ,
// ?Reset@CBankStateBlock@@QAEXPBV1@@Z; the derived vtables (CGraphicBankStateBlock 0x0129C888) put GetDefault at slot 1, CreateCRC at
// slot 2 and the protected Set at slot 3 (rtti-vtables.tsv, manifest labels of 0x009FCEF0 / 0x00A00940 / 0x009FD020). No data members.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_MESHBANK_STATE_CALCCRC_PASS29
#include "engine/CCRC.h"
#endif
class CBankStateBlock {
public:
    CBankStateBlock() { }
#ifdef FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
    virtual ~CBankStateBlock() { }                                       // slot 0 (B1, B_BANKSTATEGDEL_1): the user-declared empty destructor,
                                                                         // inline in retail (no Ego_r ??1; every ??_G stores this vtable itself)
#else
    virtual ~CBankStateBlock();                                          // slot 0
#endif
    virtual void GetDefault(CBankStateBlock& block) = 0;                 // slot 1
    virtual unsigned long CreateCRC() = 0;                               // slot 2
    void Reset(const CBankStateBlock* block);                            // ?Reset@CBankStateBlock@@QAEXPBV1@@Z
protected:
#ifdef FABLE_RETAIL_MESHBANK_STATE_CALCCRC_PASS29
    unsigned long CalcCRC(void* data, unsigned long length) { return CCRC::Calc(0, data, length); }
#elif defined(FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE)
    // HP36 header-lane opt-in (RHP34-1 unit: rows 0x00A00940 / 0x00A00950): FableWin.pdb ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z (one PDB),
    // out of line at retail 0x00A00950 (thiscall, `ret 8`, the CCRC::Calc loop expanded); CGraphicBankStateBlock::CreateCRC 0x00A00940 calls it
    // with `this` left in ecx. Declaration only.
    unsigned long CalcCRC(void* data, unsigned long length);             // 0x00A00950
#endif
    virtual void Set(const CBankStateBlock* block) = 0;                  // slot 3
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CBankStateBlock) == 0x4);
#endif // FABLE_ENGINE_CBANKSTATEBLOCK_H
