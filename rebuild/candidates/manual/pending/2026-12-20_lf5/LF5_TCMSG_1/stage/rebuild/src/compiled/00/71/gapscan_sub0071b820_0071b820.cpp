// NTCMessages::CMessageOnMorphChanged::GetType() const -- returns 3, this message's type id
// Leaf: ?GetType@CMessageOnMorphChanged@NTCMessages@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B820, thiscall: `mov eax,3 ; ret`.
// Name evidence: FableWin.pdb 0x01E43B00 (one PDB) ?GetType@CMessageOnMorphChanged@NTCMessages@@UBEKXZ; retail symbol map tier P1 (vt,cdx: the retail RTTI vftable of NTCMessages::CMessageOnMorphChanged, slot 1 = the donor
//   vftable slot, the GetType override of the landed NTCMessages::CMessageBase::GetType 0x004C6FD0). Was the shared stand-in `?Get@T@@QAEHXZ`
//   (a made-up constant-return view on 136 addresses: group-1 collision).
// Class: no shared header models NTCMessages::CMessageOnMorphChanged; a local declaration with the PDB signature, as the landed 0x004C6FD0.
namespace NTCMessages {
class CMessageOnMorphChanged {
public:
    virtual unsigned long GetType() const;
};
unsigned long CMessageOnMorphChanged::GetType() const
{
    return 3;
}
}
