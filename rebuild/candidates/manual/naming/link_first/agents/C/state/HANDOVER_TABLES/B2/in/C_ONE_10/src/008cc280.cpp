// NCreatureMode::CModeSummonerLightningOrb::~CModeSummonerLightningOrb() -- written out by the unit of the constructor 0x008CC180
// Leaf: ??1CModeSummonerLightningOrb@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CC280, length 53 bytes.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 on +0x84, +0x7c,
// +0x74; CCharString::~CCharString @ 0x0099EAE0 on +0x6c followed by the CAnimFilterBase
// vtable store 0x0122FFCC at +0x68 (the anim-filter member's inline destructor: its own
// vtable store is dead, the string is destroyed, then the empty inline base destructor stores
// the base vtable); then ~CModeStandBase @ 0x0073D860 tail-called. No vtable store at entry:
// a `__declspec(novtable)` most-derived class. The manifest label (CarryCrateAndFollow dtor)
// is propagated garbage; names are descriptive.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "../src/compiled/00/8c/NCreatureModeCModeSummonerLightningOrb_CModeSummonerLightningOrb_008cc180.cpp"
