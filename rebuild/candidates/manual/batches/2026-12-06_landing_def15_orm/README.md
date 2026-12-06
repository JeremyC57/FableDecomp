# Landing DEF15 (2026-12-06): COpinionReactionManagerDef::Transfer (T3 nf311 binder port) and its two TransferMap owners

| record | rows | kind |
|---|---|---|
| this (orm) | 0x00679740 `?Transfer@COpinionReactionManagerDef@@UAEXAAVCPersistContext@@@Z` off its row-local CPersistContext / map / vector / list stand-ins onto engine/COpinionReactionManagerDef.h + engine/CPersistContext.h (`PRIORITY def16`); TABLE_CHANGES deletes its 13 made-up binding lines | port |
| `..._def15_orm2` | owners 0x0045DEE9 / 0x004ECD36 `??$TransferMap<...>`: strong `template<>` specializations re-authored as explicit instantiations (pick-any) of the shared body, symeq-identical to HEAD (8aa1b99f89b8 / 953b9de170ba), so they link beside 0x00679740's pick-any instances (GOTCHAS nf135) | port x2 |

Coordinator checks: no header changed. land_check pre PASS; the first land landed 0x00679740 and applied the 13 deletes but held both owners
(recheck: their `// Leaf:` was the landed truncated `...QAEXAAV?$map@` prefix, which the lander's leaf check rejects); I re-ran them as
`orm2` with the full self symbol as leaf (ruling 2): pre PASS, land 2, 0 held. Tracker over both exactly the 12 expected moves (six
split_fixable -> agree_pdb, 0x0067D6B0 / C020 / C110 / C200 split_unknown -> agree_std, 0x0067BFB0 / 0x0067B820 split_unknown -> standin;
agree_pdb 33,485, agree_std 5,468); pk 0 NEQ x3; witness OK. 4 derived binder lines applied (three GFSerialiseMapBinaryOut, the 0x0067D6B0
TransferVectorOfSubComponents leaf); 5 not applied (their targets' selves still carry row-local spellings: follow-ups below). T3 nf311:
six lines naming binder 0x00679740 closed (T3_CLOSED.tsv); the 0x004ECD6B line stays (NAME_FIXES 6).

## Rulings on RULINGS_NEEDED.tsv
1. **The trailing `#pragma optimize("s", on)` in 0x00679740 is accepted.** It changes none of the row's own bytes; it makes the five
   TransferMap pick-any COMDATs the TU also emits equal the /Os owner bodies (symeq), so a link can pick either copy. Without it they are
   56-byte /O2 copies, NEQ at a table address (NF532-4). Landed rows already use `#pragma optimize` where retail compiled /Os.
2. **Owners take the full self symbol as their leaf** (the lander requires it; the 26 other rows that keep the truncated prefix are queued for
   the same change when they are next touched).
3. **The one-argument `??$Transfer<T>@CPersistContext` spelling is accepted** for 0x0067BFB0 / 0x0067B820 (TLC's one-argument template,
   the convention 81 landed rows use). Their selves are still descriptive stand-ins, so the derived lines were not applied; respelling those
   selves is `PRIORITY def17`.

Follow-ups (`PRIORITY def17`): 0x0067C020 / 0x0067C110 / 0x0067C200 selves still compile row-local map stand-ins; 0x0067BFB0 / 0x0067B820
selves to the one-argument Transfer<T> (0x0067B820 needs a CReactionFrequencyTraitsArray.h opt-in for CPersistTraits TransferBinaryIn/Out);
0x004ECD6B `WriteState_004ecd6b` to its PDB GFSerialiseMapBinaryOut spelling; the 26 strong `template<>` TransferMap rows. Held
(HELD.tsv): 0x0062CBB0 (unnamed byte global 0x013B83C4, 0x0052B270's two bound spellings, CQuakeWorld::GetRandom undeclared, needs
CThing-family headers), 0x0062A180, 0x013B8A98 / 0x013B8AAC (five-run plan in AGENT_NOTES.md), the R1 follow-up.

Worktree HEAD at hand-back 619989759f; landed on 619989759f.
