// CSoundThemeDef::Alloc() -- the def factory: new CSoundThemeDef (operator new 0x00BFEA1A, 0x64 bytes), the default constructor 0x00455EAC out of line
// Leaf: ?Alloc@CSoundThemeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045C5AB, 22 bytes, static __fastcall. Name: Ego_r.pdb / FableWin.pdb.
//   `push 64h ; call operator new ; test eax,eax ; pop ecx ; je N ; mov ecx,eax ; jmp 0x00455EAC ; N: xor eax,eax ; ret`
// Model: engine/CSoundThemeDef.h declares neither Alloc nor the constructor, so the row holds a view of the class (retail size 0x64).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
class CPersistContext;
#pragma optimize("s", on)
class CSoundThemeDef : public CParentDefClassBase {
public:
    CSoundThemeDef();                                        // 0x00455EAC
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);                 // the overrides of CDefClassBase's pure virtuals, declared only
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
private:
    long _members[(0x64 - 0x3c) / 4];                        // +0x3c EditColour .. PlayQuietlyWhenOutside
};
FABLE_STATIC_ASSERT(sizeof(CSoundThemeDef) == 0x64);

CDefClassBase* FABLE_FASTCALL CSoundThemeDef::Alloc()
{
    return new CSoundThemeDef;
}
