# Agent BEH54 (2026-12-07): the behaviour lane after BEH53 (worktree wt_BEH54)

Tools: BEH53's tools/ copied and repointed. New:
- hpol.py: the verify_and_land shared-header policy warnings for one source.
- pk1.sh: pk_all on one object.
- dd2.sh: an objdump diff of our bytes against retail.
- witsim.sh + witness501s_sim.py: land_check post's witness stage on a shadow worktree with the run landed. The simulation copy differs from
  the stock tool in one line, the root (W501_ROOT); it is evidence, not the gate.
No git was run. Every grade, compile, hdrcheck, pk, vtgate and land_check waited on $S/LANDING_IN_PROGRESS. land_check ran with the shim
stripped from PATH.

## Scope 1
### 0x005239CD (manifest row "CThingDeadCreature_SavePersistentState", accepted, module _global): not a function
- It is retail `push esi` at RuntimeSaveEntities 0x005239C0 + 0x0D (`sub esp,24h ; mov al,[esp+30h] ; push ebx ; push ebp ; xor ebx,ebx ;
  cmp al,bl ; push esi`).
- No E8/E9 call or jump targets it, and no imm32 or data pointer holds it (callers.py / immrefs.py).
- It has no landed row and no catalog line.
- RuntimeSaveEntities' only callers are 0x005253A9 / 0x005253B7 (SaveThings, uTM).
- The landed 0x00523790's header comment "Callers: 0x005239CD" means 0x005239C0; uER corrects that comment.
- Lead for the coordinator: retire it as a boundary artefact (boundary-overrides), not a row. Not deleted here.

## Runs (land_scripted format, runs/<run>/; each has README.md, RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, EXPECTED_MOVES.tsv, logs/, evidence/)
| run | rows | what | table | T3_PULL | moves |
|---|---:|---|---|---|---|
| uMO | 3 | 0x006F92A0 / 0x004FBDE0 / 0x009B08C0 ported onto the shared stream / file / class headers; the made-up non-virtual stream dtor retires | 1 delete | none | none |
| uER | 3 | 0x00523790 / 0x005237F0 / 0x00523910 re-ported onto NThingManager_CEntityRuntimePersistence.h (R522_7); the made-up CEntityScriptArray resize retires | 1 delete + 1 HAND rewitness | none | 0052c6a0 split_fixable → agree_pdb |
Held:
- uGP (0x0099ABD0, held/uGP): R41-1 census, RULINGS_NEEDED.
- uCZ (0x00A3ABE0, held/uCZ): RELOCATION_MATCH + PASS, and it fixes the owner's ??_7CCompressorZlib@@6B@ (GATE2 OK). Held because the census of the 30 row-local CCompressorZlib / _Retail TUs was not run (context); see HELD.tsv.

Queue: NAME_FIXES_QUEUE line 14246 (the three QAE dtor emitters) is retired by uMO, and 14247 (the CCompressorZlib model) by held uCZ once its census is clean. The other PRIORITY beh54 lines are listed in HELD.tsv.

## Landing order
uER and uMO are independent: no shared rows, and only uMO changes headers.
1. uER: apply HAND_TABLE_CHANGES.tsv after the land (the uTM precedent). witsim with 00bec8d0 as an extra row reproduces that rewitnessed line from
   00bec8d0's leaf (1 of 1).
2. uMO: after the ruling on its CDiskFileWin32 vftable slot 7 (R53-2 form). Do not apply the derived `?GetPosition@CDiskFileWin32` slot line.
- land_check pre: the stock pre stops at holds on both runs, because there is no BEH54 claim line. The no-claim copy passes on both.
- Held uCZ also has the T3 lines nf320 / nf321 (held/uCZ/T3_PULL.tsv). With those pulled, the copy passes.

## Gate notes / recipes (for GOTCHAS)
- The witness stage can be run before landing. witness501s.py hard-codes R = /home/user/FableDecomp, so a shadow worktree alone does nothing: it compiles
  HEAD sources against HEAD's table. witness501s_sim.py differs only in that line (`W501_ROOT`). witsim.sh builds the shadow: rows/, tests/ and HEADERS/
  copied in, self_symbols from SELF_SYMBOLS.tsv, TABLE_CHANGES + HAND applied. Check the xr JSON shows the new leaf relocations before trusting control.
- trk_sim.json is shared by every run: run trksim2 and then witsim for one run back to back.
- engine/CDiskFileWin32.h makes GetPosition inline unless ANIMATION_EVENTS_LOAD_PASS29 / TGA_DISK_POSITION_PASS29 / CGAMEPLAYERINTERFACE_CTOR is set,
  while retail's slot 7 is out of line (0x0099ABD0). at least 25 landed objects carry the inline copy (a lower bound: Option S thin rows that include those owners were not counted). Use the out-of-line macro in new CDiskFileWin32 TUs.
- An inline ~CDiskFileWin32 emits a header-implicit ~CAFile copy, NEQ at the folded 0x0099A300. FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY avoids it; the grade
  then prints WARN RELOC_NAME (the folded label).
- A bool from a 1-bit unsigned bitfield: retail `and / cmp / sete` is `field == 1` (FableWin's debug body shows `cmp ecx,1`). A plain bool conversion
  gives `shr / and`.
- A table delete needs an object-level census of emitters, not a source grep. census.sh + censcan.py over every source naming the class: uER's
  `?resize@?$CArray@E@@QAEXIABE@Z` had a second emitter (0x00BEC8D0), so it became a rewitness.

## Headers edited (uMO only; add-only): engine/CMapInfo.h, CRegion.h, CWorldMap.h, CDefinitionManager.h
- None is in BRIEF_DEF46's set.
- That set is DEF45's = DEF44's = DEF43's (engine/CCategory.h) + DEF41's (stlport/fable_containers.h) + earlier ones: the def-class headers
  (CDefClassBase / CSubDefClassBase / CParentDefClassBase / *Def.h), the NUISystem headers, CCountedPointer.h, CTCHeroExperience.h, CTCInGameMenu.h and
  CTCInventory*.h.
- CDefinitionManager.h is not a *Def.h class header. What I ran: a grep of every BRIEF_DEF*.md for CMapInfo, CRegion, CWorldMap and CDefinitionManager, which finds 0 briefs naming any of them. I read the "Header set" lines only as far as DEF29.
- uMO's CDefinitionManager COMPILE_BODY retypes CompiledFileName as CWideString: same offset and size, in a nested branch that keeps every existing line.
- CWorld.h / CThingManager.h (BEH's) were not touched. uER and uCZ change no header.

## Not attempted (context): HELD.tsv
0x004AFB00 / 0x004C7CF0 (R522_7), BEH50's eight vftable leads, the 0x00859A20 FinishAction callers, the older PRIORITY beh54 lines, the scope-4 leads and
the pool.
No background job is left: every census, grade and land_check was mine and has ended. No git was run.
