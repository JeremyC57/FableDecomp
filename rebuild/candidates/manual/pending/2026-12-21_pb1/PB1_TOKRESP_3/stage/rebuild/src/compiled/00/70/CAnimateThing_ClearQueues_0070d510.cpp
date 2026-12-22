// std::pair _Dest_val: release the member at this+0x58, then TAIL-call the one
// Leaf: ?ClearQueues@CAnimateThing@@QAEXXZ
// Name fix (PB1, kit PB1_TOKRESP_3): self respelt by token rename from the shared stand-in ?Destroy@Pair@@QAEXXZ to
//   ?ClearQueues@CAnimateThing@@QAEXXZ, the spelling the landed caller 0x008DF3A0 already binds here (descriptive, one source: caller
//   binding; no PDB, map or header name). Rename-only: the object is bit-identical apart from the symbol name.
// at this+0x64. __fastcall this=ecx. pack(1) pins both offsets.
#pragma pack(push,1)
struct Part { void Release_0070b8a0(); };
struct CAnimateThing {
    char lead[0x58];
    Part second;
    char gap[0xb];
    Part first;
    void ClearQueues();
};
#pragma pack(pop)
void CAnimateThing::ClearQueues() {
    this->second.Release_0070b8a0();
    this->first.Release_0070b8a0();
}