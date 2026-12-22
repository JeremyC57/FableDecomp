// Sound manager (agentSND2, 2026-11-10): PSoundManager is engine/CASoundManager.h's (was a local forward declaration).
// Leaf: ?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z
// Grade: RELOCATION_MATCH (sweep1, 2026-10-25) -- re-modelled on the twin PlayUnattachedCriteria 0x0066BDF0 (hand902):
//   the real STLport vector<CCharString> (_Vector_base + vector, plain inline dtors, the walk guarded by
//   `if (it != names.end())`), replacing the flat CCharStringVector whose dtor carried a dead `_M_start = 0` store to
//   reach retail's inline band (FINDINGS near-miss pass 2: "flat vector + dead-store hack"). CCharString is a class (V),
//   as Ego_r.pdb mangles it.
// CTCSoundPlayer::PlayAttachedCriteria(const CCharString& criteria, bool a, bool b, bool c, long d) -- expand the criteria into its candidate sound-event names and play the first one that starts, attached to the owner; the invalid handle when sound is off or nothing plays
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066BD00, 229 bytes (+ int3 padding), thiscall `ret 14h`. Name: Ego_r.pdb
//   `?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z`; the catalog label "CSoundInfo::PlaySound" is a
//   propagated name (landed callers declare this address as `PlaySound(const CCharString&, bool, long, long, long)`).
// Callees: CThing::GetSampleBank() const @ 0x004C7A80 (PDB; reads the global sample bank), CTCSoundPlayer::
//   GetPotentialCriteriaStrings(const CCharString&, vector<CCharString>&) @ 0x0066BC10 and InternalPlaySoundEvent(CASoundBank&,
//   const CCharString&, bool, bool, bool, long) @ 0x0066B120 (PDB names; manifest "Sound_AppendAbilityNameToDescription" /
//   "CTCSoundPlayer_GetSoundState"), ~CCharString @ 0x0099EAE0, vector<CCharString>::~vector @ 0x00414EA0 (the found-handle
//   exit), free @ 0x00BFEA14.
// Globals: the sound-enabled byte @ 0x0137E974 (set by the `__fastcall` setter 0x0088D700), the game state @ 0x013B8394
//   (no sound while it is null), the invalid sound handle @ 0x0129D25C.
// Shape: the bank reference is fetched before the vector is built; the walk keeps the cursor in edi and re-reads end()
//   after each call; the cursor is taken before the empty test (`mov edi,esi` ahead of the `je`), and that guard halves the
//   frequency of the found-handle exit, so VC7.1's per-site rule calls the vector dtor there and expands it at the end. The vector's destructor is inlined on the fall-through path (element loop re-reading _M_finish, then
//   the null-tested free) and called out of line on the early return of the first handle that plays.
// TU: one retail compiland (tc_sound_player.obj in Ego_r.pdb and FableWin.pdb). The unit is the landed row 0x0066BC10, included below with no code of its own here (Option S).
#include "../src/compiled/00/66/CTCSoundPlayer_GetPotentialCriteriaStrings_0066bc10.cpp"
