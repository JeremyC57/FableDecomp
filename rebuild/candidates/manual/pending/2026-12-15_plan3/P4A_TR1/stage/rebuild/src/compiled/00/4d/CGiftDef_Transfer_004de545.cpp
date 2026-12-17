// Leaf: ?CGiftDef_Transfer@@YIXPAVCGuildMasterDef@@PAXPAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?Transfer_004de566@CPersistContext@@QAEXPAUCMember@@@Z).
#pragma optimize("s",on)
struct CMember { int x; };

enum EGiftType { };   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext { public:                       // typed transfer helpers: each starts `push 0x122d70e ; call 0x404500` (CheckCRC)
    
    template <class T> void Transfer(T& value);              // 0x0043314A Transfer(bool&)
};

class CGuildMasterDef { public:
    unsigned char pad0[0x28];
    CMember m28;
    CMember m2c;
};

void __fastcall CGiftDef_Transfer(CGuildMasterDef* def, void* edx, CPersistContext* ctx)
{
    ctx->Transfer(*(EGiftType*)(&def->m28));
    ctx->Transfer(*(bool*)(&def->m2c));
}
// Stand-in (owner rule 2026-11-05): CGiftDef_Transfer for CGiftDef::Transfer; RTTI vtable slot ?Transfer@CGiftDef@@UAEXAAVCPersistContext@@@Z + PDB name set (egor/fablewin).
