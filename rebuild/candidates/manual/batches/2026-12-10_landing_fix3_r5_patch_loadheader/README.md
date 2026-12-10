# Landing fix3_r5 (2026-12-10, account A, agent FIX3): 0x00BF3A90 CEngineLandscapePatch::LoadHeader, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(192v205); full scan 2026-12-09). CEngineLandscapePatch has only a
_quarantine header, so under ruling RN-FIX1-1 option (a) the row models the class locally from the Ego_r layout (sizeof 72, static asserts;
nested CFileHeader from Ego_r type 0x5CD92) and reads through the shared CDataInputStream::Read. Symbol unchanged
(`?LoadHeader@CEngineLandscapePatch@@QAEXAAVCMemoryDataInputStream@@@Z`); RELOCATION_MATCH non-strict and strict; new test including the row
(pass string fits the catalog pattern). Pairs: one relocation, ReadWithSrcChunkOverflow -> 0x00993CA0 (bound); pk 4 inline NOADDR, no NEQ;
purity genuine. No header, table, catalog or T3 change. Debt: candidates/landscape_patch_compiled.h loses this includer.
- Tracker: 00bf3a90 unmeasured -> agree_pdb.
