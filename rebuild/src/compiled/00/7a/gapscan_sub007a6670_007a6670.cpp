// NTCMessages::CMessageOnMeshReplaced::GetType() const -- returns 5, this message's type id
// Leaf: ?GetType@CMessageOnMeshReplaced@NTCMessages@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A6670, thiscall: `mov eax,5 ; ret`.
// Name evidence: FableWin.pdb 0x026C5000 (one PDB) ?GetType@CMessageOnMeshReplaced@NTCMessages@@UBEKXZ; retail symbol map tier P1 (vt,cdx: the retail RTTI vftable of NTCMessages::CMessageOnMeshReplaced, slot 1 = the donor
//   vftable slot, the GetType override of the landed NTCMessages::CMessageBase::GetType 0x004C6FD0). Was the shared stand-in `?Get@T@@QAEHXZ`
//   (a made-up constant-return view on 136 addresses: group-1 collision).
// Class: no shared header models NTCMessages::CMessageOnMeshReplaced; a local declaration with the PDB signature, as the landed 0x004C6FD0.
namespace NTCMessages {
class CMessageOnMeshReplaced {
public:
    virtual unsigned long GetType() const;
};
unsigned long CMessageOnMeshReplaced::GetType() const
{
    return 5;
}
}
