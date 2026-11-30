// CThingCreatureBase::GetStunnedTimeSeconds() const -- a random stun duration in seconds, uniform in the creature def's [StunTimeMin, StunTimeMax] range
// Leaf: ?GetStunnedTimeSeconds@CThingCreatureBase@@QBEMXZ
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up GetStunTimeSeconds (in no PDB name set) to its own
//   class's PDB name ?GetStunnedTimeSeconds@CThingCreatureBase@@QBEMXZ (const) (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x008D6680.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00662040, 59 bytes.
// Callees: CThing::GetWorld @ 0x004C7AB0 (propagated label "CViewBase::GetDisplayEngine"), CWorld::GetWorldSeed
//          @ 0x0049D810 (propagated "CVertexBufferWin32::DoSizeof"; landed as GetWorldSeed in 0x007BEFB0),
//          GFFloatRandom(float range, unsigned long* seed) @ 0x004978A0 (__fastcall: seed in ecx, range on the stack).
// Layout: PDef (CDefPointer<const CThingCreatureDef>, its object word) at retail +0xe0 (PDB +0xfc). PDB CThingCreatureDef
//   has StunTimeMin/Max +0x74/+0x78 and DazedTimeMin/Max +0x80/+0x84; retail reads +0x70/+0x74 and +0x7c/+0x80 (4 bytes
//   lower, like the landed GetDazedHealthThreshold 0x00662090 at +0x84 = PDB +0x88). The manifest names BOTH rows
//   "GetDazedTimeSeconds" (propagated); the +0x70 one is the stun range.
// Shape: the min/max pair is copied into an 8-byte frame record first (mov edx/eax, then [esp] and [esp+4]):
//   a by-value CFloatRange local; then the seed (right-most argument) is evaluated, then the difference
//   max - min is pushed, and the trailing + min reads the record after the call (fadd [esp]).
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
class CWorld { public:
    unsigned long* GetWorldSeed() const;        // 0x0049D810
};

float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

class CFloatRange { public:
    float Min;
    float Max;
};

class CThingCreatureDef { public:
    unsigned char _pad00[0x70];
    CFloatRange StunTime;                   // +0x70 StunTimeMin, StunTimeMax
    unsigned char _pad78[0x4];              // +0x78 StunHealthThreshold
    CFloatRange DazedTime;                  // +0x7c DazedTimeMin, DazedTimeMax
};

class CThingCreatureBase { public:
    unsigned char _pad000[0xe0];
    const CThingCreatureDef* PDef;          // +0xe0 CDefPointer<const CThingCreatureDef>::Object
    float GetStunnedTimeSeconds() const;
};

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3; q1: the PDB member keeps its protected / private access and a friend line gives the caller access):
//   0x004C7AB0 ?PeekWorld@CThing@@IBEABVCWorld@@XZ (was ?GetWorld@CThingCreatureBase@@QAEPAVCWorld@@XZ)
class CThingCreatureBase;
class CThing { protected: CWorld const& PeekWorld() const; friend class CThingCreatureBase; };
float CThingCreatureBase::GetStunnedTimeSeconds() const
{
    CFloatRange range = PDef->StunTime;
    return GFFloatRandom(range.Max - range.Min, const_cast<CWorld*>(reinterpret_cast<const CWorld*>(&reinterpret_cast<const CThing*>(this)->PeekWorld()))->GetWorldSeed()) + range.Min;
}