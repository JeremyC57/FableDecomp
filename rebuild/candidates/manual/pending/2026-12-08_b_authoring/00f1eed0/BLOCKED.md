# 0x00F1EED0 CQ_ArenaScript::PlayWave -- BLOCKED (B12B 2026-12-08, 1 grade)

State: DIFFER(9262v9262). The size and every other byte, branch displacements included, equal retail. The one residue is the SIB byte
at 0x00F1FFBA: retail has `lea eax,[edi+eax+0x30]`, ours has `lea eax,[eax+edi+0x30]`. This is the HUD statement
`CreatureCounter[i] = Game->AddQuestInfoCounterList(AR_CREATURE(i).HUDType, ...)`.
Source: v/b0.cpp (= $S/w22/b24b/00f1eed0/differ/00f1eed0.cpp, B24B9's pragma-free w1 form), overlay hdr/ (CRGBColour CTOR3_FORCEINLINE).

Today:
- regrade of b0 on today's headers (fg.py): DIFFER(9262v9262), 6 hunks after normalisation.
- compile-only cc.py + copydiff against the retail bytes (exp/b0.obj): the only differing instruction is the SIB above.
- landed sibling rows in the same TU (AnimateCrowd 0x00F1EC70, GivePrizeFund 0x00F21300, GetEndRoundQuestion 0x00F21590) use
  only NSCRIPT / CLEVELSCRIPTBASE / BASE_OBJECT / CCHARSTRING; none has a container-accessor or index opt-in this row lacks, so there
  is no evidenced header lever to try.

Why it is held (B24B/B24B2..B9, $S/w22/b24b/00f1eed0/ESCALATE.md + NOTES.md): c2 13.10.3077 orders the two address operands by
its internal symbol numbers. The creature pointer is the imported leaf L (s2862/2863) and the i*0x38 temp is T (t7465). Retail's
order needs L += a, T += b with 2b - a > ~220. With today's evidence the body text is pinned:
- FableWin's CFG (calls + jcc) aligns 1:1 with ours (b9/cjalign).
- The CTimer texts equal FableWin's (gsig hashes).
- There are no dead asserts (FableWin has none).
- The one-TU sibling order and /Zc:forScope do not move L/T.
Every form that flips the SIB adds or removes text only to move the counts (d1b, e1). Those forms also break other bytes.

Ruling needed (owner): either
 (a) accept a count-moving device with no source evidence (EXTRA_RULES / lk README say "never fit text to a record count"), or
 (b) supply original-TU evidence: the original text of the headers inlined before the HUD statement, e.g. the ~MovieBase/GROBase
     family forms or the VC6 for-scope wrap set.
Until then the row stays at DIFFER with the SIB only. Nothing here was handed back as a match.
