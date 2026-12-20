# VERIFY20: 20 sample addresses (and 6 more) checked by hand against the raw evidence (RP1, 2026-12-20)

Checked against: the row source in wt_census, the census pairs of each caller, the exe bytes, the RTTI manifest, the three PDB name sets, the Ego_r object proc order, reloc_bindings.tsv and link_probe2. "Tool" is the EVIDENCE.tsv proposal.

| # | address | recipe | tool proposal | verdict | why |
|---|---|---|---|---|---|
| 1 | 0044fc9d | R1 | `??_GCCombatAbilityStrafingData@@UAEPAXI@Z` | right | Slot 0 of the CCombatAbilityStrafingData vftable 0x012324AC only. Three byte-identical bodies in a row (0x0044FC80 / 9D / BA) each own a different derived table, all carrying the base's `??_G` today. The spelling is in FableWin. Ego_r object order alone would have said `??_ECCombatAbilityData`: order cannot split twins, which is why R5 refuses twinned addresses. |
| 2 | 00a211e0 | R1 | `??_ECSBIAgents@@UAEPAXI@Z` | right, one caveat | Slot 0 of CSBIAgents 0x0129CC94; 75 bytes with the flag-2 branch, so vector form. The symbol map says `??_G` from the donors. The kind needs a look by main. |
| 3 | 00655164 | R1 | `??_G?$CIntelligentPointer@$$CBVCThingPhysical@@@@UAEPAXI@Z` | right | RTTI slot 0; the neighbours 0x00655145 / 0x00655180 are the same instance's agree_pdb ctor and operator=; map P1 vt agrees; in FableWin. The self is a free function, so the kit is a port (tool says so). |
| 4 | 00c6d350 | R1b | `??_GCSalRenderPanDelay@@UAEPAXI@Z` | plausible, correctly low | Slot 0 of table 0x012BED7C, stored by 0x00C6CA20 (agree_descriptive ctor) and 0x00C6CAC0. No PDB or RTTI in GameCODA; the class name is the SDK's. Tool confidence "low". |
| 5 | 00dd1f20 | R1b | `??_GCQ_OrchardFarmRaidScript@NScript@@UAEPAXI@Z` | right | Slot 0 of 0x012DAF78, stored by the agree_pdb ctor 0x00DCC040; Ego_r register_scripts.obj has the same class's `??_E` between Alloc 0x00DD1EF0 and the next proc, equal size. The lane spells scalar-form bodies `??_G`. |
| 6 | 004e787c | R2 | `??1CTextureMorphs@@QAE@XZ` | right, twin caveat | Only caller 0x004E7822 is `CPersistContext::Transfer<CTextureMorphs>` and binds this FableWin spelling. 53 byte-identical bodies exist, so the bytes prove nothing; the caller is the witness. |
| 7 | 00806ae0 | R2 | `??0CTargetPoint@NPlayerTargeting@@QAE@ABV01@@Z` | right | Caller 0x008092D0 binds it (FableWin); neighbours 0x00806C00 / 0x00806C80 are CTargetPoint helpers. A second caller 0x00809970 binds a made-up `CElement28_00806ae0` and joins the kit. |
| 8 | 0065d691 | R2 | `??$?8VCThing@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@0@Z` | name plausible; tool was over-confident, now fixed | One caller binds it. But 0x0065D6B6 and 0x0065D6DB are byte-identical and carry the same stand-in: this is the template-twin shape, and the ruling asks for the element run and label_trust. The first cut said "high"; the tool now says "medium" with a twin note on such rows. |
| 9 | 00a059e0 | R3 | self stays `?SetDefaultRenderStates@CRenderStateManager@@QAEXXZ` | right | In Ego_r and FableWin, Ego_r lib_render_state_manager.obj order, map P1. Caller 0x00A07900 uses a local `CRenderStateManager_Methods`; the fix is that caller. |
| 10 | 00437ff0 | R3 | self stays `?ClearTargetingHighlight@CPlayerGui@@QAEXXZ` | right | 11-byte forwarder (`mov ecx,[ecx+1F0h]; jmp`). Ego_r player_gui.obj order gives this name with equal size. Caller 0x005EC0F0 binds `?OpenGameUI@CPlayerGui`, which no row defines. |
| 11 | 0071dbd0 | R12 | `?AddCompositeTexture@CTCHeroMorph@@ABEXW4EHeroMorphType@@MAAV?$CVectorMap@JVCTextureLayer@...` | right after a fix | The first cut said "unify the caller to the self". Both were wrong: Ego_r and FableWin hold one `AddCompositeTexture@CTCHeroMorph`, private, with a CVectorMap parameter. R12 was added because of this row. |
| 12 | 0042ab01 | R3c | callers respelled to the `_List_base` ctor | wrong kind | Caller 0x005953E2 binds `??0list<CActionParam*>` to this address. Retail inlined the list ctor and called the base ctor. That is an inlining difference in the caller's code, not a spelling. Hand. |
| 13 | 0069c740 | R11 | none (hand) | right | Self returns `PAU?$pair`, the caller's header copy returns `PBU?$pair` from a const member. One is wrong; a tool cannot say which. |
| 14 | 00ca02b0 | R10 | none (hand) | right to stop | libvorbis `local_book_besterror`. Self and caller agree on `_..@8`; the probe has it unresolved from the row itself. The neighbours are `@name@N` fastcall, and the map's library candidate is `@local_book_besterror@8`. A decoration question. |
| 15 | 00512e60 | R8c | `??$GetDef@VCSoundThemeDef@@@CDefinitionManager@@QBE_N...` | right as a link fix | Unique to this address, bound by caller 0x004FE7F0. 44 byte-identical GetDef bodies exist, so T rests on the caller's author alone. Link-only, descriptive line. |
| 16 | 0056d810 | R9 | unique stand-in | right | No call, no table, no immediate reference in the exe. One of 135 rows defining `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`, strong, at different addresses. The stand-in is a propagated label; the neighbours are std::map helpers. |
| 17 | 00c23660 | R9 | unique stand-in, "class CSoundEventSet" hint | right; the hint is unreliable | 12-byte forwarder in three no-RTTI tables at slots 21, 99, 23. Slot 99 shows the table walk merged several tables, so the class hint cannot be trusted off slot 0. |
| 18 | 00c1b9e0 | R8a | `?GetPitch@CSoundPlayParameters@@QBEMXZ` | right | reloc_bindings.tsv already binds this spelling here from 0x00C12940; libpk/CSoundPlayParameters.h exists; the self `GetFloatTLX@CGraphicFrameData` is a label propagated across identical float getters. |
| 19 | 00c466b0 | R8b | `??8@YI_NABVCUnprovenKey_00c46c40@@0@Z` | right as a link fix, name breaks a rule | Two callers bind it and it is unique. It carries `Unproven`, which the owner's rule forbids: the tool must rename such names, not spread them. |
| 20 | 004299f0 | R9 | unique stand-in | right | Unreferenced `CIVCountedPointer<T>::Release` body; 130 rows define `?Release@CIVCP@@QAEXXZ` strongly. T is not recoverable from the exe. |

## Extra check of the "unify to self" lane (R3b), six more sample rows
Added after review, because both rows that started in this lane (11, 12) were wrong.

| # | address | self v caller spelling | verdict |
|---|---|---|---|
| 21 | 004b8770 | self `erase@vector<CCharString>` (no allocator argument) v 3 callers `vector<CCharString, allocator<CCharString>>` | **direction wrong.** The callers' form is what STLport emits; the self is a local model. The probe lists the callers' spelling as a strong non-row copy. The self should move, not the callers. |
| 22 | 004c2ad0 | `__uninitialized_copy<const CMeshInfo*, ...>` v `<CMeshInfo*, ...>` | **undecidable by rule.** Two different instances; one side's iterator type is wrong. The self also has an identical copy elsewhere. |
| 23 | 0070aa50 | `...ABU__false_type@0@@Z` (std) v `...ABU__false_type@@@Z` (global) | direction right; the caller models `__false_type` locally, so the fix is a caller port, not a respell. |
| 24 | 0075bb00 | `_M_fill_insert` `QAE` (public) v caller `IAE` (protected) | **direction wrong.** STLport declares it protected. A letters-only fix of the self. |
| 25 | 00c13d40 | `copy_backward<unsigned long*>` v `copy_backward<PKCStreamRequest**>` | **undecidable by rule.** Byte-identical pointer copies; the element type is a twin question. |
| 26 | 00885dd0 | `uninitialized_fill_n<CThemeWeight*>` v a caller-local namespace model | direction right; caller port. |

Two right, two wrong, two undecidable: R3b went to tier D.

Also checked: six R9 "unreferenced" rows (004299f0, 0042fb80, 004852fb, 0056d810, 00736e50, 007699e0) with `p9_lf18/tools/callers.py`, which scans every section: no call, jump or absolute reference to any of them.

**Result (rows 1-20).** 15 right as given; 3 right with a caveat the tool must carry (2 kind, 8 twin confidence, 17 class hint); 1 wrong in the first cut and fixed by a new recipe (11); 1 wrong fix kind (12). No proposal named a wrong function with high confidence, but row 8 shows where it would: R2 on a twinned template instance.
