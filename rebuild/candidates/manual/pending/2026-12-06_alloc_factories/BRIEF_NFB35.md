# Agent NFB35 (2026-12-09): the DS output cut and the OpenAL leftovers (resume after NFB34)

Read `BRIEF_NFB34.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB35`; `W=$S/w23/wt_BEH69` (read-only, NO git at all; at the main HEAD named in your start message).
- Resume point: `$S/w23/agentNFB34` (read-only: NOTES.md, stage/README.md with resume steps, traps and the DS cut plan in section B,
  HELD / FLAGS / DEBT, tools, shim, runs). Copy its tools and repoint them. The wave README section NFB34 has the rulings.
- Runs rvb, rel, ip (NFB34) may still be landing: your worktree may lack them. rel adds one macro to engine/CSalOpenAL.h; if you need a
  change to that header, build on `$S/w23/agentNFB34/runs/rel`'s copy and say so. Do not touch rows 00c71820 00c71cf0 00c72620 00c72af0.
- Agent DEF77 runs at the same time in `$S/w23/wt_T1B2` on non-sound rows: do not touch it.

## Scope, in order (hand each closed run back at once by message)
1. T3 rename2 on 0x00C3EC80 (self respell) as its own run, if a proven or best-evidence name exists. It unblocks the caller for the cut.
2. The DS output cut (18 rows; three closed cuts of 7, 3 and 8 in NFB34's stage/README.md): NEW header engine/CSalOutputDs.h that includes
   B's engine/CSalOutputKS.h unchanged, retail member order (m_pDsBuffer +4, m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10,
   m_outputFrameSize +0x14). 0x012B8ED4 gets a descriptive class name in the SDK's style with a DESCRIPTIVE_NAMES line. The constructor run
   takes 0x00C3EC80 as a binder only after item 1 closed; otherwise leave it and keep the stand-in constructor lines tabled. Check the
   `CDisplayManager` stand-in names in the cut against main's table after def76 (one address, one name). Re-run the ownership check on all
   18 rows. T3 pulls nf372 / nf404 where the run resolves them.
3. 0x00C880A0 (the last binder of `?GetProcAddress@CAudioContext` outside the create unit).
4. The 0x00C4E1B0 class port (F-NFB28-4), then scope 3 of BRIEF_NFB26.
Not yours: the create / release / vftable unit (waits on B), and everything BRIEF_NFB34 lists as not yours.
