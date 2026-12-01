# NF566 datums
- base1 (HEAD 96774f4ac4, NF564 B1 landed) and base3 (HEAD 5775df66ad, HP34 landed: agree_pdb 32,618, REPO_STABLE d5b19127...) were taken
  with the landing marker checked absent first. All screening before 03:20Z was screening only.
- base4 (the gate base): taken 2026-12-01T03:20:38Z after the coordinator's "HEAD moved: NF565 landed" (FullDecomp 32e80dc364), marker
  absent. agree_pdb 32,630 (= the coordinator's figure), agree_std 5,340, split_fixable 3,794, rtti_identified 1,993; REPO_STABLE
  f21e486ed5f601bc9cd72dec7f915eb2. work/trk/base2 -> base4 (`ln -sfn`); work/addrs.tsv rebuilt from base4 (77,637 lines).
- inc_head / root_head rebuilt on 32e80dc364 (clean.py, then mkinc.py / mkroot.sh: INC_OK / ROOT_OK).
- orig/: the 19 then 16 R1 sources and tests copied at 32e80dc364 (marker absent); every one equal to the earlier B1 / B2 / B3 orig copies
  (no HEAD source changed under the moves).
- NF565's changed spellings (r29/nf565_spellings.tsv): none names an R1 row, a held row or a target R1 binds.
- Locks: 18 rows at 03:01Z (B1 / B2 / slot rows), 7 more at 03:2xZ after the marker cleared (0x008421C0, 0x008492B0, 0x00848DB0,
  0x0084A350, 0x0084A4A0, 0x00848730, 0x00845900). All released at hand-back (LOCKS.txt).
- Tools: hptools/witness501s.py is byte-identical to the repo's coordinator/witness501s.py. hptools/pk_all.py is NOT the repo's
  current pk_all (it lacks --merge-anon): R1's evidence/pk files were re-run with the repo's lane_tools/pk_all/pk_all.py --merge-anon
  --addrs=work/addrs.tsv (lane env sourced). The job's first pk files (hptools version) agreed on every NEQ / EQ verdict.
- PDB sets of every new leaf and every callee spelling R1 newly binds: evidence/pdbsets_B1B2.txt and evidence/pdbsets_B3.txt (all in a
  PDB set; GetLength@CDiskFileWin32, both GFSerialiseVectorBinaryOut instances and the PDB IS_THING_ALIVE<CIntelligentPointer<CThing> >
  are FableWin only: one PDB, used as proven, no descriptive line).
- One run dir: batches/R1 (16 rows) holds the earlier B1 (7) + B2 (5) + B3 (4 of 7) rows; the earlier batches/B1, B2, B3 drafts were removed with clean.py
  once R1 superseded them.
- base5 (after "HEAD moved: HP35 landed", FullDecomp aa96289278; marker absent): agree_pdb 32,631 (= the coordinator's figure); REPO_STABLE
  16c6412a570239c3364db3a4c5022b27. base2 -> base5; addrs.tsv rebuilt. HP35's spellings (r29/hp35_spellings.tsv) name no R1 / R2 row or
  target; no R1 / R2 row includes engine/CTCCreatureOpinionOfHero.h. The tools-only move to 266677671b changed no content; every pk gate
  was rerun with the repo pk_all --merge-anon --fold-eg as land_check now runs it.
- Tracker dry runs on base5: t_R1 (agree_pdb 32,646, +15), t_R2b (+1). The same-tree baseline is base5 itself (spec "-").
