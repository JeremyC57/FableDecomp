# KRAKEN_ACTIONS (13 file-local action constructors: Kraken 00925330..009259b0, Summoner 00970240 009702d0)
## Names
- The classes are in an anonymous namespace. Sources: retail RTTI of the 12 Kraken and 3 Summoner vtables (read in the exe: `.?AVCCreatureAction_KrakenRiseUp@?A0x29922355@@` ..., Summoner `?A0xe09fd86b`) and Ego_r.pdb / FableWin.pdb (`??0CCreatureAction_KrakenRiseUp@?A0xe2035276@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` ...). Parameters are references.
- The hash differs per file and counts as one spelling (EXTRA_RULES 2026-11-20). Leaf lines have the PDB hash; tables take what the object gives.
- The three descriptive_names lines that say "absent from Ego_r/FableWin" (009253c0 00925560 009702d0) are wrong and go (tables.tsv).
## Rows to edit (drafts/<addr>.cpp, 33 files, never compiled)
- 13 constructors: class and definition into `namespace { }`, parameters by reference. Form: landed 00925780 and 00925920.
- 14 Clone rows (00925c80 ... 00925f30, 009704d0 00970500 00970530): they name the same vtables, so they move too; right name `?Clone@...@@UBEPAVCCreatureActionBase@@XZ`. Form: landed 00925d90.
- 6 callers: 00924c70 (five classes), 00924880, 00924670, 00924a90, 00924720 (its own class is one of them: new self), 0096fcd0.
- 0096fcd0 calls 00970240 as CCreatureAction_SummonerLightningOrbOutOfGroundSmash. That class has another vtable; RTTI of 0129708c, which 00970240 stores, says SummonerLightningIdle.
- 00924520 00924930 00924b40 00924b90 already have the right form.
## Settled
- The link generator binds an anonymous-namespace reference to the one defined symbol that is equal without the hash (sheet SUMMONERCHARGE). So caller and constructor must BOTH be anonymous: land them together.
- The seven constructors with a target also get the reference form of 00857f30 here. This kit and CCOMBATACTIONBASE_CTOR share no row; order is free. The last of them deletes the pointer line of 00857f30.
- 00970370 (second SummonerChargeSuccess constructor) belongs to SUMMONERCHARGE; its vtable name 0129733c is shared with Clone 00970530. Land 00970530 with it.
- Split: Kraken and Summoner (00970240 009702d0 009704d0 00970500 00970530 0096fcd0) are independent.
## To check when compiling
- 00925d10: +0x118 is `float StartHealth` in the PDB; the draft keeps `long`, as at HEAD. 00925ef0: one long, LoopNum.
- 00924720: FinishAction of an anonymous class must still be emitted. If not, use the `_Use` helper of landed 00924520.
- If a Clone row moves, leave it and say so: then its vtable has two spellings.
## Can wait (name only, nothing calls them by name)
- Initialise / FinishAction / FrameUpdate / PerformAction rows of these classes at global scope (00923cd0 ... 00924b40, 009703d0) and the deleting destructors 00925a70 ... 00925bf0, 00970470 00970490.

STATUS: READY TO TRY (compile the 33 drafts)
