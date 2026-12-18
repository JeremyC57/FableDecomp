# Kit P2_BF_3: three bank Close overrides derive from the shared CBankFile and call CloseX / CBankFile::Close by their PDB names, 3 rows, 4 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CBankFile (order 47, symbol-map unit 002: the Close binders left by P2_BF_2; lane C records
of queue order 107). Built at f164ee5f52 with `respell_batch.py prep` / `build --headers` (3 rows proven, 7 renames, 0 leafeq, 1 self respell, 7 table lines, 0 left).

All three retail bodies are 16 bytes: `push esi ; mov esi,ecx ; call CloseX ; mov ecx,esi ; pop esi ; jmp 0x009CE360`. The rows called
two free stand-ins `h1(C...DataBank*)` / `h2(C...DataBank*)`. Each row's local class model now derives from the polymorphic shared
engine/CBankFile.h (FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS, the form of the landed 0x009CE360 row), declares the private CloseX and
the virtual Close, and the body is `CloseX(); CBankFile::Close();` (the qualified call stays direct; VC7.1 tail-calls it). Every row is
object-equal under the rename map. No shared header changes, and no row gains a header warning: the three rows already carried their
local class models at HEAD (the shared CStreamingFontDataBank.h / CFontDataBank.h are flattened layouts with no base; CShaderDataBank.h's
CTOR branch declares neither Close nor CloseShaders).

- **0x00A5F420 CStreamingFontDataBank::Close** (self unchanged): callees `?CloseFonts@CStreamingFontDataBank@@AAEXXZ` 0x00A5F2F0 and
  `?Close@CBankFile@@UAEXXZ` 0x009CE360.
- **0x00A635C0 CFontDataBank::Close** (self unchanged): callees `?CloseFonts@CFontDataBank@@AAEXXZ` 0x00A633A0 and
  `?Close@CBankFile@@UAEXXZ`.
- **0x00A62110 CShaderDataBank::Close** (self respell): was the free `?CShaderDataBank_Close@@YIXPAVCShaderDataBank@@@Z`; now
  `?Close@CShaderDataBank@@UAEXXZ` (Ego_r.pdb / FableWin.pdb, virtual). Retail vftable 0x0129D644 slot 5 (the CBankFile Close slot)
  holds 0x00A62110. This is an override of an existing base slot defined on a row-local model, so no vftable is emitted and no new slot
  is introduced. It takes the NF324 shape of its two siblings (T3 nf296 / nf324 left this row only because of the free h1 stand-in).
  Callees `?CloseShaders@CShaderDataBank@@AAEXXZ` 0x00A62050 and `?Close@CBankFile@@UAEXXZ`.
- Tests: the three behaviour tests now model the virtual Close with a `CBankFileStub` base (call order CloseX, then the base Close).

**Shared rows.** All three rows are in SHARED_ROWS.tsv (lanes A,C). The CloseX binder records (0x00A5F2F0 / 0x00A62050 / 0x00A633A0) and
the 0x00A62110 self record were lane A; the coordinator moved them to lane C (plan5/assign/c/HANDOFF_P2_BF3.tsv, PLAN6 queue P2 order 107)
because they sit in the same three rows as this unit's 0x009CE360 binders and one class model port serves both calls. DECISIONS.tsv
carries them as lane C. No pending kit or RESERVED line touches these rows.

**Left.** 0x009CE360 stays split_fixable: 0x009C8BF0 (`CTwoStep_Retail::Method_009ce360`) is RESERVED to CODEX (D13 self) and is not
staged; 0x009FEBC0 ~CGraphicDataBank reaches it through its donor base model `CBankFileNative::Close` (needs the row's donor hierarchy
rebased on engine/CBankFile.h).

**Addresses taken.** 00a62110, 00a5f2f0, 00a62050, 00a633a0, 009ce360 (binders only).

**Moves (4).** 00a5f2f0, 00a62050, 00a633a0 split_fixable -> agree_pdb (their last stand-in binder aliases go); 00a62110
rtti_identified -> agree_pdb.

## Landing
- Queue subject: `land: P2_BF_3, three bank Close overrides call CloseX and CBankFile::Close by their PDB names on the shared CBankFile, and CShaderDataBank::Close takes its PDB spelling, 3 rows, 4 tracker moves (PLAN6 kit P2_BF_3)`
- Body: `CStreamingFontDataBank::Close, CFontDataBank::Close and CShaderDataBank::Close each call their private CloseX and then the base CBankFile::Close as a tail call. Their local class models now derive from the polymorphic engine/CBankFile.h, so the free h1 and h2 stand-ins go. 0x00A62110 becomes the virtual CShaderDataBank::Close (both PDBs; vftable slot 5). Object-equal. Built at f164ee5f52: 4 moves to agree_pdb.`
