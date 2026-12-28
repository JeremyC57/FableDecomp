# Order of the naming work for four builders

Files: `ORDER.tsv` (the order), `KIT_FILES.tsv` (files of each kit), `LATER.tsv` (no work, or not yet), `prove.py` with `PROOF.txt` (the proof), `KITNAMES.tsv` (five prepared texts to correct first). Made by `plan.py`; run it again after a change of the jsonl files, then `prove.py`.

**Size.** 91 kits: 11 open or finished kits and 80 new ones. 3638 addresses stand in kits, 52 lines in LATER. 4597 row sources, 6382 files.

| Lane | Machine | Kits | Row sources | Addresses | Check hours |
|---|---|---|---|---|---|
| 1 | 1 | 23 | 1103 | 834 | 18.25 |
| 2 | 1 | 22 | 1056 | 817 | 18.25 |
| 3 | 2 | 23 | 1186 | 977 | 17.75 |
| 4 | 2 | 23 | 1290 | 1010 | 17.5 |

**Hours.** Counted only for the checks: 0.5 h for a text kit, 0.75 h for a kit of models, 1 h with a changed header (the brief gives 30 to 60 minutes). The time to prepare a kit is not in the figures, and nothing was measured. A header that very many rows read can take longer.

## The order

1. Machine 2 starts with the accepted kits `C_LASTTABLES_1`, `C_ACTIONDTOR_1`, `C_LASTTABLES_2`, then `C_SHARED_3` and `C_GETSUBDEF_1`, `_3`, `_2`. Machine 1 starts with the finished drafts `C_ONEFILE_2`, `C_WEATHER_1`, `C_HOMENAME_4`; `C_COMPDELETE_1` follows `C_GETSUBDEF_3`.
2. Machine 1 refreshes its prepared name kits (`N_R3PLAIN3`, `N_R4NAMES..`, `N_IPTR2`): 409 of 507 prepared rows still apply, 98 are made anew. Machine 2 does the sound chain meanwhile.
3. Header kits (`N_HEAD`), then text kits (`N_TEXT`), the thin `??_G` rows, small models (`N_MIX`), and last the hard rows (`N_HARD`).

**Critical path:** `N_SOUND_1` to `N_SOUND_4`, then `N_R4NAMES07_5`, 4.25 h of checks. That is far less than one lane, so the number of kits sets the end, not the chain.

## How nobody waits and nobody collides

- A builder takes the next kit of the own lane while the last one is in its checks. Two checks at once per machine, one per lane.
- A kit that is held up is passed over. Take the next `N_TEXT` or `N_MIX` kit with "-" under "needs kits": it shares no file with any other kit.
- 171 files stand in more than one kit; each time one kit needs the other. Start such a kit from the tree after the landing of the kit it needs.
- Four headers are changed twice, always first by an open kit: `fable_string.h`, `CEngineWorldMap.h`, `CTCEnemy.h`, `fable_map.h`. Every other header is changed in one kit.
- `rebuild/oracles/descriptive_names.tsv` only gets lines at its end. It is left out of the file lists.
- Ready patches often hold more files than the kit. Take only the hunks of the files in `KIT_FILES.tsv`.
- `N_GDEL_1` is a trial: nobody has compiled the thin form. `N_GDEL_2` waits for it.
- `N_SOUND_1` has 198 rows because two names bind them. It is text only.

## Left out

- LATER: 7 addresses of low confidence (no research failed), 17 that need no change, 12 landed with `C_FILLINSERT_1`, 16 library names that are right.
- Resting kits outside this plan: `C_STRPARSER_1`, `C_ONEFILE_3`, `C_CPPFORM_1`, `C_MESHCHUNK_1` share no file with it and can fill a gap. `C_PERSISTCTX_2` shares the row 0x009BB0D0 with `N_R3PLAIN3_1`: one after the other.
- The five draft kits of account A have mostly landed or no longer apply (3 of 124 file parts apply), so they get no kit.
