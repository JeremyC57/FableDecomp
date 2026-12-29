// CAbilityTrackLevelDef::Copy(const CDefClassBase* other) -- the def's virtual copy: assign the other def (of the same class) to this one
// Leaf: ?Copy@CAbilityTrackLevelDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478871, 5 bytes: `jmp 0x00478876` (CAbilityTrackLevelDef::operator=, landed by family pass 2 G022
//   with Leaf ??4CAbilityTrackLevelDef@@QAEAAV0@ABV0@@Z): `this` stays in ecx and `other` in the caller's argument slot, so VC7.1 turns the
//   call into a tail jump.
// Identity (sweep3; the landed source was an invented extern "C" forwarder, FINDINGS line 631 "extern \"C\" Copy thunks",
//   agent951 G022): the CAbilityTrackLevelDef vtable's Copy slot (19) holds this thunk and the PDB name set has
//   ?Copy@CAbilityTrackLevelDef@@UAEXPBVCDefClassBase@@@Z next to ??4CAbilityTrackLevelDef@@QAEAAV0@ABV0@@Z. The class is modelled only as far as the
//   symbol needs: a CDefClassBase base at offset 0 (the cast is a no-op) and the out-of-line copy assignment.
// Size mode: 0x00478871 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CDefClassBase {
public:
    virtual void Copy(const CDefClassBase* other);
};

class CAbilityTrackLevelDef : public CDefClassBase {
public:
    CAbilityTrackLevelDef& operator=(const CAbilityTrackLevelDef& other);   // 0x00478876
    virtual void Copy(const CDefClassBase* other);
};

void CAbilityTrackLevelDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CAbilityTrackLevelDef*>(other);
}
