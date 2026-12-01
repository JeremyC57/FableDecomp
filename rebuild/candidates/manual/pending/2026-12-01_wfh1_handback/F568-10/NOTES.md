# WH1C notes (wfh1, item F568-10; 2026-12-01)

HEAD at start 53ae959c97 (no landing marker seen during the run; orig/ and the header base cmp-equal to the repo at hand-back).

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh1c_f568_10 | F568-10 | 0x00BFC600 (closes 0x00BFC880 / 0x00BFCA20 / 0x00BFCBC0 / 0x00BFCD60 as relocation targets) | ready to land | CPatchTesselationEdgeStrip.h new opt-in FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD (add-only) |

- The first probe (rows/p1, = the unit row) was raw-equal at once: the retail CDataInputStream inline Read / ReadUWORD / ReadEBOOL give
  the same 362 bytes as the old row-local CMemoryDataInputStream reads.
- All gates are in UNITS/wh1c_f568_10/README.md; tracker agree_pdb 32,685 -> 32,690, 0 NEW_SPLIT.
- .drectve is not byte-equal: VC7.1 writes an `/alternatename:` directive per member-template callee, naming its spelling, so the four
  directives follow the respelled LoadVerts callees. Equal under the old -> new map (stated in the README).
- tools/: HP38's tools copied with paths moved here (job_final.sh and the job_p* / job_trk31* scripts that read .git were never run).
  New: job_u1.sh (compile gates, expectations stated first), pairs_derive.py (callee differential / absolute + table re-derive).
- Not hand-back: work/ and rv/ (scratch: objects, payloads with oracle, tracker sandboxes).
