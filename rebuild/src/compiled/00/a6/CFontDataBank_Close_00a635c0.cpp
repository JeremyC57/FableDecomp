// Leaf: ?Close@CFontDataBank@@UAEXXZ
// CFontDataBank::Close() -- the virtual close: release the bank's fonts, then the base bank's close.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A635C0, 16 bytes: push esi ; mov esi,ecx ; call 0x00A633A0 ; mov ecx,esi ; pop esi ;
//   jmp 0x009CE360 (the qualified base call, tail-called).
// Callees (kit P2_BF_3, 2026-12-18; were the free stand-ins h1 / h2(CFontDataBank*)): the private ?CloseFonts@CFontDataBank@@AAEXXZ
//   0x00A633A0 (Ego_r.pdb / FableWin.pdb; the landed row's self) and the virtual ?Close@CBankFile@@UAEXXZ 0x009CE360 (Ego_r.pdb /
//   FableWin.pdb; the landed row's self), called qualified so the call stays direct.
// Class model: the row's local CFontDataBank (engine/CFontDataBank.h is the flattened layout with no base), now derived from the
//   polymorphic shared engine/CBankFile.h (RTTI: CFontDataBank : CBankFile).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFile.h"

class CFontDataBank : public CBankFile {
public:
    virtual void Close();
private:
    void CloseFonts();                                      // 0x00A633A0
};

void CFontDataBank::Close()
{
    CloseFonts();
    CBankFile::Close();
}
// Flatten route (flatten_pilot v4, NF324): CFontDataBank_Close -> CFontDataBank::Close, the RTTI-placed PDB member; class model: the row's local class model.
