# Verifier: wh5a_defg (F-WH4-DEFS-5) -- landable, all 10 rows cleared

HEAD at verification = after landing wfr3_tavern (04:02Z marker, cleared before the grades). orig/ + tests re-checked EQ to the repo after it.

1. Header diff: patch applies clean to the post-TAVERN repo copies and reproduces HEADERS/ byte-for-byte (hdrcopy2). Added code lines all
   inside the four new #ifdef FABLE_RETAIL_<C>_VIRTUAL_DECLS blocks; the only lines outside are the 10 pin respellings
   FABLE_STATIC_ASSERT -> FABLE_STATIC_ASSERT_AT(<old line>) (old line numbers verified against the hunks). pin_asserts (repo tool) v repo: 0.
   Macro names: 0 hits in rebuild/ tools/ docs/. No new header (RHP37-3 n/a). CKrakenDef.h untouched.
2. Leaf lines: every new object defines its `// Leaf:` symbol (llvm-nm). PDB sets re-grepped for all 30 self / table spellings: every one
   is in the set(s) the rows and README name (??_G CCarrying/CCreatureMode/CParticleAttacher = Ego_d only; ??_G CSkeletalMorph / CKraken =
   FableWin only; ??_E as stated). No DESCRIPTIVE needed.
3. vland (vland/): HEAD non-strict 10/10 RELOCATION_MATCH; HEAD strict 5 PASS + 5 HEADER_POLICY (owners). New (overlay ov/ = HEADERS + new
   owner sources at src/compiled, the landed state): 10/10 RELOCATION_MATCH PASS non-strict, strict and STRICT_LEAF. Purity genuine on all
   20 sources (crawl/purity.classify); no __asm/naked/_emit/volatile.
   NOTE: graded with header overlay only (no owner sources), the 4 thin rows CCreatureMode/CParticleAttacher/CSkeletalMorph/CKraken read
   DIFFER(29v28) and 004dfe78 passes only through HEAD's row-local ??1CSubDefClassBase (vland_try1_wrongov/). The thin rows include the
   owner file by repo path, so the lander must grade with the owner rows in place (as land_scripted does). Not a defect of the unit.
4. Owners use the engine headers; no row-local class kept. Tests unchanged, standalone (R-WFB1-TEST debt, D-WH5A-DEFG-2/-3).
5. Includers: the closure is exactly the 4 destructor rows (one per header; the porter took all 4, none unsampled). Re-graded HEAD v overlay:
   RELOCATION_MATCH both sides, objeq SYMS_EQUAL SECTIONS_EQUAL 4/4 (includers/).
6. pk_all --leaf (+ --addrs) on every new object: NEQ 0 everywhere; the gained leaf-referenced ??1<Class> copies (leafref y, reach y) EQ at
   0x004DFE94 / 0x004E0B7D / 0x004E2B2C / 0x004E3E0B / 0x004E13DF; HEAD 004dd8ff NEQ ??0CDefString -> new EQ. Strong-symbol census of the
   new objects: only the 8 TU-local ?Emit<C>@?A0x<hash> harnesses (distinct hashes, no landed source spells them) and ??0CKrakenDef in
   004def86 + 004e13c3 (the stated Option S user-ctor pair, precedent 0x00B2AB10 / 0x0044F65A); no landed row defines CKrakenDef::CKrakenDef.
   Slot reader (witness501s.obj_vftables): tabled slot pairs = exactly the 15 unit adds; the 5 withheld pairs are the stand-in-self targets;
   every tabled target's landed Leaf is that spelling; ??_7CDefPointeeBase slots all already tabled.
7. Table: apply_table --dry on a fresh copy (post-TAVERN): delete 5 add 20 misses 0, multi-target 21 -> 21 new []; HAND empty.
   Deleted ?<C>_Destruct@@YIXPAX@Z spellings: full source grep (src/include/tests) -> only the 5 thin rows (which change) and their own
   standalone tests. name_gate (sandbox table with the changes applied, overlay ov/): PASS 10/10.
   T3: all relocation targets of the new objects (60) + vftable VAs + withheld slot targets grepped: hits are exactly the 5 T3_PULL lines
   (nf303, nf324, nf359, nf372, nf415). After the TAVERN landing their line numbers moved: nf324 2189->2188, nf359 2740->2739,
   nf372 2764->2763, nf415 3087->3086 (nf303 700 unchanged); match by tag+address.
8. HOLDS.tsv: no line names a unit row; COORDINATION_CLAIMS: no line names a unit row; locks all `released`. EXPECTED_MOVES = the porter's
   tracker MOVES (10 lines). .drectve EQUAL 10/10.
Minor (not blocking): README/EXPECT_link name 0x004E1394 as the CKrakenDef Alloc caller; the landed row at that address is labelled
CResurrectionItemDef_Copy (pre-existing catalog mismatch, retail caller 0x004E13BB is inside it).
Advisor follow-ups (done): TAVERN batch names none of the unit rows / callees / slot targets; COMDAT selection of every external definition
in the 10 new objects: all Any except one NoDuplicates each (the 8 ?Emit harnesses, ??0CKrakenDef in 004def86 + 004e13c3) -- a census,
not a full re-link; claims by class name / item: only wfh4 (claimed line 930 closed by done line 933) and wfh5 (937); includer grep with any
path spelling: only the 4 destructor rows (+ engine/_quarantine/CParticleAttacherDef.h, a different file); slot-0 ??_E owner-witness lines
follow the landed wfr3_dv form (7 lines, same shape) and RN-WN3A-4's condition (target respell lands in the same run). Final drift check:
marker absent, newest batch wfr3_tavern, orig/ + tests EQ, repo headers = the diff's base.
