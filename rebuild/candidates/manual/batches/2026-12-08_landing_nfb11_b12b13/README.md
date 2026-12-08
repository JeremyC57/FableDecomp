# Landing nfb11_b12b13 (2026-12-08): account B's acctB_b12b13, the part done (one binder port)

Agent NFB11 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB11.md`), coordinator account A. Agent README: AGENT_README.md.

- **Row:** 0x00B428E0 CEngineWorldMap::SetStaticMapFileForUse (an A row, not in UNMATCHED_ROWS).
  - Its four progress calls now go to `NProgressDisplay::DisplayProgress` (engine/NProgressDisplay.h) instead of the site-local
    `ReportStaticMapProgress` stand-in.
  - Bytes are unchanged: same __fastcall register and stack layout. The self is unchanged.
- **reloc_bindings:** 1 delete, `?ReportStaticMapProgress@@YIXABVCCharString@@_NMI@Z 009e9f40 00b428e0`. The PDB spelling is already bound and
  is 0x009E9F40's self.
- **Gates:**
  - pre PASS; lander 1 landed / 0 held;
  - tracker exactly 0 moves (agree_pdb 34,230);
  - pk_all OK; re-witness OK; post PASS.
  - Strict stays HEADER_POLICY, as at HEAD. The row's local CEngineWorldMap model has the retail offsets (+0x3C / +0x228), which differ
    from engine/CEngineWorldMap.h (+0x30 / +0x1B0): F-NFB11-6 (AGENT_FLAGS.tsv).
- **Held (AGENT_HELD.tsv), larger ports not attempted for context:**
  - the other 0x009E9F40 binders, 0x00A25530 and 0x00991C10;
  - the CRegionConnectionNode sort family 0x008298F0 / 0x008297F0 / 0x008296F0 / 0x00829950;
  - the vector<long>::operator= binders 0x00517200 / 0x004EC174.
- **Same session, not landed:** run b12a12 (acctB_b12a12, 9 rows) landed and was then reverted before commit.
  - Cause: the post pk stage found NEQ gained copies of `??_G CIntelligentPointer<CThingAICreature>` in 0x005122B0 / 0x00512300 / 0x00512350.
    They are the speed form (30 B); retail and the landed copies at 0x004D6931 are the size form (28 B), and a fix is on record (0x006C6990,
    0x007C57C0).
  - It is back with NFB11.
  - Ruling R-NFB11-2: T3 nf303 is released for 0x00512210 / 0x00512260's self respells. The binder debt (0x006C0FD0 / 0x00892E30) stays in T3.
