# runs/pe (DEF30, BRIEF_DEF30 scope 3): NUISystem::CMenuEntry::ProcessEvent 0x0053D200 port (1 row; land after nf, ss)

| row | self (unchanged; Ego_r ui_menu_entry.obj 10 + FableWin) | was |
|---|---|---|
| 0x0053D200 (401 B + 4-entry jump table) | ?ProcessEvent@CMenuEntry@NUISystem@@UAEXW4EEvent@2@@Z | a row-local model: 156 VSlot stand-ins, made-up globals g_IgnoreInputDelay / g_LastInputTime / g_PendingList, descriptive OnSelected / OnUnselected for slots 156 / 155 |

- Port onto engine/NUISystem_CMenuEntry.h, NUISystem_CList.h (PASS22 GetPreviousSelected), NUISystem_CManager.h (GETRESTORING, GetMouseDisabled
  slot 11), NUISystem_CUIDef.h (PCStyle +0x221, PartOfListTree +0x20A), CDefPointer.h, GFGetTime.h; the shape follows the landed CList::ProcessEvent
  port 0x0053673B. Slots 155 / 156 are GoForward / GoBackwards (Ego_r + FableWin; RIGHT / SELECT go forward, LEFT / BACK go backwards).
- **Header (add-only, HEADERS/ + HEADERS.diff):** engine/NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS`, nested in GETACTIONS
  (slot order): the ProcessEvent override (public), GoForward / GoBackwards (protected, MAEXXZ, slots 155 / 156), and a top-level
  `extern double g_MenuTimer;` (0x013B8AA0, the spelling the landed GoForward row binds; descriptive: DESCRIPTIVE_NAMES.tsv) with an #error guard
  when defined without GETACTIONS. Declarations only. hdrcheck2: default and every existing macro `=same`, the new macro DIFF
  (evidence/HDRCHECK2.txt); the static assert is pinned AT(90). Includers: 48 landed rows preprocess identically (evidence/PPINCLUDERS.txt).
  NUISystem headers are the DEF set; BRIEF_BEH36 (BEH35 / 34 / 33 / 32 chain) names no NUISystem header.
- Shape: the parent list is named once through a conditional over the type test; spelling the && chain on PParent itself re-reads it into eax
  and copies it to ecx where retail loads ecx (two spellings tried).
- Grades: strict headers + leaf RELOCATION_MATCH PASS, no warning; HEAD strict HEADER_POLICY. HEAD's test kept (PASS).
- pk_all v HEAD: 0 NEQ, no gained copy at a table address. relsym 0 problems (g_MenuTimer, GForceProcessing, GPreviousSelected are bound; slots by
  vftable). vtgate: no vftable. ppcheck same.
- TABLE_CHANGES: 3 deletes, the made-up globals witnessed by 0x0053D200 (text census: no other landed source spells them).
- EXPECTED_MOVES (gen/trkruns.sh after nf + ss + pe v after nf + ss): 1 move (0x013B8AA8 -> agree_unverified). 0x013B8AA0 stays split until GoBackwards
  0x0053DDD0 drops ?LastMenuTime_013b8aa0@NUISystem@@3NA; 0x013B8A98 stays split (other rows' made-up spellings).
- The tracker with DESCRIPTIVE_NAMES' ?g_MenuTimer@@3NA line added to descriptive_names.tsv gives the same single move (x/trk_dn).
- The header's comment was reworded after the grade ("likely a file static"); code identical, hdrgate / includers re-run on the final header.
- No derived slot line: no landed row emits the CMenuEntry vftable with this opt-in.
- land_check pre: stops at the claim check (coordinator); lcrest PASS. Catalog flags.
