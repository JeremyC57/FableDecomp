// Leaf: ?Close@CShaderDataBank@@UAEXXZ
// CShaderDataBank::Close() -- the virtual close: delete the bank's shader entries, then the base bank's close.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A62110, 16 bytes: push esi ; mov esi,ecx ; call 0x00A62050 ; mov ecx,esi ; pop esi ;
//   jmp 0x009CE360 (the qualified base call, tail-called).
// Self (kit P2_BF_3, 2026-12-18): Ego_r.pdb / FableWin.pdb ?Close@CShaderDataBank@@UAEXXZ (virtual), the CShaderDataBank override
//   of the CBankFile Close slot (RTTI vtable 0x0129D644); was the free stand-in ?CShaderDataBank_Close@@YIXPAVCShaderDataBank@@@Z,
//   the shape of its landed siblings CStreamingFontDataBank::Close 0x00A5F420 / CFontDataBank::Close 0x00A635C0 (NF324).
// Callees (were the free stand-ins h1 / h2(CShaderDataBank*)): the private ?CloseShaders@CShaderDataBank@@AAEXXZ 0x00A62050
//   (Ego_r.pdb / FableWin.pdb; the landed row's self) and the virtual ?Close@CBankFile@@UAEXXZ 0x009CE360 (the landed row's self),
//   called qualified so the call stays direct.
// Class model: the row's local CShaderDataBank, derived from the polymorphic shared engine/CBankFile.h (RTTI: CShaderDataBank :
//   CBankFile, as engine/CShaderDataBank.h's CTOR opt-in models it; that branch declares no Close or CloseShaders).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFile.h"

class CShaderDataBank : public CBankFile {
public:
    virtual void Close();
private:
    void CloseShaders();                                    // 0x00A62050
};

void CShaderDataBank::Close()
{
    CloseShaders();
    CBankFile::Close();
}
