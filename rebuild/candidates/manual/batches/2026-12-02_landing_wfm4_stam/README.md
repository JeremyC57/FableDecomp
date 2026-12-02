# wfm4 landing (2026-12-02): unit STAM — new row 0x0064CCB3 NPlayerGui::CDrawStamina::Draw, the 0x00652FA4 header port, 0x0057A939

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`. Hand-back: `pending/2026-12-01_wfm4_handback/STAM/`. Rulings are in COORDINATOR_RULING.md there.

## Ruling R-WM4STAM-1

Both shortcuts were refused, and the fix was done by hand:
- **Refused:** a relocation-only respell of landed 0x00652FA4 that kept its 6 leaf-referenced NEQ copies (RN-W2B-1).
- **Refused:** NEW alone under the 2026-11-24 decision (a fix was on record).

## Runs

- **HERO** (`..._hero`): 0x0057A939 `CTCHeroStats::GetStartingMaxStamina` moves off its row-local CTCHeroStats_Retail model onto engine/CTCHeroStats.h + CGameDefinitionManager.h + CDefPointer.h + CHeroStatsDef.h. Its self is respelled to the PDB `?GetStartingMaxStamina@CTCHeroStats@@QBEJXZ`. Real test.
- **STAM** (`..._stam`): 0x00652FA4 `NPlayerGui::CDrawQuickAccessIcons::Draw` (F-WM4STAM-3).
  - It is ported onto engine/NPlayerGui_CDrawQuickAccessIcons.h, with `// Flags: /O1 /GS` and no row-text header-class bodies.
  - Its six leaf-referenced pick-any copies are now EQ through add-only per-type speed-body opt-ins (+106 lines): LowerBound x3, bitset<274>::test, vector<CEnginePrimitiveHandle>::erase / resize.
  - The opt-ins are FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER, FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY, FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES and NPLAYERGUI_CDRAWQUICKACCESSICONS_DRAW_DECLS. Placement in the type-completing header was accepted (amends R-WM4SPELL-2).
  - 0x00645292 DrawIcon (self QAE -> PDB AAE), 0x0064546F DrawEffectAtPos and 0x00643CDA GFAnchorToBottomLeft become Option S thin rows of the owner TU.
  - The mis-binding table line `??1?$CIntelligentPointer@VCParticleEmitter...@UAE@XZ 00a01c10` is deleted. Retail keeps 42 separate `jmp 0x00A01C10` stubs; the line was a mis-binding, not a fold.
  - **Catalog:** CompilerFlags `/O2 /Oy /W3 /O1 /GS` on all four rows, applied before the lander (CATALOG_FIELDS.tsv; nf511 / nf512 precedent).
- **NEW** 0x0064CCB3 `?Draw@CDrawStamina@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` (/O1 /Oy-): RELOCATION_MATCH strict, real test (11 scenarios), 0 NEQ on the new table.

## Moves

- 0x0057A939 standin -> agree_pdb.
- 0x00645292 split_fixable -> agree_pdb.
- 0x0064CCB3 is now landed (agree_pdb).
- agree_pdb is now 32,977.

## Judged at landing

- **pk:** 30 findings on the thin rows.
  - 21 are the owner TU's 7 n,n NEQ copies, the same NEQ as in HEAD 0x00652FA4's object: debt under RN-WM4STAM-1 (thin rows are judged against their owner).
  - 9 are ToC2DCoordI EQ_AMBIG, EQ at each address.
  - Owner 0x00652FA4: 7 reach-only NEQ copies, also NEQ at HEAD (debt).
  - pk_findings_judged.txt. The witness stage was run by hand: 17 of 17.
- **Strict:** HEADER_POLICY -> RELOC_IDENTITY on 0x00652FA4 / 0x0064546F, from a subset of HEAD's catalog-label warnings. Ruled no worse (RN-WM4STAM-2); relabel F-WM4STAM-8 queued.
- **pre stale stage:** head/payload.json catalog fields (name / leaf / flags) were synced to HEAD's after the catalog flag change. Source and test were equal.

## Debt and follow-ups

- **Debt:** 4 HEAD-carried pick-any v NoDuplicates pairs for NEW (C2DBoxF 0x0041A7E0, GetPlayer 0x00643D7C, 2DSprite ctor 0x00493AC2, GFToScreen 0x00643BE2).
- **Debt:** the old 0x004365B0 split (R-WFM4-4).
- **Follow-ups:** F-WM4STAM-1 / -2 / -11 (owner ports); F-WM4STAM-6 (24 CTCHeroStats rows still on the row-local model).

## Gates

- **Verifier round 2:** landable; may_land all 6 rows.
- **land_all:** lander 1/1 + 4/4, tracker exactly 2 moves. HERO pk / witness OK. STAM pk judged, witness PASS.
- **NEW stage:** tracker exactly the expected change.
- **purity:** genuine x6.
