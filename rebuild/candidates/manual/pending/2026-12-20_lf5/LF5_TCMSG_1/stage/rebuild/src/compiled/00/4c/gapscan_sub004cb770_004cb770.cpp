// NTCMessages::CMessageClearPrimitives::GetType() const -- returns 1, this message's type id
// Leaf: ?GetType@CMessageClearPrimitives@NTCMessages@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CB770, thiscall: `mov eax,1 ; ret`.
// Name evidence: FableWin.pdb 0x01CF9120 (one PDB) ?GetType@CMessageClearPrimitives@NTCMessages@@UBEKXZ; retail symbol map tier P1 (vt,cdx: the retail RTTI vftable of NTCMessages::CMessageClearPrimitives, slot 1 = the donor
//   vftable slot, the GetType override of the landed NTCMessages::CMessageBase::GetType 0x004C6FD0). Was the shared stand-in `?Get@T@@QAEHXZ`
//   (a made-up constant-return view on 136 addresses: group-1 collision).
// Class: no shared header models NTCMessages::CMessageClearPrimitives; a local declaration with the PDB signature, as the landed 0x004C6FD0.
namespace NTCMessages {
class CMessageClearPrimitives {
public:
    virtual unsigned long GetType() const;
};
unsigned long CMessageClearPrimitives::GetType() const
{
    return 1;
}
}
