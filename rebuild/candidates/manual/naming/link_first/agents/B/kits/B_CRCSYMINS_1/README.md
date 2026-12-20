# B_CRCSYMINS_1: CCRCSymbolMap::AddSymbolDirty 0x00A385A0 and CVectorMap<unsigned long, long>::Insert 0x009B7A50 leave their row-local models for the shared headers, so every caller binds vector<pair<unsigned long, long> >::_M_insert_overflow 0x009B61F0 by one spelling

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_CRCSYMINS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at bc70f251be. Gated at 963fea16ee.
**REVIEW** (binder ports of row-local class / std models onto the shared headers; no header edit).

**Problem.** 0x009B61F0 `?_M_insert_overflow@?$vector@U?$pair@KJ@std@@V?$allocator@U?$pair@KJ@std@@@2@@std@@IAEXPAU?$pair@KJ@2@ABU32@ABU__false_type@2@I_N@Z`
(STLport protected member, `__false_type`) is bound by that spelling from 0x009AFB90 (CDefinitionManager::LoadBinaryDefinitions, shared headers),
0x009B7A50 and 0x00A397D0, but CCRCSymbolMap::AddSymbolDirty 0x00A385A0 was a row-local model (local CCharString, CBase, pair, vector, set,
CVectorMap, CCRCSymbolMap) with same-TU noinline stand-in bodies, and bound it as a public `__true_type` member (`QAE...ABU__true_type@2@`):
two spellings on one address, group 2 split_unknown. The same model bound set<unsigned long>::insert 0x00514C10 by a stand-in
`?insert@?$set@...U_Rb_tree_iterator@std@@...` spelling. 0x009B7A50 (CVectorMap<unsigned long, long>::Insert) kept the right spelling but on a
row-local model whose stand-in _M_insert_overflow body made its pick-any copy of that symbol DIFFERENT from retail / the self (comdat_cmp).

**Rows (2, both binder ports; no self respell, no header edit).**
- 0x00A385A0 CCRCSymbolMap::AddSymbolDirty (spelling unchanged, FableWin.pdb + Ego_r.pdb): onto engine/CCRCSymbolMap.h (its existing
  FABLE_RETAIL_CRCSYMBOLMAP_ADDSYMBOL_PASS32 class model: CBaseClassNonCopyable base, CVectorMap<unsigned long, long> SLONGMap,
  std::set<unsigned long> NamesUsed, CheckForDuplicateSymbols; sizeof 0x24), engine/CVectorMap.h (FABLE_RETAIL_CVECTORMAP_INSERT + INSERT_KEYVALUE +
  INSERT_VALUE_TYPE, the opt-ins of the landed inlined caller 0x009AFB90), fable_string.h (FABLE_RETAIL_CCHARSTRING + GETCRC_INLINE: Ego_r
  `?GetCRC@CCharString@@QBEKXZ`, its out-of-line copy 0x00404310 is EQ to retail), engine/CCRC.h, stlport/fable_containers.h. Body:
  `if (CheckForDuplicateSymbols) NamesUsed.insert(name.GetCRC()); SLONGMap.Insert(name.GetCRC(), value);`. RELOCATION_MATCH (as at HEAD),
  pk_all NEQ 0 (its _M_insert_overflow, GetCRC, GetLength, GetAsCharArray, operator new copies EQ to retail). The header's real STLport
  _M_insert_overflow body gives the same register forwarding the stand-ins were fitted for. Callees now spelt: `_M_insert_overflow` IAE
  `__false_type` (0x009B61F0), `?insert_unique@?$_Rb_tree@KKU?$_Identity@K@std@@...` (0x00514C10, through the inline STLport set::insert), data
  `?NullChar@CCharString@@1DB` (0x0129AAF4, the spelling five landed CCharString rows bind; was the invented `?g_emptyLiteral_0129aaf4@@3QBDB`).
  LEAFEQ through the three HAND pairs (logs/HAND.tsv).
- 0x009B7A50 CVectorMap<unsigned long, long, CKeyPairCompareLess<unsigned long, long> >::Insert (spelling unchanged, FableWin.pdb): onto
  engine/CVectorMap.h (same three opt-ins) + stlport/fable_containers.h, one explicit instantiation of the member. RELOCATION_MATCH (as at
  HEAD), LEAFEQ (copy row, HAND `sp sp -`), its _M_insert_overflow copy now EQ to retail 0x009B61F0.

**Shared pick-any copies (comdat_cmp).** New 0x00A385A0 object vs 0x009AFB90 (HEAD, /Gr): 20 shared, 0 differ; vs the self 0x009B61F0: 10 / 0;
vs the ported 0x009B7A50: identical _M_insert_overflow. At HEAD, 0x009B7A50's copy was DIFFERENT (stand-in body); the port removes that debt.
No row-local class model remains in either row. Their behaviour tests are self-contained copies of the old shapes and are left unchanged.

**Names.** grep -F of full spellings in egor / fablewin / egod_carved: AddSymbolDirty 1 / 1 / 0, Insert 0 / 1 / 0 (proven, unchanged). The self
spelling of 0x009B61F0 is in no set (PDBs are Dinkumware): DESCRIPTIVE.tsv adds it (`one-source:caller-binding`); the self row itself is not
edited. Old spellings `QAE..__true_type` _M_insert_overflow and the stand-in `?insert@?$set@...` had 0x00A385A0 as their only binder:
TABLE_CHANGES deletes both (definer_check 0 kept).

**Link items cleared (group 2 wrong binding).** 0x009B61F0 (split_unknown; every binder now on the one IAE `__false_type` spelling).
0x00514C10 (out of band, binding target only, not edited) loses the stand-in spelling; its status is unchanged (other spellings remain).

**Home changes.** None (0x009B61F0 stays the pick-any home; no copy retired, no strong home added).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A385A0 and 0x009B7A50: in band, not on B_LIST (binder / copy rows the
on-list 0x009B61F0 needs). Out of band: none edited (0x00514C10 is a binding target only; in no pause file). No row in any pause file.

**Moves.** EXPECTED_MOVES.tsv: 0x009B61F0 split_unknown -> agree_descriptive (the build predicts agree_std; the DESCRIPTIVE line makes it agree_descriptive).

**Left.** 0 lines.

## Landing
- Queue subject: `land: CCRCSymbolMap::AddSymbolDirty 0x00A385A0 and CVectorMap<unsigned long, long>::Insert 0x009B7A50 move onto the shared headers so every caller binds vector<pair<unsigned long, long> >::_M_insert_overflow 0x009B61F0 by one spelling, 2 rows, 1 tracker move`
- Body: `Link-first group 2 (account B, B2): AddSymbolDirty's row-local model bound _M_insert_overflow as a public __true_type member and set::insert by a stand-in name, splitting 0x009B61F0; it now builds on engine/CCRCSymbolMap.h + CVectorMap.h + fable_string.h (existing opt-ins), binding the protected __false_type member and _Rb_tree::insert_unique. CVectorMap<unsigned long, long>::Insert leaves its local model, so its _M_insert_overflow copy is identical to retail. Both RELOCATION_MATCH, LEAFEQ, no header edit; one descriptive one-source:caller-binding name. Built at bc70f251be.`
