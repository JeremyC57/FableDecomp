# NFB29 notes (2026-12-09, naming lane, account A; base wt_BEH69 = main 0f5fed3ff6)

Six runs, six rows, all closed and handed back by message; each has README.md, tables and evidence/. They are independent of each other
and can land in any order. None changes a header, a reloc_bindings line, the catalog or a T3 line; none touches a B row. **No new macro.**

| run | row | old self -> new self | basis |
|---|---|---|---|
| stop | 0x00C727B0 | ?SetPositionB@CAudioSource@@UAE_NKK@Z -> ?Stop@CSalOpenALVoice@@UAE_N_J@Z | one-source:gamecoda-sdk |
| spc | 0x00C72800 | ?Rewind@CAudioSource@@UAEXJ@Z -> ?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z | one-source:gamecoda-sdk |
| pq | 0x00C72FE0 | ?Update@CAudioSource@@UAEJPAVCAudioObject@@_J@Z -> ?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z | one-source:gamecoda-sdk |
| create | 0x00C72930 | ?Initialise@CAudioSource@@UAEJPAVCAudioObject@@@Z -> ?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z | slot-position (SDK 2.10 fork; body differs) |
| release | 0x00C72620 | ?Stop@CAudioSource@@UAEXXZ -> ?Release@CSalOpenALVoice@@UAEXXZ | slot-position (SDK 2.10 fork; body differs) |
| update | 0x00C73050 | ?UpdateStream@CAudioSource@@UAEJPAVCAudioObject@@_J@Z -> ?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z | one-source:gamecoda-sdk (the brief said slot-position: F-NFB29-1) |

Tracker: one move, 0x00C727B0 agree_unverified -> agree_descriptive (runs/EXPECTED_MOVES_ALL.tsv). The other five read agree_descriptive
before and after (their style lines are replaced by address). After these six land, every A slot of ??_7CSalOpenALVoice (0x012BEE40) is on
its class name; slot 3 (0x00C72D00) is B's unmatched row.

What I learnt (verified unless marked):
- A self-only respell of a virtual needs no table line when no reloc_bindings line targets the row and nothing calls it directly; the
  landed vftable emitter (0x00C72600) already names all the slot symbols undefined (llvm-nm, evidence/EMITTER_00c72600_nm.txt).
- All six rows compiled to the retail bytes on engine/CSalOpenALVoice.h at the first attempt with the macro set of x/macros.txt (the
  #define list of NFB28's 0x00C71E00) and the landed platform model copied verbatim. For a row that calls stand-in members of its own
  class, a row-local binder struct with the stand-in declarations and a reinterpret_cast of `this` keeps the callee symbols unchanged.
- An inline stand-in member (IsPlaying in 0x00C73050) can become a file-level `static inline` without moving the /d2inlT145 result.
- **sdkcmp2.py over-reads a row that has no int3 padding after it** (F-NFB29-1); pass RLEN=<catalog length>. This turned Update from
  "body differs" into SDK-identical.
- SDK relocations of an SDK-identical body name the callees at each call site: a cheap one-source lead for the callee cuts
  (F-NFB29-2 / -3; bodies compared in stage/evidence/SDKCMP_platform_and_callees.txt).
- The tracker reads 0x00C727B0 as agree_unverified, the other five as agree_descriptive: read EXPECTED_MOVES `from` off trk_before.
- Inferred, not proven: every name here rests on one source (the SDK) or on slot position in an SDK-named class; no PDB set has them.

Not started: scope 2 (platform class cut, F-NFB28-2), scope 3 (0x00C4E1B0), scope 4. See HELD.tsv, FLAGS.tsv (F-NFB29-1..4),
DEBT.tsv (D-NFB29-1 / -2), stage/README.md. One ruling to confirm (RN-NFB29-1: the Update basis), no name fix, no header request, no fold-list add.
