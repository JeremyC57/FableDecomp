// Leaf: ?Close@CStreamingFontDataBank@@UAEXXZ
// CStreamingFontDataBank::Close() -- the virtual close: unload the bank's fonts, then the base bank's close.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5F420, 16 bytes: push esi ; mov esi,ecx ; call 0x00A5F2F0 ; mov ecx,esi ; pop esi ;
//   jmp 0x009CE360 (the qualified base call, tail-called).
// Callees (kit P2_BF_3, 2026-12-18; were the free stand-ins h1 / h2(CStreamingFontDataBank*)): the private
//   ?CloseFonts@CStreamingFontDataBank@@AAEXXZ 0x00A5F2F0 (Ego_r.pdb / FableWin.pdb; the landed row's self) and the virtual
//   ?Close@CBankFile@@UAEXXZ 0x009CE360 (Ego_r.pdb / FableWin.pdb; the landed row's self), called qualified so the call stays direct.
// Class model: the row's local CStreamingFontDataBank (engine/CStreamingFontDataBank.h is the flattened layout with no base), now
//   derived from the polymorphic shared engine/CBankFile.h (RTTI: CStreamingFontDataBank : CBankFileAsync : CBankFile; the
//   intermediate CBankFileAsync does not take part in this body, retail binds CBankFile's Close directly).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFile.h"

class CStreamingFontDataBank : public CBankFile {
public:
    virtual void Close();
private:
    void CloseFonts();                                      // 0x00A5F2F0
};

void CStreamingFontDataBank::Close()
{
    CloseFonts();
    CBankFile::Close();
}
// Flatten route (flatten_pilot v4, NF324): CStreamingFontDataBank_Close -> CStreamingFontDataBank::Close, the RTTI-placed PDB member; class model: the row's local class model.
