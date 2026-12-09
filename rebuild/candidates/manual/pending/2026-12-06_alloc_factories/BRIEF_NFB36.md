# Agent NFB36 (not started; written 2026-12-09): the GameCODA sound rows, continued (resume after NFB35)

Read `BRIEF_NFB35.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply unchanged.
- Your dirs: `A=$S/w23/agentNFB36`; `W=$S/w23/wt_BEH69` (read-only, NO git; at the main HEAD named in the start message).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb35/` and the wave README section NFB35; the work dir `$S/w23/agentNFB35` (tools incl.
  pkland.py, which mirrors the landing pk stage: run it on every run before hand-back) is read-only for you.
- Only one agent runs at a time (owner, 2026-12-09); start this only when no other agent is running.

## Scope, in order
1. 0x00C880A0 (last binder of `?GetProcAddress@CAudioContext` outside the create unit).
2. The 0x00C4E1B0 class port (F-NFB28-4).
3. The 0x012B8ED4 class cut (RN-NFB35-3: name it then, `CSalOutputOpenAL` proposed, style) and the CSalOutput leads (`??1CSalOutput`
   0x00C56E60, `??_GCSalOutput` 0x00C572D0, `CSalWaveFormatExtensible` 0x00C56EC0).
4. The /Ob1 follow-up for 0x00C56D30 / 0x00C56E40 / 0x00C56D70 (D-NFB35-5), as one small run.
5. The create / release / vftable unit (about 23 rows; it waited on B for the CSalOpenAL layout, RN-NFB31-2 / RN-NFB32-4 / -5). Account B
   stopped (owner, 2026-12-09), so A decides the layout: use NFB33's SDK_SLOT_MEMBERS.tsv (all 68 data members from the SDK CodeView)
   and the retail differences, as add-only changes to engine/CSalOpenAL.h proven by ppid.
Account B's rows are no longer reserved (owner, 2026-12-09); still list B hits in OWNERSHIP.txt.
Not yours: everything BRIEF_NFB35 lists as not yours, except B's rows and headers, which are now open.
