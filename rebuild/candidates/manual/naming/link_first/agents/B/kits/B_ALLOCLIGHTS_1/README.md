# B_ALLOCLIGHTS_1: CShaderRenderManager::AllocateLights 0x0098B420 leaves its local model for the shared headers and binds the vector<CLightInfo>(n) ctor 0x0098CCC0; its __copy callee 0x0098C2F0 takes the STLport spelling

REVIEW: header edits (two guarded default-off opt-ins, one moved size assert pinned with pin_asserts.py) and a binder port of a row-local class
model (0x0098B420); self respell off a descriptive name (0x0098C2F0). 0x0098C2F0 is carried under A's batch-3 ruling (3) (CX1_owned, not in
CX1's flight; in B3's INFLIGHT before staging).

Account B link-first kit (B3, group 2: 0x0098CCC0 split_fixable; family rows carried). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_ALLOCLIGHTS_1.tsv`, `logs/edits.patch`). Built at 962cc911d8. Gated at f9e63c1f91.

**Problem.** std::vector<CShaderRenderManager::CLightInfo>::vector(size_type) 0x0098CCC0 carries its STLport spelling, but its caller
CShaderRenderManager::AllocateLights 0x0098B420 was a local model (CLight / CLightVector / C4DVectorVector / pool stand-ins with same-TU noinline
bodies) that bound `??0CLightVector@@QAE@K@Z`, `?LightCopy@@...` for 0x0098C2F0, and `?erase@C4DVectorVector@@...` / `?_M_fill_insert@C4DVectorVector@@...`
for 0x0098CF70 / 0x0098D360. 0x0098C2F0's own self was the descriptive `?Copy_SElement56_0098c2f0@@...` over a local POD.

**Evidence.** FableWin.pdb 0x03038AA0 (AllocateLights, /Od) calls in order: CArray<CLightInfo>(n), copy(Lights, .., old.begin()), FreeAll,
AllocateType<CLightInfo>, copy(old.begin(), old.end(), Lights), CLightInfo(), fill, AllocateType<C4DVector>, C4DVector(1,1,1,1), resize,
~CArray. Retail 0x0098B420 calls 0x0098CCC0, 0x0098C2F0 twice (0x0098B45A, 0x0098B4D5), FreeAll 0x00A5C720, Allocate 0x00A5C910 (twice),
erase 0x0098CF70 / _M_fill_insert 0x0098D360 (resize inline), free. Both copies are CLightInfo* -> CLightInfo* with the STLport vector, and
/OPT:NOICF keeps one body per instance, so 0x0098C2F0 is std::__copy<CLightInfo*, CLightInfo*, int>. The resized member is retail +0x1A0 =
LightAttenuations (Ego_r 0x1AC, less 8 before Lights and 4 for LightGlobals' 12-byte STLport vector; FableWin resizes its LightAttenuations).

**Rows (2, all in band).**
- 0x0098B420 binder port onto engine/CShaderRenderManager.h + stlport/fable_containers.h (existing opt-ins STLP_COPY, STLP_COPY_NOINLINE,
  STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE, STLP_VECTOR_ERASE_RANGE_OUTOFLINE, CARRAY, CSIMPLEMEMORYPOOL_FREEALL; new CSHADERGENERICLIGHT_CTOR and
  CSHADERRENDERMANAGER_CLIGHTINFO_CTOR). RELOCATION_MATCH (as at HEAD), pk_all NEQ 0; its pick-any copies grade EQ at 0x0098CCC0 (vector ctor),
  0x0098C2F0 (__copy), 0x0098DA90 (resize), 0x00405C10, 0x00987670, 0x004038C0. erase is declared only: the visible-noinline form emits a copy
  that calls __copy out of line, while retail's 0x0098CF70 expands its C4DVector copy.
- 0x0098C2F0 self respell `??$__copy@PAVCLightInfo@CShaderRenderManager@@PAV12@H@std@@YIPAVCLightInfo@CShaderRenderManager@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z`:
  explicit instantiation of the header's random-access __copy (STLP_COPY_NOINLINE) on the shared CLightInfo. MATCH.
- Behaviour tests are self-contained models and are left unchanged. No landed row includes either row file.

**Headers.** Add-only, default off (build `--headers`: 301 includers, 2 differ, both kit rows):
- engine/CShaderGenericLight.h FABLE_RETAIL_CSHADERGENERICLIGHT_CTOR: `CShaderGenericLight() : Size(0) { }` (FableWin.pdb ??0CShaderGenericLight@@QAE@XZ;
  inline in retail, the only store of the default light part in 0x0098CCC0). Its size assert, moved by the insertion, is pinned
  `FABLE_STATIC_ASSERT_AT(14, ...)` (pin_asserts.py; GOTCHAS landing fz).
- engine/CShaderRenderManager.h FABLE_RETAIL_CSHADERRENDERMANAGER_CLIGHTINFO_CTOR (default branch): CLightInfo with
  `CLightInfo() : IsEnabled(false), UpdateFlag(true) { }` (FableWin.pdb ??0CLightInfo@CShaderRenderManager@@QAE@XZ; inline in retail).
No flags changed.

**Names.** AllocateLights and the vector ctor are PDB / STLport spellings already landed. The __copy spelling is in no PDB set (Dinkumware):
DESCRIPTIVE.tsv adds it (`one-source:caller-binding`). Old spellings: definer_check 4 deletes, 0 kept.

**Link items cleared.** 0x0098CCC0 (split_fixable) and 0x0098C2F0 (split_unknown). 0x0098CF70 / 0x0098D360 lose this binder's stand-in
spellings but stay split (0x0098B2C0 still binds `CLightGlobalArray` stand-ins: next family step).

**Home changes.** None.

**In band / out of band.** All rows and targets are in band; homes of graded copies 0x00405C10 / 0x004038C0 are out of band (no edit).
0x0098C2F0 is in CX1_owned.txt (carried under A's batch-3 ruling (3)); no other pause hit.

**Moves.** EXPECTED_MOVES.tsv (2): 0x0098C2F0 split_unknown -> agree_descriptive; 0x0098CCC0 split_fixable -> agree_pdb (tracker run with the
kit's TABLE_CHANGES, SELF_SYMBOLS and DESCRIPTIVE lines applied).

**Left.** 0 lines.

## Landing
- Queue subject: `land: CShaderRenderManager::AllocateLights 0x0098B420 leaves its local model for the shared headers, binding vector<CLightInfo>(n) 0x0098CCC0; __copy 0x0098C2F0 takes its STLport spelling, 2 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B3; 0x0098C2F0 carried under A's batch-3 ruling (3)): 0x0098B420's local CLight / CLightVector model bound stand-in ctor, copy, erase and fill-insert spellings, splitting 0x0098CCC0. It now builds on CShaderRenderManager.h and fable_containers.h (two new default-off inline-ctor opt-ins for CShaderGenericLight / CLightInfo, one moved assert pinned); 0x0098C2F0 leaves Copy_SElement56 for std::__copy<CLightInfo*, CLightInfo*, int>, the one instance both retail calls reach (descriptive one-source:caller-binding). RELOCATION_MATCH / MATCH, pk_all NEQ 0, pick-any copies EQ at their homes.`
