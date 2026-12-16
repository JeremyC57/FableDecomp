# PLAN4 kit P4A_E3D: the chunk-base stand-ins and 10 CreateNewInstance factories move onto their RTTI classes (16 tracker moves)

Staged and gated; nothing is landed. PLAN4 wave 3, agent A: the fourth E3 kit, ruled by the coordinator after P4A_E3C (80 %). The ruling: first
respell the three T3 nf422 stand-ins (0x00AA8460 InitNewInstance, the GetAsSuperChunk pair 0x00AA76B0 / 0x00AA76C0), then the 18
CreateNewInstance factories, all in one kit if vtgate2 reads every slot OK. The factories that do not pass yet stay out.

- Gated on origin tip 40f2a809a0, which contains P4A_E3C's landing 5e9604f3d4 and the P4B_TOOLS_PROC gate (step 4p: no einit proc anchors here) (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_E3D_GATES_PASS` (run 3; run 2 passed on e91cae1c7d with the same numbers, and run 3 repeats it on the newer tip). Run 1 stopped at step 6: the recorded verdict `logs/vt_00abc6e0.expected` came from a lane object, whose `.new.obj` name prefix the gate's comparison does not strip; it is now the gate's own output, line for line the same verdict.

**Tracker moves: 16.** 15 rows move rtti_identified -> agree_pdb. The vftable datum 0x0129E1F8 moves split_fixable -> agree_pdb: its
stand-in binder spelling `??_7C3DMeshFileXTextureIndexChunkRetail@@6B@` is replaced. EXPECTED_MOVES.tsv equals the tracker at step 8; the
numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`). No address gains a spelling.

| tracker moves | count |
|---|---:|
| per kit (P4A_E3D) | 16 |

## Yield on the screened basis: 15 closed of 23 screened (65 %)
Screened: the 3 nf422 stand-ins, the 2 CChunkedFileChunk::GetAsSuperChunk stand-ins the screen added (slots 5 / 6 of every vftable of a
chunk that derives CChunkedFileChunk directly, e.g. 0x00AA4B00's), and the 18 factories. Every factory's retail vftable was listed slot by
slot (`$S/p4a/e3d/slots_all.txt`). A factory was built only when every slot other than 5 / 6 / 9 / 10 already names a real self. Those
four slots are the ones this kit respells.

| kind | screened | closed | set aside (measured blocker) |
|---|---:|---:|---:|
| chunk-base stand-ins (CChunkedFileSuperChunk::GetAsSuperChunk x2, ::InitNewInstance; CChunkedFileChunk::GetAsSuperChunk x2) | 5 | 5 | 0 |
| CreateNewInstance factories | 18 | 10 | 8 |
| **total** | **23** | **15** | **8** |

Set aside (no T3 line added: they stay in the untried pool with these blockers). In each, another slot of the class's own vftable is a
stand-in self, so its emitted `??_7` would read BAD:
- 0x00AA4C30 C3DMeshFileXMappingInfoChunk, 0x00AA4FB0 C3DMeshFileXBoundingSphereChunk, 0x00AA5250 C3DMeshFileXBoundingBoxChunk: slot 8
  WriteToFile is a `..._Methods` stand-in (0x00AA4C00 / 0x00AA4B50 / 0x00AA4B90). Each is an E3-shape row; respell those three first.
- 0x00AA59C0 C3DMeshFileXVertexDataChunk: slot 1 GetChunkDescription 0x00AA7230 is a `_Methods` stand-in.
- 0x00AA5B30 C3DMeshFileXUVTangentChunk: slot 0 `??_GCChunkedFileChunkBuffers_00aa7370` and slot 7 ReadFromFile `...Methods` (0x00AA6A60).
- 0x00AAA0C0 C3DMeshFileDummyObjectChunk: a two-level model (C3DMeshFileHelperPointChunk in between); slot 0 is a free
  `ScalarDeletingDestructor` stand-in, and the transformed source hung cl past 150 s.
- 0x00AC29C0 C3DMeshFilePartitionChunk: slots 0 / 7 / 8 are free or `_Methods` stand-ins.
- 0x00AC6180 C3DMeshFileEngineMaterialChunk: slot 0 is a free scalar-deleting-destructor stand-in.

## Rows (15 owners, in place; no source renamed; no shared header changed)
| row | new self (Ego_r + FableWin name sets) | was | model | leaf |
|---|---|---|---|---|
| 0x00AA76B0 | `?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ` (slot 6) | `?CChunkedFileSuperChunk_GetAsSuperChunk@@YIPAXPAX@Z` (one name, two addresses) | CChunkedFileSuperChunk.h retail branch | EQ 3 B |
| 0x00AA76C0 | `?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ` (slot 5) | same | same | EQ 3 B |
| 0x00AA7630 | `?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ` (slot 6) | `?CChunkedFileChunk_GetAsSuperChunk@@YIHXZ` (one name, two addresses) | CChunkedFileChunk.h retail branch | EQ 3 B |
| 0x00AA7640 | `?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ` (slot 5) | same | same | EQ 3 B |
| 0x00AA8460 | `?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z` (slot 10) | `?InitNewInstance@CChunkedFileSuperChunk_Retail@@QBE...` | CChunkedFileSuperChunk.h retail branch; the arrays through the row's CRetailChunkArray view | EQ 36 B |
| 0x00AA4B00 | `?CreateNewInstance@C3DMeshFileXTextureIndexChunk@@UBEPAVCChunkedFileChunk@@XZ` | `?CreateNewInstance@C3DMeshFileXTextureIndexChunkFactory@@QAE...` | C3DMeshFileXTextureIndexChunk.h retail branch (was the local `...Retail` class) | EQ 69 B, `??_7` mapped |
| 0x00AA4CD0 | `?CreateNewInstance@C3DMeshFileXAnimatedPrimitiveChunk@@UBE...` | `...Factory@@QAE...` | shared chunk bases + row-local class with the PDB virtuals | EQ 76 B |
| 0x00AA5C20 | `?CreateNewInstance@C3DMeshFileXAnimatedPrimitiveBlockChunk@@UBE...` | same shape | same | EQ 93 B |
| 0x00AAAA60 | `?CreateNewInstance@C3DMeshFileConvexVolumeChunk@@UBE...` | same | same | EQ 91 B |
| 0x00AB9B50 | `?CreateNewInstance@C3DMeshFileSubMeshChunk@@UBE...` | same | same | EQ 85 B |
| 0x00AB9CE0 | `?CreateNewInstance@C3DMeshFileTransformationChunk@@UBE...` | same | same | EQ 108 B |
| 0x00AB9F00 | `?CreateNewInstance@C3DMeshFileBoneChunk@@UBE...` | same | same | EQ 87 B |
| 0x00ABC6E0 | `?CreateNewInstance@C3DMeshFileGroupChunk@@UBE...` | same | same (VT_ACCEPT, below) | EQ 90 B |
| 0x00ABFFB0 | `?CreateNewInstance@C3DMeshFileMapChunk@@UBE...` | same | same | EQ 85 B |
| 0x00AC0FC0 | `?CreateNewInstance@C3DMeshFileMaterialChunk@@UBE...` | same | same | EQ 84 B |

(factory selves all end `@@UBEPAVCChunkedFileChunk@@XZ`; the old ones `@@QAEPAVCChunkedFileChunk@@XZ` or `@@QAEPAVCChunkedFileSuperChunk@@XZ`.)

Evidence and checks:
- **Identity:** each address sits in the retail vftable slot given (rebuild/manifest/rtti-vtables-full.tsv; per-row Identity note), and the
  spelling is in the Ego_r name set (GetAsSuperChunk x4 at Ego_r 0x00C1BE10 / 0x00C1BE20 / 0x00C1BE90 / 0x00C1BEA0; InitNewInstance at
  0x00C1D310) and FableWin's. The const / non-const pairs follow the PDBs' order and the slots: slot 5 is the const overload and slot 6 the
  non-const one, as VC7.1 lays out overloads (0x00AA8460's own call through +0x18 is the non-const one).
- **The factory route:** retail's "factory" is the prototype chunk itself. Slot 9 is the class's public const virtual CreateNewInstance, and
  its slot-10 call (`call [eax+28h]` on `this`) is the chunk's own protected virtual InitNewInstance. The row-local `CChunkedFileChunkFactory` /
  `...Factory` structs and the local `CChunkedFileChunk` / `CChunkedFileSuperChunk` / `C3DMeshFileChunk` / `CCharString` models are gone.
  The bases are the shared retail headers (FABLE_RETAIL_CCHUNKEDFILECHUNK / _CCHUNKEDFILESUPERCHUNK, FABLE_RETAIL_CCHARSTRING), so the
  emitted `??_7` names every inherited slot. Each class keeps its row-local retail-layout model with its vftable's PDB virtuals declared
  (HDR_AS_HEAD). The shared class headers declare the default constructor out of line, where retail expands it in the factory
  (e.g. C3DMeshFileTransformationChunk.h: "Default constructor out of line (0x00AB9BE0)"). 0x00AA4B00 is the exception: its header's retail
  branch has the inline constructor, and the row now uses it. A per-class local model there would have gained a shared-header warning
  (step 1e, dry run).
- **vtgate2:** with the kit's tables applied, every factory's `??_7` reads GATE2 OK on all 11 slots. HEAD's objects emitted 9 slots, with
  slots 1 / 3 / 4 / 5 / 6 as `v<N>` placeholders. The exception is 0x00ABC6E0: slot 0's `??_G` bytes read NEQ against the retail slot,
  exactly as its HEAD object reads (the NOTE line). VT_ACCEPT.tsv records that verdict (`logs/vt_00abc6e0.expected`): improvement-only, no new
  BAD line, slots 5 / 6 / 9 / 10 added OK.
- **0x00AA8460's callee:** the registered-types copy is the STLport `CArray<CCountedPointer<CChunkedFileChunk> >` operator= at 0x00AA9330,
  bound under the row-local stand-in `??4CRetailChunkArray@@QAEAAU0@ABU0@@Z`. The row keeps that view, so the spelling does not change.
  It is handed to agent B (`$S/p4a/for_B.tsv`).
- **Tests:** the 15 tests are unchanged self-contained host tests (they reference no row symbol).
- **Includers:** none of the 15 row files is included anywhere (include_gate). **Pending overlap:** no pending kit names any of the rows.
  **Verbatim TU copies (R5):** none.

## Tables
- reloc_bindings: 1 replace, `??_7C3DMeshFileXTextureIndexChunkRetail@@6B@` -> `??_7C3DMeshFileXTextureIndexChunk@@6B@` at 0x0129E1F8
  (witness 0x00AA4B00). The class spelling was already bound there from 0x00AA5C80. Multi-target 44 -> 44.
- self_symbols: 15 respelt (SELF_SYMBOLS.tsv; MATCH for the four 3-byte GetAsSuperChunk rows, RELOCATION_MATCH for the rest). Two shared
  stand-in selves go: step 3c 1,025 -> 1,023.

## Gates (`logs/land_check.log`, run 3)
- **1:** include_gate 15 paths, 0 includer lines, 0 not carried; 1e 0 gained warnings, 9 notes (HDR_GATE.txt: the PDB virtuals added to
  the factories' row-local class models, which have shared headers; notes, not stops). Step 2 flags bad 0.
- **3c:** self_symbols symbols at 2+ addresses **1,025 -> 1,023** (the two shared GetAsSuperChunk stand-ins); 15 respelt selves, 0
  descriptive lines left on an old spelling. Multi-target 44 -> 44.
- **3d:** 14 symbols leave the tables; each has 0 landed definers or references, 0 uncleared. 3b: 0 residual binders.
- **4:** 15 / 15 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; HDR_AS_HEAD for the 11 rows that keep row-local models).
- **5:** pk_all EQ 21, NOADDR 70, **NEQ 0**; debt copies changed 0; 2 owner NEQ copies their HEAD objects also have, unchanged. No-home
  copies: 0 stopping, 1 listed, unreached (`logs/NOHOME_gained.txt`): 0x00AA4B00's inline `??0C3DMeshFileXTextureIndexChunk@@QAE@XZ` from
  the shared header (HEAD's object emitted the same constructor as `??0C3DMeshFileXTextureIndexChunkRetail@@QAE@XZ`).
- **6:** vtgate2: 10 objects with a vftable, 9 OK, 1 as recorded in VT_ACCEPT.tsv (0x00ABC6E0, above).
- **6b:** strong-definition 0 clashes; 10 HEAD debt lines, all pre-existing: the factories' pick-any copies of their classes' inline
  `??0` / `??1` against the strong homes (e.g. 0x00AB9BE0 `??0C3DMeshFileTransformationChunk@@QAE@XZ`). HEAD's objects have the same copies;
  this kit does not change them. Definer census: 0 landed objects outside the kit define any of the 15 new selves; **OUTSIDE: 0.**
- **7d:** LEAFEQ PASS 15 / 15.
- **7b owner link:** kit LNK2005 / LNK1169 0, against **HEAD 3 lines (2 LNK2005 + LNK1169)**: 0x00AA7630 / 0x00AA7640 and 0x00AA76B0 /
  0x00AA76C0 each defined their one shared stand-in name strongly. The class selves remove them. Gained 0.
- **8:** moves 16 == expected 16; 0 addresses gain a spelling. 8b: 0 T3 lines added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 1; 3d uncleared 0.
- Multi-target and step 3c: 44 -> 44; 1,025 -> 1,023. LNK2005: 0 gained, 2 removed (kept apart from LNK1169, which goes with them).

## T3
- Added: none.
- To strike after landing (coordinator), each closed by this kit:
  - `nf422 0x00AA76B0, 0x00AA76C0, 0x00AA8460 self CChunkedFileSuperChunk::GetAsSuperChunk ... and InitNewInstance ...`;
  - `nf320 0x00AA8460` and `nf321 0x00AA8460` (skipped-port InitNewInstance);
  - `nf324 0x00AA7630`, `nf324 0x00AA7640`, `nf324 0x00AA76B0`, `nf324 0x00AA76C0` (skipped-port GetAsSuperChunk).
- The other nf422 lines (0x00A9A2E0 / 0x00A9CE20, 0x00A4FE60, 0x00A99FE0 / 0x00A9CB20) are about the root-chunk deleting destructors and
  table / catalog items; this kit does not touch them.

## Landing block
Queue subject: `land: E3 fourth kit, the chunk-base GetAsSuperChunk / InitNewInstance stand-ins and 10 CreateNewInstance factories move onto their RTTI classes (PLAN4 kit P4A_E3D)`

Body: 15 rows respelt in place (rtti_identified -> agree_pdb), plus the vftable datum 0x0129E1F8 (split_fixable -> agree_pdb): 16 tracker
moves. Five chunk-base stand-ins (two free names shared by four addresses, and a _Retail InitNewInstance) take their Ego_r / FableWin
spellings on the shared retail chunk headers. 10 mesh-chunk factories become their classes' const virtual CreateNewInstance, and their
vftables now read every slot OK (0x00ABC6E0 keeps its HEAD slot-0 note under VT_ACCEPT). One reloc_bindings replace; step 3c 1,025 -> 1,023.
No shared header changed and no source renamed. Yield 15 of 23 screened (65 %). Strike nf422 (the 0x00AA76B0 / 0x00AA76C0 / 0x00AA8460
line), nf320 / nf321 0x00AA8460 and nf324 x4 after the landing.
