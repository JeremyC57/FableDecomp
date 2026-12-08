# statbar (NFB8, acctB_b12b9): CStatBar's static drawers on engine/NPlayerGui_CStatBar.h, one spelling per address

**Serves B's 0x00645853 `?DrawStatBox@CStatBar@NPlayerGui@@KIX...`**, the protected static __fastcall overload. After this run it has
one bound spelling, the PDB one, and no landed object references the two made-up public static (SIX) spellings. The run also gives A's
0x00646A46 its one PDB spelling. No B address is touched: B's row, its self and its catalog label are B's to set when it lands.

| row | change |
|---|---|
| 00645ce9 NPlayerGui::CStatBar::DrawStatBox (virtual, MAE; self unchanged) | Full port onto engine/NPlayerGui_CStatBar.h / NPlayerGui_CStatBase.h: GuiDef +4, PrimitiveHandles +0x30, Effects +0x3c, OldEffectIndex +0x5c. Also the shared CPlayerGuiDef (StatBoxMaxWidth / StatBoxMiddleGraphic / StatBoxLeftOffset / StatBoxRightOffset / StatBoxEndGraphic / StatUpdateEffectOffset), CGraphicDataBank (GetGraphicMaxWidth / GetGraphicMaxHeight, +0x5c / +0x60), CIntelligentPointer (CTOR_OUTOFLINE / ASSIGN_OUTOFLINE / COMPARE_NULL_INT: the CDrawStamina 0x0064CCB3 idiom), CParticleEmitter, CParticleEmitterManager, CRightHandedSet, CFontBank and CDisplayManager. Parameter names follow the landed CCrimeStatBar override 0x0064619F. The local CStatBar / CStatBarDef / CPlayerGuiDef / CRetailVector models are dropped. The callee is now the KIX spelling. |
| 00646a46 NPlayerGui::CStatBar::DrawStatBoxWithText (public static, SIX) | **Self inserted** (there was no self_symbols line; the catalog label `NPlayerGui::CStatBar::DrawStatBoxWithText` was already right, so relabel.tsv is empty). Ported onto the shared header: the local CStatBar, std::vector, CPlayerGuiDef, PeekGuiDef, C2DVector, CRGBColour, CFontBank, C2DExtentsI and CDisplayManager are dropped. The callee is now the KIX spelling. |
| 007e5680 CTCBetting::DrawPreparePrimitivesForRendering (self unchanged) | Calls `NPlayerGui::CStatBar::DrawStatBoxWithText` through the header, which resolves to the 0x00646A46 self. The width argument is the def's `StatBoxGoldGraphic` +0x2E8 (both PDBs; the comment's "StatBoxWidth" was descriptive). The local CHandleVector, C2DVector, C2DExtentsI, CDisplayManager, CEnginePrimitiveHandle, CPlayerGui and CPlayerGuiDef are dropped. |
| 005ea400 CTCTavernGame::DrawBetAndMoney (self unchanged; **the second binder of the free spelling, found by the census**) | Same as 007e5680. |

## Name evidence
- 0x00645853: Ego_r.pdb + FableWin.pdb 0x02100D3B `?DrawStatBox@CStatBar@NPlayerGui@@KIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N44@Z`
  (protected static __fastcall). B's differ source carries the same Leaf.
- 0x00646A46: Ego_r.pdb + FableWin.pdb 0x02100BC5 `?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...JE_N@Z` (public static __fastcall).
- Retail callers: 0x00646A46 is called from 0x005EA490 / 0x005EA57C / 0x005EA61F (0x005EA400) and 0x007E5724 / 0x007E5799 (0x007E5680).
  0x00645853 is called from 0x00645D12 (0x00645CE9) and 0x00646A67 (0x00646A46). This run ports every A caller of both.

## Header (HEADERS/engine/NPlayerGui_CStatBar.h, add-only; HEADERS/ mirrors rebuild/include/, the w23 DEF59 layout)
New opt-in **`FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW`**. It declares only, with no layout change:
- the public `static void FABLE_FASTCALL DrawStatBoxWithText(...)` (0x00646A46);
- the protected `static void FABLE_FASTCALL DrawStatBox(..., bool, bool, bool)` (0x00645853, the overload of the protected virtual).

The block ends in `protected:`, as the members below it are. **B's 0x00645853 needs this same declaration**: it can define the
macro, then define `NPlayerGui::CStatBar::DrawStatBox` on the header.

The size assert is `FABLE_STATIC_ASSERT_AT(21, ...)` (pinned), so moving it does not change its typedef name. The header has no other assert.
- evidence/HDRCHECK2.txt: default and the 4 existing macros =same; only the new macro =DIFF.
- evidence/INCLUDERS_PP.txt: every landed includer (24 sources, transitive through NPlayerGui_CAutoPickupBar.h, CCrimeStatBar.h and
  CMultiStatBar.h) preprocesses identically with and without the overlay.

## Gates (evidence/)
- **Grades:**
  - GRADE_head_*: all 4 RELOCATION_MATCH PASS non-strict, strict HEADER_POLICY.
  - GRADE_new_*: **00645ce9 and 00646a46 RELOCATION_MATCH PASS strict and non-strict**. Their only warning is HEAD's RELOC_NAME on the local
    `g_pGameUI` view of 0x013B8790; see DEBT.
  - 007e5680 and 005ea400 RELOCATION_MATCH PASS non-strict, strict HEADER_POLICY as HEAD. Their warnings drop from 10 to 4 (CBettingDef,
    CDefPointer, CDefClassBase, CTCBetting) and from 7 to 1 (CTCTavernGame).
  - GRADE_after_* (sandbox with the tables and the header applied): the same.
- **Symbols and pk:**
  - RELSYM: 1 problem, the same as HEAD (007e5680's stand-in `FindRef_GetSubDef_0`).
  - pk_new / PK_MAIN, against the worktree and main tables: no new NEQ, no EQ change. 007e5680's one NEQ (`?GetSubDef@CDefClassBase@@QAE_N...CBettingDef` 0x007E5820) is HEAD's.
  - 00645ce9 has 11 NOADDR against HEAD's 7. The extra four are pick-any COMDAT copies of inline helpers with no bound retail address: the
    C2DVector copy, + and +=, the CIntelligentPointer ==0 / !=0 / Get, and vector [] / begin.
- **Other checks:**
  - PPCHECK: 4 same. VTGATE2 / vtmi: GATE2 OK, new and HEAD. PURITY: genuine / genuine (4).
  - No included header adds an optimize pragma (preprocessed count = the row's own).
- **CENSUS** (36 landed sources naming DrawStatBox / CHandleVector / NPlayerGui_CStatBar.h, compiled, 0 CLFAIL):
  - SIX vector: only 00646a46. SIX CRetailVector: only 00645ce9. Free YIX: only 007e5680 and 005ea400.
  - The virtual MAE: defined by 00645ce9, used by 0064619f. All 4 users are ported here.
- **TRACKER_statbar.txt:** exactly 2 moves.
  - 00645853 split_unknown -> agree_pdb (B's address; status only).
  - 00646a46 split_fixable -> agree_pdb.
- **land_check:**
  - None of the 4 rows is in UNMATCHED_ROWS.tsv.
  - land_check pre stops at the claim, which is the coordinator's step.
  - lcrest **PASS with `REL=nf311`**: this run *is* the port that T3_PORT_QUEUE line `nf311 0x00646A46` asks for ("binder 0x007E5680 passes an
    AAUCHandleVector@@ stand-in for the PDB std::vector"). The coordinator lands it with `--release-t3` (nf311, 0x00646A46 line only).
    The T3 line `nf306 0x007E5820` names 0x007E5680 only in its reason column. It stays open: the stand-in GetSubDef is kept (DEBT.tsv).

## Tables
- SELF_SYMBOLS.tsv: **1 insert**: 00646a46 `?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...JE_N@Z` (RELOCATION_MATCH).
- TABLE_CHANGES.tsv: **3 deletes + 1 add**.
  - delete `?DrawStatBox@CStatBar@NPlayerGui@@SIX...AAV?$vector...JE_N44@Z 00645853` (witness 00646a46)
  - delete `?DrawStatBox@CStatBar@NPlayerGui@@SIX...AAU?$CRetailVector@VCEnginePrimitiveHandle@@@@...JE_N44@Z 00645853` (witness 00645ce9)
  - delete `?DrawStatBoxWithText@@YIX...AAUCHandleVector@@...JE_N@Z 00646a46` (witness 007e5680)
  - add `?DrawStatBox@CStatBar@NPlayerGui@@KIX...JE_N44@Z 00645853` (witness 00646a46)
- Kept: `?DrawStatBox@CStatBar@NPlayerGui@@MAEX... 00645ce9 0064619f` (the virtual; it equals the 00645ce9 self).
- relabel.tsv: empty.

## RESULTS.tsv
In RESULTS.tsv, `new` is each row's own self symbol; each one is checked as defined (T) in its new object. Callee respells are written in `reason`.

## Tests
HEAD's tests are kept unchanged. All four are self-contained models that do not include the row, and they PASS.
