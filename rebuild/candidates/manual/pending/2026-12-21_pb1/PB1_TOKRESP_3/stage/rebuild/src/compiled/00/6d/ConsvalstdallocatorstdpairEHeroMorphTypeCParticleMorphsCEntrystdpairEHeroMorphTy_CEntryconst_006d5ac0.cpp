// Forwarder to a member of the sub-object pointer at this+0x1a8. VC7.1 tail-calls
// Leaf: ?InitCreaturePosition@CThingAICreature@@QAEXXZ
// Name fix (PB1, kit PB1_TOKRESP_3): self respelt by token rename from ?Run@T@@QAEXXZ to the PDB spelling
//   ?InitCreaturePosition@CThingAICreature@@QAEXXZ that the landed caller 0x0065935E already binds (the binder only references it; no copy).
//   Rename-only: the object is bit-identical apart from the symbol name.
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
#pragma pack(push,1)
struct Sub { void Run_0088bbb0(); };
struct CThingAICreature {
    char pad[0x1a8];
    Sub* sub;
    void InitCreaturePosition();
};
#pragma pack(pop)
void CThingAICreature::InitCreaturePosition() { this->sub->Run_0088bbb0(); }