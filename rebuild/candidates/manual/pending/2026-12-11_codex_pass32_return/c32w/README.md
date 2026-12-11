# C32W hand-back (2026-12-11): Codex pass 32 return, bucket A rows C32V held

Agent C32W (coordinator account A; brief in the session scratch) worked the held / waiting bucket A rows of `../c32v/AGENT_HELD.tsv`,
starting with ruling R-LNK2005-HEADER (port the landed strong definers onto their headers so the held Codex rows link).
Agent files here: AGENT_NOTES.md, AGENT_HELD.tsv (deciding gate per row still held), AGENT_STATUS.tsv, AGENT_RULINGS_NEEDED.tsv,
AGENT_DEBT.tsv, AGENT_NAME_FIXES.tsv, AGENT_FLAGS.tsv.

## Landed (coordinator account A, 2026-12-11)
| group | batches (`batches/2026-12-11_landing_c32w_*`) | rows |
|---|---|---|
| C32WH1 owner ports | h1_c3dvector h2_fabs h4_gfrandom h5_gfgettopbit h7_crighthandedset h8_ccharstring | 12 landed rows regraded in place |
| c1 | c1 | 10 new Codex rows |
| C32WH2 owner ports | h9_getsubdef h10_ctexture h11_cvolume h13_isvalid | 16 landed rows regraded in place |
| c2 | c2 | 6 new Codex rows |
| C32WH3 owner port | h12_cbaseclass | 3 rows, incl. BAKED 0x0099A410 replaced by Codex's genuine row |
| C32WH4 owner ports | h3_cscriptthing h6_cthingaicreatureinit h14_graphicinfoframe h15_widescreen | 5 landed rows regraded in place |
| c3 | c3 | 0x00766DD0 (R-HOSTMODEL item: test switch out of the row; the test links the row object) |

Every in-place owner port: land_check pre / land / post PASS (tracker 0 moves except h12's expected 0x013BCA14 split_unknown -> split_fixable;
pk OK; witness OK). Every new row: vland --land strict, objcheck 0 bad, tracker exactly the expected moves, multi-target 20 -> 20.
Coordinator corrections at landing (each in its batch README): c1 dropped three offset-relocation adds (+4 / +8 / +0x54 into globals whose
base is bound); h12's table used `remove` (apply_table's action is `delete`) and a duplicate add, rewritten as one replace + one delete; h12's
PassPattern was set between pre and land; h12 carries one NF532-4 identity waiver (symeq against the landed 0x004371F0 owner); h8 dropped a
stand-in witness line (CBasicStringChar::Append) that the port made unreproducible.

## Bucket A after C32W (104 rows; `../verify/ROWS_C32.tsv`)
44 landed (C32V 26, C32W 17 new rows + 0x0099A410's Codex row replacing the baked one; counted from the pass 32 RESERVED.tsv notes), 60 open.
Buckets B / C / D: 0 landed. The open rows' deciding gates are in AGENT_HELD.tsv: tracker units 24, pk_all NEQ 9 (incl. 0x007FF2F0), vtgate2 5 (CScriptThing slot owners), test 4, strong extra 4, naming 4, Codex holds 3,
bounds 2, asm 1 (0x00ADE080) + 0x00BF4570, 0x00D67890 (vtgate2 no-RTTI), 0x008F12D0 (LNK2005 + reloc), 0x00A868C0 (caller unit).

## Rulings (coordinator, 2026-12-11)
- **R-TUMATE: keep** the CCharString / CTexture owners as header-inline ports (bytes and gates pass); each port's README carries the
  caveat that FableWin names lib_char_string.obj / lib_texture.obj (the retail owners may be non-inline TU-mates). Revisit if a TU model lands.
  The same caveat holds for CBaseClass (h12): the ported 0x0099A2E0 object's pick-any `??_GCBaseClass` took the 30-byte form of 0x004371F0,
  where HEAD's had the 31-byte form of its retail TU-mate 0x0099A470, evidence that retail's BaseClass TU saw `~CBaseClass` out of line.
- **R-VT-SLOTDEBT: no debt.** The next agent builds a CScriptThing slot-owner respell unit (PDB names for the 15 stand-in slot selves of
  vftable 0x01238C8C), then the five CScriptThing rows (0x00E200B0, 0x00EEA240, 0x00E2EC30, 0x00CFBDF0, 0x00D27D20) re-run vtgate2.
- **R-VT-NORTTI: check by relocation pair** with `vtnortti.py` (R56-1 precedent) for 0x00D67890's CEntityScriptBinding / CSpawnedFunc vftables.
- **R-PK-GSELF-2: let 0x007FF2F0 through as debt.** Its NEQ copies are the `??_GCCharString` selves on 0x004509F8 / 0x00CD22A4 (28-B,
  byte-identical, unreferenced); they stay booked as debt (AGENT_DEBT.tsv) for their own unit.
