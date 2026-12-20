# B_PDBSELF_1: five group-2 rows take their PDB spellings on shared headers (vector<pair<pair<long,long>,CEngineTextureDecal> >::~vector, vector<set<unsigned long> >(n), COptimisedFace copy ctor, CThingSearchTools::GetPBestLeafThing<...> and the CIsVeryCloseMotionlessCreature ctor), so each caller binds the row instead of its own copy

Account B link-first kit (B3, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_PDBSELF_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at ad98352e96: `KIT_B_PDBSELF_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each target row was a row-local stand-in model under another spelling, while its callers spell the PDB name and resolved to
a copy of their own (pick-any, or a strong same-TU body for 0x00942230): group 2 split_fixable; the rows were dead.

**Rows (5 selves + 1 binder).** No row-local class model is left in the selves; default flags (as at HEAD), no header edit, no helper.
Every pick-any COMDAT a self emits that its caller also emits was checked comdat_cmp IDENTICAL (callers compiled at the tip with their
own // Flags).
- 0x00BAA1D0 `??1?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@...@QAE@XZ`: explicit instantiation on
  engine/CEngineTextureDecal.h + engine/CEngineInternalPrimitiveMorphInfo.h under binder 0x00BAA2B0's opt-ins minus
  FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (retail expands __destroy_aux here; the binder only declares the destructor).
  RELOCATION_MATCH. 22 / 22 shared COMDATs IDENTICAL to the vector instance landed row 0x00BEF580 emits (the copy the binder bound).
- 0x00AE7880 `??0?$vector@V?$set@KU?$less@K@std@@...@QAE@I@Z`: explicit instantiation on stlport/fable_containers.h / fable_map.h under
  binder CParticleProgram::OptimiseSpringOrder 0x00AE2E20's opt-ins. RELOCATION_MATCH. 30 / 30 shared IDENTICAL (binder with its /Gr;
  the row needs no /Gr: the constructor is thiscall).
- 0x00AD0100 `??0COptimisedFace@QuadricOptimiserInternals@@QAE@ABV01@@Z`: engine/QuadricOptimiserTypes.h COptimisedFace
  (FABLE_RETAIL_QUADRIC_COPTIMISEDFACE, Ego_r layout); the implicit copy ctor emitted through a placement-new use, as at HEAD (helper
  `CopyFace` kept from HEAD, respelt with the class). MATCH. Binders 0x00AD1990 / 0x00AD4100 declare it.
- 0x00982450 `??$GetPBestLeafThing@V?$CFilter_Bind2@V?$unary_negate@VCThingFilter_HasScriptedControl@@@std@@VCThingFilter_AICreatureHasProperty@@@@VCThingCompare_Nearest@@VCThingAICreature@@@CThingSearchTools@@QBE_N...@Z`:
  explicit instantiation of engine/CThingSearchTools.h's template body under binder 0x0097FEA0's opt-ins and includes, plus
  FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE (existing per-TU opt-in) so the TU emits no NEQ /O2 copy of
  CThingCompare_Nearest::operator()<CThingAICreature> (retail 0x0065DA97). RELOCATION_MATCH, pk_all NEQ 0. 14 / 14 shared IDENTICAL.
- 0x00942230 `??0CIsVeryCloseMotionlessCreature@@QAE@AAVCThingAICreature@@@Z`: defined on engine/CIsVeryCloseMotionlessCreature.h with
  the binder's body. RELOCATION_MATCH.
- Binder 0x00941FC0 CAIStateGroup_KidReactToBlockage::IsRunnable (in band, not on B_LIST): its strong same-TU definition of that ctor is
  removed (EXTRA_RULES strong local copies, rule 5: the call was already out of line), leaving the header declaration. RELOCATION_MATCH
  unchanged (its pre-existing NEQ pick-any copies, GetTC / GetPBestThingInRoughArea, are the same as at HEAD). HAND.tsv identity line.

**Callee pairs (HAND.tsv, LEAFEQ).** 0x00AE7880: `_Rb_tree<long>` copy ctor -> `set<unsigned long>` copy ctor (0x00AD3A10's self) and
`_Rb_tree<long>::_M_erase` -> `_Rb_tree<unsigned long>::_M_erase` (0x004CF810's self). 0x00982450: the local
`CThingSearchToolsMethods::PeekTypeList` -> `CThingSearchTools::PeekTypeList` (0x0049C780's self, PDB) and
`CThingFilter_AICreatureHasProperty::operator()(const CThing&)` -> `(const CThingAICreature&)` (0x006A75D0's self, PDB).

**Names.** grep -F of each full spelling in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv: 0x00982450
in Ego_r + FableWin; 0x00BAA1D0, 0x00AE7880, 0x00AD0100, 0x00942230 in FableWin (one set = proven; no DESCRIPTIVE line).
ORACLE_EDITS.tsv respells the stand-in catalog name of 0x00BAA1D0 (`_unattributed::Destroy_CRetailVector_00baa1d0`).

**Old spellings (A rule 2657).** None of the five old self spellings has a binder or another definer at HEAD (bind index from the census
cache; grep of rebuild/src).

**Headers.** None changed. Tests unchanged (self-contained behaviour models).

**Link items cleared (group 2 wrong binding).** 0x00AE7880, 0x00982450, 0x00942230 (split_fixable -> agree_pdb) and 0x006A75D0.
0x00BAA1D0 and 0x00AD0100 now define the spelling their callers bind (renamed; tracker status unchanged, see Moves). Also one of
0x00AD3A10's wrong spellings (`_Rb_tree<long>` copy ctor, bound by 0x00AE7880 only; the spelling stays defined by 0x00513700).

**Home changes.** 0x00942230 becomes the only definition of its ctor (the binder's strong copy retired; comdat-level same body).
The others become pick-any homes of their instance; callers' copies stay (IDENTICAL).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00941FC0 (binder edit above; in no pause file). Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv (4, respell_batch tracker check): 0x00982450, 0x00AE7880, 0x00942230 split_fixable -> agree_pdb, and
0x006A75D0 (CThingFilter_AICreatureHasProperty::operator(), in band, not on B_LIST, no source edit) split_fixable -> agree_pdb through
the table line deleting the `(const CThing&)` stand-in spelling (its only binder was 0x00982450). 0x00BAA1D0 and 0x00AD0100 stay
split_fixable on other binders' stand-in spellings (0x00AD1A00 / 0x00AD54F0 local element names for 0x00AD0100), out of this kit.

**Left.** 0 lines.

## Landing
- Queue subject: `land: five group-2 rows (vector<pair<pair<long,long>,CEngineTextureDecal> > dtor, vector<set<unsigned long> >(n), COptimisedFace copy ctor, GetPBestLeafThing<..., CThingAICreature>, CIsVeryCloseMotionlessCreature ctor) take their PDB spellings on shared headers, 6 rows, 4 tracker moves`
- Body: `Link-first group 2 (account B, B3): each row was a row-local stand-in model while its callers spelt the PDB name and resolved to their own copy. The rows now explicitly instantiate or define the shared-header members under their callers' opt-ins (MATCH / RELOCATION_MATCH, every shared pick-any COMDAT comdat_cmp IDENTICAL); the binder 0x00941FC0 drops its strong same-TU copy of the CIsVeryCloseMotionlessCreature ctor; four callee spellings follow the callees' own selves; one catalog name respelt. Built at ad98352e96.`
