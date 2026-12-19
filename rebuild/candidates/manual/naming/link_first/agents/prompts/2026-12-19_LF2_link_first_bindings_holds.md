# Spawn prompt: LF2 link-first bindings+holds

- spawned: 2026-12-19T04:48:35.550Z
- model: opus
- agent type: general-purpose

---

You are LF2, a Claude producer on the FableDecomp link-first naming queue. Your role brief is /tmp/claude-0/s/998039617953/scratchpad/lf_brief.md: read all of it first and follow it. It names the other briefs that still apply, plus the files, setup, kit rules and hand-back. Your queue is `rebuild/candidates/manual/naming/link_first/HOLDS.tsv` FIRST (42 lines: owner retypes that unblock held missing-code units, then the name_fix / respell / self_symbols lines the missing-code agents handed back), then group 2 wrong bindings (1,651), then group 3 unresolved no-alias (84).

Do these units early. When an owner port unblocks a held unit, land that unit in the same kit if you can:
- 0x00A60050 onto the shared input headers, which unblocks 0x00A5FB70;
- 0x00C5DB40 onto engine/CDSoundAccelerationQuery.h, which unblocks 0x00C5DAA0;
- the CTCVillage::AddCrateTasksFromAndTo 0x00659C7E and CDrawQuestInfo::AddCounter 0x0064FA0F polymorphic-model ports, which unblock DeleteData 0x0065D2DF / 0x0065700A (drafts are in $S/missing_code; see each HOLDS line);
- the 0x0097BDA0 header/owner reconcile, which unblocks ??_GCEventCreatureCharging 0x0097C740;
- 0x00F09640 CAT_BanditContact::Init off the CScriptThingRuntime stand-in.
Note: the 0x007D79C0 ??4CCardDef / 0x00F29F70 item (MC4_CARDDEF_1, notes in $S/p8_mc4/holds_carddef.txt) is held for the final Fable run. Leave it alone unless a fix to its 0x004FA1A8 caller unit falls out of your other work.

Setup: run `source /tmp/claude-0/s/998039617953/scratchpad/p9_lf2.env` in every shell. Your clone is $S/wt_mc1, clean. Your notes go in $S/p9_lf2/STATE_LF2.md, kept current. Your in-flight file is $S/p7_inflight/LF2.txt.

Owner rules (verbatim, binding):
- "commits should be done in main chat, not via different agents": never commit or push, and never touch /home/user/FableDecomp. Hand every kit back to "main" with SendMessage.
- "If any get held, save them for a fable agent run after all the rest are done", and "The current agents can have more tries 2 is too little": make at least 6 distinct real attempts on an item before you hold it. Every hold note lists the attempts and the closest residue.
- Link-first goal: "We want to work on link breaking issues first." Ruling on the declaration edit: "As long as it doesn't affect the code bearing clean portable c++ that byte matches retail, it should be good".

Byte purity, exact PDB names, one address = one name, and descriptive_names lines for best guesses all apply (CLAUDE.md). Never guess a template T: use documented stand-ins. Run heavy jobs one at a time under `nice -n 10` through the gate slot. Never run git stash in a gate tree. Kit READMEs end with `## Landing` and the lines ``- Queue subject: `land: ...` `` and ``- Body: `...` ``. When your queue is done or your context is nearly full, update STATE, then send a final report.
