// NCreatureMode::CModeJackOfBladesFlash::~CModeJackOfBladesFlash() -- the implicit destructor: PSpotLight, PEmitter, PTarget, the Filter (Group string +
//   CAnimFilterBase vtable reset), then ~CModeStandBase
// Leaf: ??1CModeJackOfBladesFlash@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E3720, 59 bytes (+ int3 padding to 0x008E3760), thiscall; tail `jmp ~CModeStandBase` 0x0073D860.
// Identity (proven, two sources): the only caller 0x008E3703 is the scalar deleting destructor 0x008E3700, slot 0 of vtable 0x012857A8 (RTTI
//   .?AVCModeJackOfBladesFlash@NCreatureMode@@ : CModeStandBase : CTCCreatureModeManager::CModeBase); FableWin.pdb ??1CModeJackOfBladesFlash@NCreatureMode@@UAE@XZ
//   (0x028496A0, creature_modes.obj 144, right after ??_E 143; Ego_r inlines it). It stores no vtable of its own: the compiler-generated destructor
//   (no destructor is declared: engine/NCreatureMode_CModeJackOfBladesFlash.h FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT, agent BEH65).
// TU (agent BEH66, run uJB): VC7.1 emits the implicit ??1 as a pick-any COMDAT in the TU that emits the vtable and ??_G: the ctor 0x008D7E60, included below
//   with no code of its own (the NF467 / nf424 ctor-owned unit form, as 0x008E3700 / 0x0073FD80). Option S: one retail compiland (FableWin creature_modes.obj).
//   HEAD's row modelled the class row-locally and defined the ctor strongly with a made-up body ("emission only"); that strong ??0 is gone.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10 (x3), ??1CCharString@@QAE@XZ 0x0099EAE0 (Filter.Group), ??_7CAnimFilterBase@@6B@ 0x0122FFCC (the inline
//   ~CAnimFilterBase's store), ??1CModeStandBase@@UAE@XZ 0x0073D860 (tail).
#include "../src/compiled/00/8d/NCreatureModeCModeJackOfBladesFlash_CModeJackOfBladesFlash_008d7e60.cpp"
