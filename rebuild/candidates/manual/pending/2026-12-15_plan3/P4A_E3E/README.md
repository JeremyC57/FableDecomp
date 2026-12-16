# PLAN4 kit P4A_E3E: three slot-8 WriteToFile stand-ins, a slot-1 GetChunkDescription stand-in and 4 CreateNewInstance factories move onto their RTTI classes (11 tracker moves)

Staged and gated; nothing is landed. PLAN4 wave 3, agent A: the fifth E3 kit, on the coordinator's order after P4A_E3D. The order was to
respell the vftable-slot stand-in selves that kept 8 of E3D's factories out, then run those factories in the same kit. 0x00AAA0C0 stays out
(cl hang).

- Gated on origin tip 6230625ce2, which contains P4A_E3D's landing eeb99a934b and P4B_TOOLS_PROC2 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line
  is `KIT_P4A_E3E_GATES_PASS` (run 2; run 1 passed on 5ac9ddab16 with the same numbers, before the gate script changed).

**Tracker moves: 11.** 8 rows move rtti_identified -> agree_pdb. The 3 vftable datums 0x0129E238 / 0x0129E2BC / 0x0129E2FC move
split_fixable -> agree_pdb: their stand-in binder spellings `??_7C3DMeshFileX...ChunkRetail@@6B@` are replaced. EXPECTED_MOVES.tsv equals
the tracker at step 8. The numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`). No address gains a spelling.

| tracker moves | count |
|---|---:|
| per kit (P4A_E3E) | 11 |

## Yield on the screened basis: 8 closed of 17 screened (47 %; threshold 40 %)
Screened: E3D's 7 set-aside factories other than 0x00AAA0C0, the 3 slot-8 `_Methods` stand-ins, and the 7 other slot stand-ins of the
remaining factories' vftables (`$S/p4a/e3d/slots_all.txt`). The datum moves are not counted in the yield.

| kind | screened | closed | set aside (measured blocker) |
|---|---:|---:|---:|
| slot-8 WriteToFile `_Methods` stand-ins (0x00AA4C00 / 0x00AA4B50 / 0x00AA4B90) | 3 | 3 | 0 |
| other slot stand-ins (0x00AA7230; 0x00AA7370, 0x00AA6A60; 0x00AC3960, 0x00AC2970, 0x00AC2920; 0x00AC6290) | 7 | 1 | 6 |
| CreateNewInstance factories | 7 | 4 | 3 |
| **total** | **17** | **8** | **9** |

Passed 8, failed 0 at the gate. Set aside, with no build round past the one measurement and no T3 line added (they stay in the untried pool
with these blockers):
- **0x00AA59C0** C3DMeshFileXVertexDataChunk factory: the port is byte-EQ (105 B), and with 0x00AA7230 respelt every slot names its real
  self. But the object gains an out-of-line `??1C3DMeshFileXVertexDataChunk@@UAE@XZ` and a 30-byte `??_G` that calls it. Retail's slot 0
  (0x00AA7250, 48 B) has the implicit destructor inlined. HEAD's object has neither copy, so these are gained copies the leaf reaches
  through `??_7`. The landed 0x00AA7250 row gets the inlined form only through its own MakeOne / KillOne helpers (a qualified explicit destructor call); a factory row has no such call.
- **0x00AA5B30** C3DMeshFileXUVTangentChunk factory: the same shape (two CArray members, inline constructor, so the object emits the
  vftable), and slot 0 0x00AA7370 is a T3 nf311 port and slot 7 0x00AA6A60 a CArray body port. Set aside without a build.
- **0x00AC29C0** C3DMeshFilePartitionChunk factory: slots 0 / 7 / 8 (0x00AC3960, 0x00AC2970, 0x00AC2920) are a free stand-in and two
  T3 nf320 / nf322 body and callee ports, and the class header has no retail branch.
- **0x00AC6290** C3DMeshFileEngineMaterialChunk `??_G` (free stand-in): not needed for 0x00AC6180 (below). An Option S thin row on the
  constructor TU 0x00AC56F0 does not close it. That TU's `??_G` is 40 bytes and inlines the member destructors. Retail's is 30 bytes and
  calls the out-of-line `??1` 0x00A9D270. It needs a ctor-row port, not a respell. (The tip's self_symbols.tsv has no line at 0x00A9D270,
  whose row's Leaf is `??1C3DMeshFileEngineMaterialChunk@@UAE@XZ`.)

## Rows (8 owners, in place; no source renamed; no shared header changed)
| row | new self (Ego_r + FableWin name sets) | was | model | leaf |
|---|---|---|---|---|
| 0x00AA4C00 | `?WriteToFile@C3DMeshFileXMappingInfoChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z` (slot 8) | `?WriteToFile@C3DMeshFileXMappingInfoChunk_Methods@@QBE...` | C3DMeshFileXMappingInfoChunk.h retail branch + CDataOutputStream.h | EQ 33 B |
| 0x00AA4B50 | `?WriteToFile@C3DMeshFileXBoundingSphereChunk@@UBE...` (slot 8) | `..._Methods@@QBE...` | C3DMeshFileXBoundingSphereChunk.h retail branch + CDataOutputStream.h | EQ 57 B |
| 0x00AA4B90 | `?WriteToFile@C3DMeshFileXBoundingBoxChunk@@UBE...` (slot 8) | `..._Methods@@QBE...` | C3DMeshFileXBoundingBoxChunk.h retail branch + CDataOutputStream.h | EQ 79 B |
| 0x00AA7230 | `?GetChunkDescription@C3DMeshFileXVertexDataChunk@@UBE?BVCCharString@@XZ` (slot 1) | `?GetChunkDescription@C3DMeshFileXVertexDataChunk_Methods@@QBE?AVCCharString@@XZ` | C3DMeshFileXVertexDataChunk.h retail branch; CCharString from fable_string.h | EQ 25 B |
| 0x00AA4C30 | `?CreateNewInstance@C3DMeshFileXMappingInfoChunk@@UBEPAVCChunkedFileChunk@@XZ` (slot 9) | `?CreateNewInstance@C3DMeshFileXMappingInfoChunkFactory@@QAE...` | the class header's retail branch (its inline constructor) on the shared chunk bases | EQ 69 B, `??_7` mapped |
| 0x00AA4FB0 | `?CreateNewInstance@C3DMeshFileXBoundingSphereChunk@@UBE...` (slot 9) | `...Factory@@QAE...` | same | EQ 79 B, `??_7` mapped |
| 0x00AA5250 | `?CreateNewInstance@C3DMeshFileXBoundingBoxChunk@@UBE...` (slot 9) | `...Factory@@QAE...` | same | EQ 85 B, `??_7` mapped |
| 0x00AC6180 | `?CreateNewInstance@C3DMeshFileEngineMaterialChunk@@UBE...` (slot 9) | `?CreateNewInstance@C3DMeshFileEngineMaterialChunkFactory@@QAEPAUC3DMeshFileChunk@@XZ` | C3DMeshFileEngineMaterialChunk.h retail branch (constructor out of line, 0x00AC56F0) | EQ 46 B |

Evidence and checks:
- **Identity:** each address sits in the retail vftable slot given (rebuild/manifest/rtti-vtables-full.tsv; per-row Identity note). The
  spelling is in the Ego_r and FableWin name sets, and each class header's retail branch already declares the virtual. The return types
  follow the PDBs: `const CCharString` (`?BV`) for GetChunkDescription, as the landed siblings 0x00AA7050 / 0x00AA7350.
- **The slot-8 rows** take the landed 0x00AA4AF0 C3DMeshFileXTextureIndexChunk::WriteToFile form. The local CChunkedFileChunk /
  C3DMeshFileChunk / CDataOutputStream / CCharString / factory models are gone. The members are the header's (Center / Diagonal are
  C3DVector), and the writers are CDataOutputStream.h's WriteULONG / WriteFloat. Their callee spellings and addresses do not change
  (`?WriteFloat@CDataOutputStream@@QAEXM@Z` 0x00993EE0 was already bound).
- **0x00AA7230:** HEAD's TU defined a strong stand-in body of `??0CCharString@@QAE@PBDJ@Z` (T3 nf318 / nf321). The row now only declares
  the constructor (the shared fable_string.h), so the body is gone and the object references 0x0099EBF0's self, which the tables already
  bind. The behaviour test linked that body, so it is rewritten on the 0x00AA7050 test's pattern: it defines the constructor and asserts
  "Vertex Buffer Data", length -1, one call, into the return slot (`replace` in FILES.tsv).
- **The factories:** retail's "factory" is the prototype chunk itself, as in P4A_E3D. Slot 9 is the class's public const virtual
  CreateNewInstance, and its slot-10 call is the chunk's own protected virtual InitNewInstance. 0x00AA4C30 / 0x00AA4FB0 / 0x00AA5250 use
  their class headers' retail branches, whose inline constructors are retail's (the P4A_E3D 0x00AA4B00 pattern). The row-local
  `...Retail` classes are gone, so 0x0129E238 / 0x0129E2BC / 0x0129E2FC bind the class spelling only.
- **0x00AC6180 was never blocked by its slot 0.** The class's constructor is out of line (0x00AC56F0) and stores the vptr there, so
  this TU emits no vftable and the free `??_G` stand-in at slot 0 does not matter (E3D's README listed it as the blocker).
- **vtgate2:** every factory `??_7` reads GATE2 OK on all 11 slots, with `??_G` bytes EQ against retail slot 0 (30 B). HEAD's objects
  emitted 8 slots with `v<N>` placeholders.
- **Includers:** none of the 9 files is included anywhere (include_gate). **Pending overlap:** no pending kit names any of the rows.
  **Verbatim TU copies (R5):** none. **descriptive_names:** no line on any old spelling.

## Tables
- reloc_bindings: 3 replaces, `??_7C3DMeshFileX{MappingInfo,BoundingSphere,BoundingBox}ChunkRetail@@6B@` ->
  `??_7C3DMeshFileX...Chunk@@6B@` at 0x0129E238 / 0x0129E2BC / 0x0129E2FC (witnesses 0x00AA4C30 / 0x00AA4FB0 / 0x00AA5250). The class
  spellings were already bound there from 0x00AA5C80. Multi-target 44 -> 44.
- self_symbols: 8 respelt in place (SELF_SYMBOLS.tsv). Step 3c 1,023 -> 1,023: the old selves were one address each.

## Gates (`logs/land_check.log`, run 2)
- **1:** include_gate 9 paths, 0 includer lines, 0 not carried. 1e: 0 gained warnings, 1 note (HDR_GATE: the rewritten 0x00AA7230 test
  models C3DMeshFileXVertexDataChunk locally, as the 0x00AA7050 test does; a test note, not a stop). Step 2 flags bad 0.
- **3:** 3 replaces, 0 misses. **3c:** self_symbols symbols at 2+ addresses 1,023 -> 1,023; 8 respelt selves, 0 descriptive lines left on an
  old spelling. Multi-target 44 -> 44.
- **3d:** 11 symbols leave the tables; 0 are still a live self; 0 landed candidate objects define or reference them. 3b: 0 residual binders.
- **4:** 8 / 8 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; no HDR_AS_HEAD row: no row keeps a local model).
- **5:** pk_all EQ 3, NOADDR 5, **NEQ 0**; debt copies changed 0. No-home copies: 0 stopping, 5 listed, unreached (`logs/NOHOME_gained.txt`).
  The listed copies are the factories' inline `??0C3DMeshFileX...Chunk@@QAE@XZ` from the shared headers (HEAD's objects emitted the
  same constructors under the `...Retail` names) and `??0C3DVector@@QAE@MMM@Z` (the headers' `Center(0.0f,0.0f,0.0f)` initialisers),
  all inlined into the leaf.
- **6:** vtgate2: 3 objects with a vftable, 3 OK, 0 VT_ACCEPT lines.
- **6b:** strong-definition 0 clashes, 0 HEAD debt. Definer census: 0 landed objects outside the kit define any of the 8 new selves;
  **OUTSIDE: 0.**
- **7d:** LEAFEQ PASS 8 / 8. **7b owner link:** kit LNK2005 / LNK1169 0, HEAD 0; gained 0.
- **8:** moves 11 == expected 11; 0 addresses gain a spelling. 8b: 0 T3 lines added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 5; 3d uncleared 0.
- Multi-target and step 3c: 44 -> 44; 1,023 -> 1,023. LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.

## T3
- Added: none.
- To strike after landing (coordinator), each closed by this kit:
  - `alias1 0x00AA4B50`, `alias1 0x00AA4B90`, `alias1 0x00AA4C00`, `alias1 0x00AA7230` (the measured self respells);
  - `nf318 0x00AA4B50`, `nf318 0x00AA4B90`, `nf318 0x00AA4C00` (the alias rows' local models), `nf318 0x00AA7230` (the same-TU CCharString body);
  - `nf321 0x00AA4B50`, `nf321 0x00AA4B90`, `nf321 0x00AA4C00`, all "held". The hold cause is gone: no T3 column-2 line for WriteFloat
    0x00993EE0 remains, `?WriteFloat@CDataOutputStream@@QAEXM@Z` is bound there, and the callee spellings are unchanged.
  - `nf321 0x00AA7230` (held: its literal half was fixed by NF413, and this kit removes the stand-in ctor body half).
- Left: `route4-identity 0x00AA7370` and `nf311 0x00AA75C0` (0x00AA5B30's slot 0), and the nf320 / nf322 / nF325 0x00AC2920 / 0x00AC2970 lines.

## Landing block
Queue subject: `land: E3 fifth kit, three slot-8 WriteToFile stand-ins, a GetChunkDescription stand-in and 4 CreateNewInstance factories move onto their RTTI classes (PLAN4 kit P4A_E3E)`

Body: 8 rows respelt in place (rtti_identified -> agree_pdb), plus the vftable datums 0x0129E238 / 0x0129E2BC / 0x0129E2FC (split_fixable ->
agree_pdb): 11 tracker moves. The `_Methods` stand-ins of C3DMeshFileXMappingInfoChunk / XBoundingSphereChunk / XBoundingBoxChunk::WriteToFile
and C3DMeshFileXVertexDataChunk::GetChunkDescription take their Ego_r / FableWin spellings on the shared retail headers (0x00AA7230 loses its
same-TU CCharString constructor body). The factories of the three X chunks and of C3DMeshFileEngineMaterialChunk become their classes'
const virtual CreateNewInstance; the three emitted vftables read every slot OK. Three reloc_bindings replaces; step 3c 1,023 -> 1,023. No
shared header changed and no source renamed. Yield 8 of 17 screened (47 %). Strike alias1 x4, nf318 x4 and nf321 x4 (0x00AA4B50 / 0x00AA4B90
/ 0x00AA4C00 / 0x00AA7230) after the landing.
