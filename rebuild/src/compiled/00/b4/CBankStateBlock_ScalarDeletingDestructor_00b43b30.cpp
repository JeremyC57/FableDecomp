// Leaf: ??_GCStaticMapBankStateBlock@@UAEPAXI@Z
// CStaticMapBankStateBlock::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CStaticMapBankStateBlock and the inline
//   empty ~CBankStateBlock leave only the CBankStateBlock vtable store (0x0129C82C), then operator delete when bit 0 of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B43B30, 31 bytes.
// Identity (B1, B_BANKSTATEGDEL_1): slot 0 of the CStaticMapBankStateBlock vftable 0x012A1F3C (RTTI .?AVCStaticMapBankStateBlock@@ : CBankStateBlock,
//   rebuild/manifest/rtti-vtables-full.tsv; the body fills only that slot). Was ??_GCBankStateBlock@@UAEPAXI@Z, the base class's deleting destructor
//   (its own address is 0x009FCCA0, vtable 0x0129C82C slot 0), a landed name six rows shared (group-1 collision). The class name is the RTTI type descriptor's.
// Name: FableWin.pdb ??_G 0x02D60150 + Ego_d ??_E (egod_carved_names.tsv); VC7.1 emits the body as ??_G with ??_E a weak alias (no array new in the unit), so the leaf is the defined ??_G.
// Destructors: FableWin.pdb flags ~CStaticMapBankStateBlock compiler-generated (compgen=1) and ~CBankStateBlock user-declared (compgen=0); Ego_r.pdb has
//   no out-of-line ??1 of either, and retail's body stores no CStaticMapBankStateBlock vtable, so the derived destructor is implicit and the base's is inline and empty.
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTATICMAPBANKSTATEBLOCK_CLASS
#define FABLE_RETAIL_CSTATICMAPBANKSTATEBLOCK_IMPLICIT_DTOR
#include "engine/CBankStateBlock.h"
#include "engine/CStaticMapBankStateBlock.h"

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that constructs it; this helper is that construction, nothing more
//   (file-local, the LF5_MAKEONE_1 form).
namespace {
void* MakeOne()
{
    return new CStaticMapBankStateBlock;
}
}
