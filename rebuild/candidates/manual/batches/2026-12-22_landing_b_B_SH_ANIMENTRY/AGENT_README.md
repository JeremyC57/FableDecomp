# B_SH_ANIMENTRY: 16 rows, six groups of vector helpers and GetDef<T> homes get their real names

Account B link-first kit (B6), strong copies, wave 2. Built at 3e3f5ba7ae. Gated at da7ce45014. Needs B_STRONG_HDR_1 (landed). One header edit, an opt-in that is off by default.

**Problem.** Seven landed homes have placeholder or made-up names, and their callers bind them under other made-up names or carry their own strong copies.

**Fix.**

| Group | Home (all edited but 0x005D8676) | Callers edited |
|---|---|---|
| ANIMENTRY | 0x00454404 std::__destroy_aux, 0x005E0E70 std::__copy_backward, 0x005E16F0 std::__uninitialized_copy, all over pair<unsigned long, CAnimationEntry>* | 0x005E2B30 vector::reserve, 0x005E2C20 vector::_M_range_insert |
| PLAYERGUI | 0x004858B7 CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString&, long, ...) | 0x0047D5A3 |
| NOISEDEF | 0x00749AC0 GetDef<CThingNoiseDef>(long, ...) | 0x007498E0 |
| MULTISTRIKE | 0x007CD760 GetDef<CSpecialAbilitiesMultiStrikeDef>(long, ...) | 0x008E6690 0x008E6BB0 0x008E6C90 |
| GROUPRANGE | 0x005D8676 map<unsigned long, long>::equal_range (no edit) | 0x00AD9470 |
| LIPSYNC | 0x00A43F80 std::__destroy_aux<CLipSyncFrameData*> | 0x00A440F0 |

**Names.**
- CAnimationEntry and CLipSyncFrameData are in both PDBs. The STLport helpers over them are library spellings, in no PDB set; landed 0x005E32F0, 0x005E39E0, 0x00A44130, 0x00A495F0, 0x00A4AF00 and 0x00A4B160
  already bind them so.
- The three GetDef instances are in FableWin.pdb only (one PDB, used as proven by the owner rule of 2026-11-30). Several GetDef bodies are byte twins; the def type each caller uses tells them apart: 0x0047D5A3 passes
  "PLAYER_GUI" and returns a CPlayerGuiDef, 0x007498E0 copies CThingNoiseDef::Noise, and the three CastStrengthMultiStrikeProper rows read CSpecialAbilitiesMultiStrikeDef.
- 0x008E6BB0 and 0x008E6C90, two constructors of CCreatureAction_CastStrengthMultiStrikeProper, take references instead of pointers: both PDBs.
- 0x00454404 calls 0x00451C83 as the scalar deleting destructor of pair<unsigned long, CAnimationEntry> (it was ?Dtor@CFlash@@QAEXH@Z), and 0x00AD9470 calls 0x005D8561 by the name of its self,
  _Rb_tree<unsigned long, pair<const unsigned long, long>, ...>::erase(iterator, iterator).
- 0x008E6BB0 calls 0x00857F30 as CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&), also the spelling of both PDBs. The self of 0x00857F30 still has pointers; about 100 landed objects use the
  reference spelling, 33 the pointer one, so both table lines stay.

**Vtable.** 0x008E6BB0 and 0x008E6C90 emit the full vtable of CCreatureAction_CastStrengthMultiStrikeProper now, 70 slots, and vtgate2 grades it OK; at HEAD their row-local class emitted one slot, graded BAD. Both rows
turn on three landed opt-ins of engine/CCombatActionBase.h for it (_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27, _FRAMEUPDATE, _OWN_VIRTUALS), so that the overridden slots name CCombatActionBase's functions.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). The homes become explicit instantiations of the shared templates (pick-any); each
copy a ported row holds of a landed home was compared with it (`logs/HOMECMP.txt`).

**Differing copies.**
- CAnimationEntry's implicit operator= (home 0x00471A09, a size-mode function): HEAD's 0x005E2C20 has a differing copy of it (41 bytes) that nothing calls. No existing opt-in gives the home's bytes, and gate step 5
  refuses a changed debt copy, so a PK_DEBT line does not apply. The kit adds FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY to engine/CAnimationEntry.h: the same memberwise body in size mode, as 0x00471A09 has it. The copy
  now has the home's 70 bytes (HOMECMP.txt says DIFFERENT because the home is a strong copy; only the selection differs). Only this row defines the opt-in. 0x005E0E70 keeps its differing copy, as at HEAD.
- 0x007498E0 keeps a differing copy of 0x004537E9 (CTCNoiseDef::operator=, implicit, 39 bytes). HEAD's object has the same one, and nothing calls it.

**Census.** The residual census cache had no entry for some landed rows this kit does not touch. The repo tool `link_first/coordinator/census/drv.py` was run for them, into a private copy of the cache: 0x004A6AB0 0x004AE4D0 0x004AE8A0 0x005150E0 0x0051C8E0 0x006B6F10 0x006CC6B0 0x006EFE80 0x0076B4F0 0x00819720 0x0081A650 0x00820E20 0x00827470 0x009E6270.

**Left.**
- 0x005D8978 stays as it is: it calls its own differing copies of 0x005D8676 and 0x005D8561. Two forms were tried (the key erase only declared; the tree bounds out of line). Both give 754 bytes with another stack frame.
- 0x005E3170, 0x005E31F0, 0x005E3920 and 0x005E2770 still name these helpers by row-local types; they come in a second kit. 0x00461F3B, 0x00471865 and 0x005DCF70 are not part of it.
- 0x00451C83 keeps its stand-in self (CLandscapeBackgroundPatch_vector_deleting_destructor). Its body destroys a member at +4 and frees the object if asked, as the deleting destructor of a pair with a
  4-byte first member does.
- 0x00857F30 and its 33 pointer callers need a kit of their own.

**Moves.** EXPECTED_MOVES.tsv (10). Eight reach an agreed state; the other two, 0x00451C83 and 0x005E2B30, go from split_unknown to split_fixable: the PDB spelling is now known there, but a stand-in spelling remains (the self of 0x00451C83; the call in 0x005E3920).

## Landing
- Queue subject: `land: 16 rows give the CAnimationEntry and CLipSyncFrameData vector helpers and three GetDef<T> homes their real names, 10 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_ANIMENTRY): seven homes with placeholder names become explicit instantiations of the shared templates, and their callers bind them through the shared headers. Leaves unchanged; one new header opt-in, off by default. 0x005D8978 stays open (README, Left). Built at 3e3f5ba7ae.`
