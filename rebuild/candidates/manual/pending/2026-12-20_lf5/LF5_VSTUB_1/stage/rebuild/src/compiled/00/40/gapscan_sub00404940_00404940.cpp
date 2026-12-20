// NUISystem::CIMEFont::SetHeight(unsigned int) -- stores the IME font height
// Leaf: ?SetHeight@CIMEFont@NUISystem@@UAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404940: `mov eax,[esp+4] ; mov [ecx+10h],eax ; ret 4` (slot 0 of the RTTI vftable of
//   NUISystem::CIMEFont 0x0122DCBC; RTTI base CImeUiFont_Base, whose slot 0 this override fills).
// Name evidence: Ego_r.pdb 0x00403FC0 + FableWin.pdb 0x018BC640 ?SetHeight@CIMEFont@NUISystem@@UAEXI@Z; retail symbol map tier P1 (vt, cdx).
//   Was the shared made-up stand-in `?Set@T@@QAEXH@Z` (13 definers: group-1 collision).
// Layout: Ego_r.pdb CIMEFont (0x14): vptr, Colour +0x04 (CRGBColour), Position +0x08 (C2DVector), Height +0x10 (unsigned long).
// Class: no shared header models NUISystem::CIMEFont or CImeUiFont_Base; local declarations (the base's one virtual this row overrides),
//   with the two leading members kept opaque at their PDB offsets.
class CImeUiFont_Base {
public:
    virtual void SetHeight(unsigned int height) = 0;
};

namespace NUISystem {
class CIMEFont : public CImeUiFont_Base {
public:
    virtual void SetHeight(unsigned int height);
    unsigned char Colour[0x4];                     // +0x04 CRGBColour
    unsigned char Position[0x8];                   // +0x08 C2DVector
    unsigned long Height;                          // +0x10
};
}

void NUISystem::CIMEFont::SetHeight(unsigned int height)
{
    Height = height;
}
