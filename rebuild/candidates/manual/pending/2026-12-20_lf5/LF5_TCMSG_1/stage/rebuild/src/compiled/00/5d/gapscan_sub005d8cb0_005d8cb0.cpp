// NTCMessages::CMessageOnPickup::GetType() const -- returns 2, this message's type id
// Leaf: ?GetType@CMessageOnPickup@NTCMessages@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8CB0, thiscall: `mov eax,2 ; ret`.
// Name evidence: FableWin.pdb 0x01E00560 (one PDB) ?GetType@CMessageOnPickup@NTCMessages@@UBEKXZ; retail symbol map tier P1 (vt,cdx: the retail RTTI vftable of NTCMessages::CMessageOnPickup, slot 1 = the donor
//   vftable slot, the GetType override of the landed NTCMessages::CMessageBase::GetType 0x004C6FD0). Was the shared stand-in `?Get@T@@QAEHXZ`
//   (a made-up constant-return view on 136 addresses: group-1 collision).
// Class: no shared header models NTCMessages::CMessageOnPickup; a local declaration with the PDB signature, as the landed 0x004C6FD0.
namespace NTCMessages {
class CMessageOnPickup {
public:
    virtual unsigned long GetType() const;
};
unsigned long CMessageOnPickup::GetType() const
{
    return 2;
}
}
