// NUISystem::CUIIconsDef::GetSizeofClass() -- the def's size for the definition manager: returns sizeof(CUIIconsDef) = 0xBC
// Leaf: ?GetSizeofClass@CUIIconsDef@NUISystem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431C20, 6 bytes, thiscall, plain `ret`. Identity: slot 20 of NUISystem::CUIIconsDef's vftable 0x01230F54
//   (RTTI .?AVCUIIconsDef@NUISystem@@); FableWin.pdb + Ego_r.pdb name sets ?GetSizeofClass@CUIIconsDef@NUISystem@@UAEKXZ (public virtual, unsigned long).
//   Was ?GetSizeofClass@CUIIconsDef@@QAEHXZ (global stand-in struct; respelt, agent DEF7 runs/cuiicons, NAME_FIXES_QUEUE PRIORITY def9).
// Class: no engine header models NUISystem::CUIIconsDef; minimal local declaration of the slot (precedent: landed
//   CHeroPostcardGeneratorDef::GetSizeofClass 0x0045687F).
namespace NUISystem {
class CUIIconsDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CUIIconsDef::GetSizeofClass()
{
    return 0xbc;
}
}
