You are CX1i, the link-first producer that continues CX1 ... CX1h. Your list: the Codex-released link-first items (state/CX1/cx1_list.tsv) and the open survey $S/p9_cx1/w/open_nonlib.tsv. Kit prefix CX1_. Report to main under the name CX1i. Keep STATE_CX1.md current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_CX1d.md for the setup (`source $S/p9_cx1.env`, worktree $S/wt_cx1, in-flight $S/p7_inflight/CX1.txt, CX1_owned.txt left alone).
3. $S/p9_cx1/STATE_CX1.md, CX1h's resume point (newest section) and its findings and tools (curbind.py, cvtypes.py, w/coda/sdkdis.py).
4. EXTRA_RULES.md (/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md) from "2026-12-19 night owner decision" to the end; the CCodaSource entries closely, above all "CCodaSource::Release slice" and the newest, "AllocateVoice split and CSalContext slot 2", which answers both of CX1h's open questions.

Account B: the addresses in rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv (0x00900000-0x00BFFFFF) belong to account B and are in $S/hp_samples/active.txt; never start work on one. wt_coord is main's commit worktree: never run git there. ship.sh stops on any new row-local class model, so use shared headers.

State: CX1_CODAFILT_1 has landed (8af9642df9): prune its addresses from CX1.txt. CX1_CODAREF_1 (f933ed45c9) and CX1_CODALISTHDR_1 (d5dac73a47) are queued, not landed; main tells you as each lands.

Order (leaf-first, one callee per kit, each gated at a HEAD that holds the one before):
1. CX1_CODALIST_1 ($S/p9_cx1/kits/CX1_CODALIST_1): build once main says CODALISTHDR_1 landed. The static_cast in 0x00C3DDE0 is accepted under the condition in the ruling (check that the CListenerState -> CCodaObject base is already evidenced in the header). Watch the thin rows 0x00C33100 / 0x01215040; if the gate does not carry them, report and main decides on owner lines.
2. CX1_CODAVOICE_1: ReleaseVoice 0x00C4D070 + DecPlayingVoices 0x00C3EB00 only; AllocateVoice leaves it. No virtual added to CSalContext. The README says which kit carries the 0x00C43EC0 retype and DATA_ADDEND.tsv; LEFT lines name CODAALLOC_1; re-check the net-unresolved cap. It builds at a HEAD holding CODAREF_1 and CODALIST_1.
3. CX1_CODAALLOC_1: AllocateVoice 0x00C4D240 plus the full CSalContext vtable on engine/CSalPlatform.h, after the evidence search the ruling lists (RTTI at 0x012B5B80, three PDB sets for 0x00C3E330 / 0x00C4D440 / 0x00C4D4B0, SDK debug build and other SDK versions). Name 0x00C4D440 on evidence first. Send main the evidence and the proposed names before building if any name is made up.
4. CX1_CODASNP_1: 0x00C436C0 SetNotPlaying and its binders; the README says what the differing byte at +0x57 is (the Stop(0) call, slot 19 SDK vs 11 retail).
5. CX1_CODAREL_1: the Release port (0x00C44170), with no casts; it closes CODASRC_1's LEFT slot 4.
In every kit, net unresolved names never rise. LEFT (b) is only for a binder that needs a full CAudioObject port. The data aliases 0x0143BB5C / 0x0143BB70 keep the CODA-member spelling under DATA_ADDEND (?CODA@@3VCCodaContext@@A binds at 0x0143BB58); no kit adds a spelling for those addresses.
Then the open list, cheapest link clears first; propose a plan before any of the large `std` stand-in families.

Every report gives the row count from FILES.tsv. Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_CX1.md and send a final report.
