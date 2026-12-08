# Run oncreate (DEF61, D60-6): 0x00582944 CTCInventory::OnCreate onto the shared headers

D60-6 (`batches/2026-12-08_landing_def60_inv/AGENT_DEBT.tsv`): the row's last release, of the creature sub-def at 0x005829BD, is
`dec [edi+4] ; jne` with no null test and no zero store. DEF60 kept a local model with a destructor-less CDefPointer specialisation and a
hand-written release, because no engine/CDefPointer.h release seemed to emit that. Its evidence was a synthetic probe that never compiled
the row itself.

## Finding
The release is the ordinary null-testing CDefPointer destructor. The pointer is dereferenced before it (`push [edi+78h]`, 0x0058299C,
`SetPDef(p_creature_def->Inventory)`), and VC7.1 then drops the destructor's null test and its dead zero store on the dying local. Two
compiles show it:
- probe/pA_generic_dtor.cpp: HEAD's own row, with the destructor-less specialisation replaced by the generic `if (Object && --RefCount == 0)`
  destructor and no hand release, is EQ at 137 bytes.
- The shared-header port below is EQ too.
The temporary def pointer's release (0x00582989) keeps its test, because nothing dereferences it in between.

## Row (rows/00582944.cpp)
- It takes 0x00591E8C's CTCInventory define set (complete class, PASS22) and the base's ONCREATE opt-in (OnCreate / SetPDef, PDB spellings).
- CThing::GetPBaseDef() supplies the by-value def pointer copy at ParentThing +0x70.
- engine/CCreatureDef.h (DIALOGUEVOICES + SCREENINVENTORIES, STATGETTYPENAME) supplies `Inventory` at +0x78.
- CPlayerGui::Get() and NHeroInformationScreens::CManager::RegisterScreen come from the shared headers (NF300 reference form).
- GetSubDef<CCreatureDef> uses the shared template with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE (0x0066BC10's device). The visible
  out-of-line body tells VC7.1 the sub-def slot does not escape, so it stays in edi across the later calls, as in retail.
- The precedent is the landed CTCInventoryQuests::OnCreate 0x0061A6A0.
- +0x1CE is CTCInventory::QuickAccessFlashState (Ego_r layout). The local model's name for it was QuickAccessAssignPending.
- The self is unchanged (`?OnCreate@CTCInventory@@UAEXXZ`). The test is unchanged: a standalone behaviour model.

## Tables
- TABLE_CHANGES.tsv deletes two stand-in lines with witness 0x00582944: `?OnCreate@CTCInventoryBase@@QAEXXZ -> 0x005C0121` and
  `?SetPDef@CTCInventoryBase@@QAEXJ@Z -> 0x005BDB4D`. The row now emits the PDB spellings, and both of those (symbol, target) pairs are
  already in the table. There are no add lines.
- relabel / HAND_TABLE_CHANGES / CATALOG_CHANGES / T3_PULL: none. SELF_SYMBOLS: one line (unchanged self, recorded for the port).

## Gates (evidence/)
| gate | result |
|---|---|
| grade non-strict / strict | RELOCATION_MATCH, test PASS, both modes. HEAD strict was HEADER_POLICY (7 SHARED_HEADER_AVAILABLE warnings) |
| relsym | 1 object, 0 problems |
| pk_all | new: 1 EQ, 25 NOADDR, 0 NEQ. HEAD: 1 NEQ, its strong 27-byte stand-in `??$GetSubDef@VCCreatureDef@@...` at 0x00485815. The port's pick-any copy of that symbol is EQ (162 bytes), so a NEQ copy leaves the link. The other gained COMDATs are NOADDR CDefPointer / CThing inline copies; there is no `??_G` / `??_E` |
| purity | genuine (HEAD and new) |
| ppcheck | same |
| witness | no add lines; 0 of 1 rows miss a pair |
| land_check pre | stops at the DEF61 claim (the coordinator's); lcrest PASS |
| tracker | exactly EXPECTED_MOVES.tsv: 0x005C0121 split_fixable -> agree_pdb (its stand-in binding goes) |

Not in this run: the held derived slot lines of the CTCInventory self flips (landing_def57_tc / def58_ca DERIVED_TABLE_CHANGES_held.tsv),
and 0x005907A6 / 0x00591E5E (ConstructScreen / ConstructScreenPC). They are outside D60-6.
