// NTCMessages::CMessageOnSetThingOwner::GetType() const -- returns 4, this message's type id
// Leaf: ?GetType@CMessageOnSetThingOwner@NTCMessages@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E8330, thiscall: `mov eax,4 ; ret`.
// Name evidence: FableWin.pdb 0x0258AB30 (one PDB) ?GetType@CMessageOnSetThingOwner@NTCMessages@@UBEKXZ; retail symbol map tier P1 (vt,cdx: the retail RTTI vftable of NTCMessages::CMessageOnSetThingOwner, slot 1 = the donor
//   vftable slot, the GetType override of the landed NTCMessages::CMessageBase::GetType 0x004C6FD0). Was the shared stand-in `?Get@T@@QAEHXZ`
//   (a made-up constant-return view on 136 addresses: group-1 collision).
// Class: no shared header models NTCMessages::CMessageOnSetThingOwner; a local declaration with the PDB signature, as the landed 0x004C6FD0.
namespace NTCMessages {
class CMessageOnSetThingOwner {
public:
    virtual unsigned long GetType() const;
};
unsigned long CMessageOnSetThingOwner::GetType() const
{
    return 4;
}
}
