# DEF72 hand-back (2026-12-09, account A)

Nine runs, 17 rows, all landed: `batches/2026-12-09_landing_def72_{sbclan,lhmod,ccatm,ccgst,ccsim,chkdel,eihp,rqmny,nymp2}`.
All five rows with the generated self `@OnDie@4` now carry real names (three two-PDB `CCountedPointer<T>::DeleteData`, two one-PDB
`boost::checked_delete<T>`); five rows were ported off row-local models onto shared headers.

Not started: the full re-port of 0x0070A570 (plan in AGENT_HELD.tsv; one of its table lines targets 0x006CB010, named by T3 nf311) and the
naming-queue lines after the PRIORITY blocks. The DEF71 lines carried in AGENT_HELD / RULINGS (RN71-1..3) are unworked: do not count them twice.

Open flags (AGENT_FLAGS.tsv, AGENT_NAME_FIXES.tsv): the duplicate SetConnectionDetails line in reloc_bindings.tsv (witness is B's 0x0055F710);
the stale comment in engine/LHHttp2.h; 0x009F03B0 self in a made-up `CodeSections::` namespace; 0x0099EC70 `GetSubString` self against the
two-PDB spelling; 0x004A83A0 / 0x004A8380 probably `??_GCScriptInfoManager` / `??_GCAtmosProcess`; 0x009F7330 bound under two spellings
(`~CDynamicTextureList`, witness 009c0e50, is the suspect one); CTCFineDialogue has no shared header.
Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_DEF73.md`.
