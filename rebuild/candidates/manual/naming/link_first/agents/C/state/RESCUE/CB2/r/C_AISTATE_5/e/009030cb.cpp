// CAIStateGroup_Guildmaster::CAIStateGroup_Guildmaster() -- default constructor.
// Leaf: ??0CAIStateGroup_Guildmaster@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009030CB, length 63 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255 (out of line), CBaseIntelligentPointer::
// CBaseIntelligentPointer @ 0x00A01B10 twice (the two CIntelligentPointer members' inlined constructors:
// base ctor + vtable 0x0123E7D8 for CIntelligentPointer<CThingCreatureBase>, 0x01238C6C for
// CIntelligentPointer<CThing>). Vtable 0x0128D444 = CAIStateGroup_Guildmaster (rtti-vtables.tsv).
//
// Shape: base ctor, own vtable store, then the members in declaration order (names from
// rebuild/include/engine/CAIStateGroup_Guildmaster.h, which keeps the pointers/vector opaque, so the
// layout is modelled locally): PEnemy at +0x18, PLastTeleportMarker at +0x20, and the TeleportMarkers
// vector at +0x28 whose three pointers (first/last/end) are zeroed by its inline constructor. AttackNum
// (+0x14) and the two frame counters after the vector are not initialised by the constructor.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_Guildmaster::Alloc 0x009032FC writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupGuildmaster_Alloc_009032fc.cpp"
