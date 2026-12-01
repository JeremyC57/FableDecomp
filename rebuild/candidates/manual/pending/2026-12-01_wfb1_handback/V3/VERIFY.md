# V3 — adversarial verification of wfb1 pool 3, batch B3 (porter WFB1P3) — 2026-12-01

Verdict: 6 of the 7 rows the porter calls ready may land; 0x0088E340 is blocked (B1: it keeps a row-local CWorldMap that the engine
header could replace, and it is HEADER_POLICY under strict). One `fix` on the hand-back (T3_PULL misses line 3163), the rest are notes;
two of the notes are the porter's open rulings (RN-B3-1, RN-B3-4) with what I measured for each, and RN-B3-3 is answered by my own
re-read of the SDK library. Everything below is from my own compiles and reads under V3/ (sandbox V3/work/rsroot,
the porter's tools copied to V3/tools with the folder path changed); the porter's folder was only read. Landing marker absent before
each compile. The repo sources of the 7 rows were cmp-equal to the porter's orig/ before my run and again after my last gate (marker absent).

Rows: 0088e340 GetRegionName, 00aeaad0 GetRandomSeed, 00af89a0 ~CDynamicObjectHeap<24,853>, 00b49640 ~CDynamicObjectHeap<56,16>,
00c0c930 (_strlwr caller), 00c5e420 ~CSalEvent, 0122aad0 (atexit destructor of CNavQuadTree::BlockedNode).

## The seven checks
1. Purity (crawl/purity.py classify + baked_data_addresses + baked_string_addresses, called directly): HEAD sources genuine-kind with one
   baked address each (0x13bd804, 0x13d2e10, 0x129f638, 0x12a20fc, 0x1440030, 0x12b90e8, 0x129cbbc) = `baked_address` x 7; new sources
   `genuine` x 7 with an empty baked list. The new sources name addresses only in comments (stripped by the grader).
2. vland --recheck-landed, stock, my own HEAD payload (recheck.py; JSON-equal to the porter's head/payload.json):
   non-strict HEAD 6 RELOCATION_MATCH + 1 MATCH (00aeaad0), PASS x 7; new RELOCATION_MATCH PASS x 7 (0088e340 with tests/0088e340_test.cpp).
   Strict (LANDVERIFY_STRICT_HEADERS=1): HEAD HEADER_POLICY on 0088e340, 00af89a0, 00b49640, 00c5e420 and 3 matches; new HEADER_POLICY on
   0088e340 only, 6 RELOCATION_MATCH PASS. Not worse anywhere. Logs: evidence/vland_B3{h,n}.txt, evidence/strict_B3{h,n}.txt.
3. The new relocation (maskcmp on my objects: MASKED_EQUAL x 7, 0 differing bytes outside relocation fields, every HEAD relocation kept,
   exactly one new DIR32 per row against the symbol itself, addend 0, where HEAD's bytes hold the baked value; `.drectve` equal x 7):
   - 0088e340 off 0x2C `?NullString@CCharString@@2V1@A` = 0x013BD804. egod_carved_names (one PDB). Table: single target 013bd804, witness
     0122a5e0, which is the landed atexit destructor of CCharString::NullString (Ego_r + FableWin name it). The address also carries three
     invented spellings in the table (g_EmptyQuestName, g_defaultQuestName, g_EmptyName; data_vas quotes the first): the row binds the PDB one.
   - 00aeaad0 off 1 `?RandomSeed@NParticleEngine@@3KA` = 0x013D2E10. egod_carved_names (one PDB); of the 11 `@NParticleEngine@@3` data
     names in that set it is the only unsigned long, and the function is ?GetRandomSeed@NParticleEngine@@YIAAKXZ (Ego_r + FableWin),
     returning unsigned long&. The table already places the namespace's neighbouring globals at 013d2e14, 013d2e1c, 013d2e24 and
     013d2e2c (PEmitterDatabase, PEmitterManager, PPSCManager, PEnvironmentInteraction), so 0x013D2E10 sits in that block. No table line before (add). No engine header declares it, so the row-local `extern` is the only form.
   - 00af89a0 off 5 `??_7?$CDynamicObjectHeap@$0BI@$0DFF@@@6B@` = 0x0129F638; 00b49640 off 5 `??_7?$CDynamicObjectHeap@$0DI@$0BA@@@6B@` =
     0x012A20FC. Both egod_carved_names; data_vas RTTI lines; table single-target lines (witness 00af8700 / 00b49710).
   - 00c0c930 off 0xD `__imp___strlwr` = 0x01440030. data_vas line 5620 `IAT MSVCR71.dll!_strlwr`; the landed sibling 0x00C0C910 binds
     `__imp___strupr` 0144002c the same way. An import name, not a PDB name (the tracker's std rule: agree_std in the dry run).
   - 00c5e420 off 0xA `??_7CSalEvent@@6B@` = 0x012B90E8. In no PDB set (GameCODA has none). Table line already there (witness 00c5ed90),
     data_vas `bound`. I re-read the SDK myself (RN-B3-3): CODAApi.lib member `.\Release\SalOutputKS.obj` defines `??1CSalEvent@@UAE@XZ`
     and `??_7CSalEvent@@6B@`; its ??1CSalEvent COMDAT is 32 bytes and MASKED_EQUAL to my new leaf with the same 2 relocations; its
     vftable is 4 bytes, one slot `??_ECSalEvent@@UAEPAXI@Z`, the same as the copy my object emits. So neither name is made up.
   - 0122aad0 off 6 `??_7CANavQuadTreeNode@@6B@` = 0x0129CBBC. egod_carved_names; data_vas RTTI; table single target (witness 00a19c00).
   New selves: ??1?$CDynamicObjectHeap@$0BI@$0DFF@@@UAE@XZ and ??1?$CDynamicObjectHeap@$0DI@$0BA@@@UAE@XZ are fablewin_pdb_names only
   (one PDB each); ??1CSalEvent@@UAE@XZ is the SDK name above (DESCRIPTIVE.tsv, basis one-source:gamecoda-sdk, the basis 220 lines of
   descriptive_names.tsv already use).
4. What the new objects define (llvm-nm, llvm-readobj COMDAT selections, pk_all --leaf --addrs, witness501s slots_obj + derive):
   - pk_all: 0 NEQ on all 7; `# leaf` = each row's Leaf. EQ at retail: ??_G heap 43/43 at 00af8a40 and 00b49710, ??_GCSalEvent 52/52 at
     00c5e440, ?Close@CSalEvent 26/26 at 00c5e130, ??_GCANavQuadTreeNode 36/36 at 00a19c00, ??_GCNavBlockedQuadTreeNode 36/36 at 00a7d990.
     NOADDR, leafref n / reach n: ??1CANavQuadTreeNode, ??1CNavBlockedQuadTreeNode (pick-any), ?DestroyCSalEvent (strong).
   - Every gained definition is a pick-any (`Any`) COMDAT except the two NoDuplicates functions: the harness
     ?DestroyCSalEvent@@YAXPAVCSalEvent@@@Z (spelled nowhere in rebuild/src or rebuild/include) and 0122aad0's unchanged self.
     The new ??1 selves and DestroyCSalEvent are in no Leaf line, self_symbols line or table line.
   - Vftables (one per object, 4 objects): heap <24,853> and <56,16> 2 slots each = rtti-vtables-full (00af8a40 / 00af8780, 00b49710 /
     00b48e10); CANavQuadTreeNode 23 slots, every slot on retail's target (slot_match_exact 20 with the heap slots, 11 __purecall included);
     CSalEvent 1 slot (no RTTI line; extent from the SDK object, slot 0 target 0x00C5E440 as NF415's HOLD_ROWS records the retail dword).
     My derive gives the porter's 7 slot adds exactly (5 applied, 2 withheld). evidence/slot_PAIRS_own.tsv.
   - Definer link: read, not re-run (the porter's sets include the five outside definers 00af8a40, 00b49710, 00c5e440, 00a19c00, 00a7d990;
     1 duplicate on both sides, ?MakeOne between the last two; the plant shows on both sides).
5. Row-local class for a header class (R520-2): none introduced, but 0088e340 keeps one the header could replace (block B1). 00af89a0, 00b49640, 00c5e420 and 0122aad0 drop their stand-in models for
   the engine headers. Two HEAD models stay, byte-unchanged from orig/ (B1 for 0088e340, note N3 for 00c0c930).
6. `__asm` / `naked` / `_emit` / `volatile`: none in rows/ or tests/.
7. Hand-back shape: RESULTS.tsv one header + 7 lines, verdict ACCEPT, old = new for the 4 unchanged selves; UNITS 7 own units, kind `-`;
   TABLE_CHANGES 7 adds / 4 deletes, each witnessed by a run row; adds are ?RandomSeed (Ego_d), ??_E heap <56,16> (Ego_r), four
   CANavQuadTreeNode slot names (FableWin, each the target's own agree_pdb self) and __imp___strlwr (import name); no made-up add. The
   four deleted spellings occur in no other file of rebuild/src or rebuild/include. EXPECTED_MOVES.tsv = the 8 status-changing lines of
   tracker/trkdiff_B3.tsv (the tracker run itself read, not re-run). No binaries, oracle.tsv or file over 300 KB outside work/. The 7
   lock files read `released`. T3 scan in any column over the rows, every relocation target and every gained-copy address: the 12 lines
   of T3_PULL.tsv, column 2 verbatim, plus the one missing line below.
Layout (laymove r3, own run): 4 SAME_OFFSET numeric lines; 3 sizeof DIFF lines (4-byte HEAD stub v header class 20504 / 928 / 16); no row
uses sizeof.

## Problems
- FIX F1 (00af89a0, 00b49640, 00c5e420, 0122aad0; hand-back only): T3_PULL.tsv misses T3_PORT_QUEUE.tsv line 3163 (tag nf415, column 2
  `vtable`, column 3 `port`, "38 rows ... store a retail vftable VA as an integer", naming CInputProcessManager / CDynamicObjectHeap<N,M>
  and the libpk classes). pending/2026-11-25_nf415_handback/HOLD_ROWS.tsv lists the four rows under it (lines 28, 31, 44, 47). Action:
  pull_and_restore with the row count lowered. The lander's T3 hold keys on `0x<addr>` in columns 2 / 3, so the line does not hold the
  rows. (V1 found the same line missing from pool 1.)
- NOTE N1 (0122aad0, RN-B3-1): the two GetNeighbours slot pairs (slots 1 / 2 -> 00a19b60 / 00a19b50, FableWin spellings, targets under
  one shared stand-in self) are not new with this row. My HEAD census compile of the landed 0x00A79930 (RELOCATION_MATCH PASS) emits the
  same ??_7CANavQuadTreeNode@@6B@ with the same two pairs, also missing from the table (evidence/census_00a79930_slots.tsv). Withholding
  them keeps the state the table already has for that landed object; the ruling is the coordinator's.
- BLOCK B1 (0088e340): the new source keeps HEAD's row-local `class CWorldMap { long GetLoadedRegion() const; }`, the CMidNoArg /
  CMidArg slot views and the ?CRegions_GetEntry stand-in (-> 004fc180, labelled CWorldMap::GetRegion). engine/CWorldMap.h declares both
  GetLoadedRegion (line 168, 0x004FB150) and the const GetRegion (line 164, 0x004FC180), so the header could serve; the porter's reason
  is scope ("outside the baked fix", DEBT D-B3-2), not a probe showing the header cannot serve. That is check 5's case. It also fails
  check 2 as written: the new row is HEADER_POLICY under strict, with no parity grade and no test run (the same as HEAD, so "not worse",
  but not a match). The baked fix itself is sound (purity genuine, non-strict RELOCATION_MATCH PASS with the linked test, NullString
  proven). The block lifts on either a recorded probe showing engine/CWorldMap.h cannot serve this row, or a coordinator ruling that a
  byte-unchanged HEAD model is outside check 5 for a baked-address fix. The row is its own unit and pulls cleanly; then T3 line 3164
  stays open instead of `close`.
- NOTE N2 (00c0c930, table): `__imp___strlwr` 01440030 is a table add that is not a PDB spelling. Basis: the import name of the IAT slot
  (data_vas line 5620), agree_std in the porter's dry run, and the tabled precedent `__imp___strupr` 0144002c (witness 00c0c910).
- NOTE N3 (00c0c930): the row keeps HEAD's `MsgEventList` stub and both stand-in names in place of CString::MakeLower. Checkable reason:
  engine/CString.h declares CopyBeforeWrite and MakeUpper only (lines 90 / 91), no MakeLower (F-B3-3, T3 line 3166 restored).
- NOTE N4 (0122aad0): the renamed data relocation binds ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (public), the header's and
  the table's spelling (witness 012243d0); Ego_d has the private `0V` spelling, and `2V` is in no PDB set. No table add; 013d2d2c closes
  to agree_unverified, not agree_pdb (F-B3-6). The explicit destructor call needs public access, so this row cannot take `0V` as written.
  The self stays the propagated-label stand-in (F-B3-4).
- NOTE N5 (00af89a0, 00b49640, RN-B3-4): each row defines the template destructor body out of line and explicitly instantiates the
  destructor; the header only declares it. The landed ??_G rows 00af8a40 / 00b49710 still use a row-local class with the same body inline.
  The porter's own VERDICTS line for 0x0122AC70 says "Defining the body in the row would dodge the header (the wfb1 brief): not landed",
  and these two rows land that same body in the row. The seven checks pass (no row-local class, header included, strict PASS, clean
  objects), and the ov/heap opt-in is macro-guarded, so the rows are unaffected when it lands; but RN-B3-4 has to be answered, not left
  pending: either the two rows move onto the opt-in, or the two atexit drafts may carry the body too.
- NOTE N6 (00c5e420): RN-B3-3 is answered (check 3). The DESCRIPTIVE.tsv note still says "not re-read by WFB1P3"; the library is on this
  machine under the session scratchpad's sdk/gamecoda tree. The harness is a global strong function DestroyCSalEvent, where the landed
  0x00C5E440 uses an anonymous-namespace class; no clash today.
- NOTE N7 (6 rows): the HEAD tests of every row but 0088e340 are standalone models that do not link the row (00c5e420's still types
  0x12b90e8 in test code); PASS says nothing about the new source. Porter's DEBT D-B3-3.
- NOTE N8 (lander): 0088e340, 00aeaad0, 00c0c930, 00c5e420 are in T3 column 2 (lines 3164, 3167, 3166, 3112) and need the release;
  COORDINATION_CLAIMS.tsv line 921 (the coordinator's own pool 3 claim) is open and names the rows; DESCRIPTIVE.tsv and relabel.tsv go
  in before the tracker compare. The new-side vland log shows WARN STANDIN_LEAF on 00af89a0, 00b49640 and 00c5e420 only because the
  sandbox catalog is not relabelled; relabel.tsv clears them.

## Not verified by me
The four rows outside B3 (header_lane 3, held 1) and their drafts / overlays. The tracker dry run, the definer link, name_gate,
apply_table --dry and the hash-list scan: evidence read, not re-run.
