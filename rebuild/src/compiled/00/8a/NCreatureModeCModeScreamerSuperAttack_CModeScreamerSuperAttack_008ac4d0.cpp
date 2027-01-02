// NCreatureMode::CModeScreamerSuperAttack::~CModeScreamerSuperAttack() -- implicit destructor: PLightningBeamParticleEmitter, PTarget, then the Filter (its Group string and the CAnimFilterBase vtable reset), then ~CModeStandBase
// Leaf: ??1CModeScreamerSuperAttack@NCreatureMode@@UAE@XZ
// Option S thin row (owner ruling 2026-11-24) of 0x008AC3F0: the unit of the constructor of NCreatureMode::CModeScreamerSuperAttack. FableWin.pdb has both in game_script_interface_actions.obj: the constructor with its line (creature_modes.hpp 957), the destructor without any.
//   There the destructor is equal to retail with all call targets. The row had an empty constructor of its own before, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/8a/NCreatureModeCModeScreamerSuperAttack_CModeScreamerSuperAttack_008ac3f0.cpp"
