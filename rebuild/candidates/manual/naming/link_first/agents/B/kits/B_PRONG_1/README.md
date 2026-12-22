# B_PRONG_1: the growth path of the CProng vector gets its STLport names

**LANDS AFTER B_CAMERATAG_1.** The rows bind the CProng copy constructor 0x006EFF60 and emit copies of it; that kit turns 0x006EFF60 into a pick-any home. On a tree without it the copies would clash with a strong home at link.

Account B link-first kit (B4, strong-copy rows, sheet PRONG, second half). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_PRONG_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 47a9805567 with B_CAMERATAG_1 applied. Gated at 47a9805567 with B_CAMERATAG_1 applied.

**Problem.** Four STLport functions of vector<CDefendingCombatantInfo::CProng> are defined under made-up names (`Vector_006f3f00<Element_006f3f00>::InsertGrow`, `CRetailVector_CElement28_006eff60::PushBack...`), and the
CCombatRing constructor 0x006EC380 calls the growth function under a third one. The 0x006F3F00 and 0x006EC380 sources also define stand-in bodies for their callees. A link reaches the stand-ins, not the rows.

**Fix.** Each STLport row is the explicit instantiation of the shared stlport/fable_containers.h template on the real element type, with opt-ins that already exist. No header edit.

| Row | Is now | Evidence |
|---|---|---|
| 0x006F3F00 | `vector::_M_insert_overflow` | called by 0x006F42A0 and 0x006EC380 |
| 0x006F42A0 | `vector::push_back` | 28-byte step, calls the CProng copy constructor and 0x006F3F00 |
| 0x006F10F0 | `__uninitialized_copy` | called by 0x006F3F00; its twin 0x006F14A0 is the instance for const iterators (B_CAMERATAG_1) |
| 0x006F1180 | `__uninitialized_fill_n` | called by 0x006F3F00 |
| 0x006EC380 | the CCombatRing constructor; name unchanged | Ego_r.pdb and FableWin.pdb; the row-local models give way to the shared headers |

- The element is `CDefendingCombatantInfo::CProng` (28 bytes), the element of CCombatRing::Prongs in both PDBs.
- 0x006EC380 needs the loop form `if (false) {} else for (...)`, the for-scope macro of the original code, which 84 landed sources and engine/CMatrix4x4.h use. A plain `while` or `for` compiles to 356 bytes; retail has 295.

**The compiler-generated copy constructor.** No row of this kit is a constructor that changes form. But the local models of 0x006F3F00, 0x006F42A0 and 0x006EC380 declare the element's copy constructor, and the shared class leaves it
to the compiler, so these objects now emit it. Its home 0x006EFF60 is a row of B_CAMERATAG_1. The owner's four conditions (EXTRA_RULES, 2026-12-19, extended to copy constructors 2026-12-22):
1. PDB flag: `tpi_flags.py '^CDefendingCombatantInfo::CProng$'` prints `CProng void (const CDefendingCombatantInfo::CProng&) [COMPGEN]` and `~CProng void () [COMPGEN]`, in Ego_r.pdb and in FableWin.pdb.
2. Retail bytes: 0x006EFF60 is a memberwise copy; CProng has no vftable of its own.
3. Match: the copies in these objects are IDENTICAL to the home (`logs/copies.txt`), and steps 5 and 6b are clean.
4. Name: the PDB spelling `??0CProng@CDefendingCombatantInfo@@QAE@ABV01@@Z`.
The CCombatRing constructor 0x006EC380 is user-written in both PDBs (`CCombatRing void (long, const CCombatTypeDef&) [user]`) and stays written out.

**The deleting destructor of CIntelligentPointer<CThingCreatureBase>.** These objects hold a copy of it. FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 (engine/CIntelligentPointer.h) gives the copy the 28-byte form of its home 0x004D6915.
The line that books this copy is in nohome_copies.tsv already, and step 5 reads it as booked and equal; the kit adds none.

**No other landed row defines one of the four new names.** No object that comes earlier in link order can therefore replace a home with a different copy.

**Still open.** 0x006F4750 calls 0x006F20A0 through a made-up class `CProngVector`. It belongs to the CCombatRing vector group.

**Link order.** 0x006F3F00, 0x006F10F0 and 0x006F1180 are open in group 2 (wrong binding) of LINK_BREAKING_OPEN, 0x006EC380 in group 4. 0x006F42A0 is not listed. It is here because it calls 0x006F3F00 under the old name; without it that name would stay bound.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail (NEQ) at HEAD and now (none).

**Tests.** `logs/kit_tests.log`. No test text changes. **Moves.** EXPECTED_MOVES.tsv.

## Landing

LANDS AFTER B_CAMERATAG_1.

- Queue subject: land: B_PRONG_1, the growth path of the CProng vector gets its STLport names
- Body: 5 rows, after B_CAMERATAG_1. push_back, _M_insert_overflow and two helpers of vector<CProng> are instances of the shared STLport templates, and the CCombatRing constructor uses the shared headers.
