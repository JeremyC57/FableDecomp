#!/usr/bin/env bash
# notes481.sh <finalized batch...>: rebuild NOTES.md from its parts (work/notes_head.md = round-1 steps 1-4, the batch tables from
# summ481.py, work/notes_b4.md = round-1 b4 details, work/notes_r2_static.md, work/notes_tail.md, work/notes_next.md).
: ${S:?}; W=$S/w22/agentNF568; cd $W
{ cat work/notes_head.md
  printf '## Batches (batches/<n>/, land_scripted run dirs)\n\n'
  printf 'Round 1 (landed by the coordinator): b4, 14 ACCEPT of 24.\n\n'
  printf 'Round 2, finalized (gate chain: vland HEAD = new under one path, objgate ALL_EQ with .drectve, name_gate NO_WORSE, pk, /FORCE link\n'
  printf 'verdict with the NF302 Q2 allowance, xrcheck438 + xr2_438, compiled census -> tablefix -> finalize -> tablefix):\n\n'
  python3 tools/summ481.py "$@"
  printf '\n'
  [ -f work/trackdry_final.out ] && { printf '**Tracker dry run** (tools/trackdry481.sh %s; baseline agree_pdb 31,044, T1 1,742):\n\n```\n' "$*"; grep -v '^total' work/trackdry_final.out; grep '^total' work/trackdry_final.out | cut -c1-200; printf '```\n\n'; }
  printf '### Round 1 b4 details\n\n'; cat work/notes_b4.md
  cat work/notes_r2_static.md work/notes_tail.md work/notes_next.md
} > NOTES.md
echo NOTES $(wc -l < NOTES.md) lines
