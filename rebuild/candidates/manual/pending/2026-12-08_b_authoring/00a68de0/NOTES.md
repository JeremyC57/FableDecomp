# 0x00A68DE0 CVolumeTexture::LoadFromDataStream -- OPEN (B12B 2026-12-08, 1 grade): best DIFFER(911v919)

Base: AUTH23's p4 body (rebuild/candidates/manual/pending/2026-11-22_auth23/00a68de0/p4_00a68de0.cpp, Ego_d locals and statements)
re-ported onto what landed since then: the same-TU sibling SaveToDataStream 0x00A68AE0. Its define set, its PASS30 opt-ins
(VOLUME_SERIALIZATION / VOLUME_SAVE_LOCK_BODY / VOLUME_LOCKED_BOX_CTORS: Lock body visible in engine/CVolumeTexture.h) and the
now-landed engine/CVolumeLockedBox.h / CVolumeTextureFileInfo.h. The row-local D3D structs and the Lock/GetDimensions bodies of p4 are gone.
Overlay hdr/engine/CVolumeTexture.h adds one declaration under the new opt-in FABLE_RETAIL_CVOLUMETEXTURE_LOADFROMDATASTREAM
(Ego_r/FableWin ?LoadFromDataStream@CVolumeTexture@@QAEXAAVCDataInputStream@@@Z). The repo header does not declare it today.

v1 = DIFFER(911v919) (fg). Same size as p4. The prologue, file_info read, Initialise and the compressed arm equal retail.
Residue (copydiff exp/v1.diff), the same three items as AUTH23's UPDATE:
 1. frame order: retail has locked_box at [esp+48h] and the two GetPixelFormat() temporaries at [60h]/[64h]; ours has the temporaries at
    [48h]/[4Ch] and the box at [50h] (every shifted displacement);
 2. Z (box+8): retail loads it into edi at 0x00A69008, before line_length, and keeps it across the vector ctor and the Read for the cz
    countdown (reloading it after the inline Read's rep movs at 0x00A690BC). Ours loads Z into ebx for data_length and re-reads it at the loop;
 3. alignment padding: retail pads before the inner cy loop (`jmp ; lea ecx,[ecx]`), ours pads before the outer one.
X is now held in ebx across the calls, as in retail.
Compile-only probes (cc.py + copydiff; no grade), each gave the same 141-line diff as v1:
 - v2: Read(locked_box.PMem, ..) instead of src;
 - v3: without VOLUME_LOCKED_BOX_CTORS;
 - v4: Save's operand order GetByteColourDepth() * X.
More compile-only probes (B12B, after advisor review):
 - m1: no desc/hr in the compressed arm: 895 B, worse;
 - m2 / m3: flat `Z * Y * line_length` / `line_length * Y * Z` products: identical to v1;
 - v5 / v6: the same-TU GetLevelByteLength 0x00A681F0 body visible in the row: it inlines (retail calls it), 1007 B;
 - v7: Lock as a plain same-TU definition (2D twin 0x009FB750 style) instead of the header inline: identical to v1.
Control: the matched sibling SaveToDataStream (retail 0x00A68AE0) has its box at [esp+20h], BELOW its GetPixelFormat temporaries
(0x44..0x50), as retail Load does. So the order is not fixed by the headers, but no Load spelling tried reaches it.
Ego_d scopes (carved: Ego_d's DBI lists only 29 modules, but the S_GPROC32 record and its S_BPREL32 / S_BLOCK32 records are in the raw
PDB and can be found by name; $S/w22/b1208/00651273/tools/carve.py). The proc is 1624 B:
 - function scope: pf, file_info;
 - {c1 {locked_box {hr, desc} {src, src_buffer, overflow_check, overflow_check2, data_length, dst, line_length {cz {cy}}}}}.
These are the same scopes v1 uses.
Not tried: FableWin's listing of lines 641..683, to see whether the box is read through a copy.
Not tried (best next step): morph the matched Save body toward Load one statement group at a time, comparing ours against ours, to
find which step moves the box below the temporaries and which loses Z in edi.
STATE: ended on context (1 of 50 grades used). Not a terminal state; no ruling asked.

## Run 2 (B12B, 2026-12-08) -- root cause found with c2prio (still 1 grade)
- ONE cause for all three residue items: c2 register priority. Candidate #10 (locked_box.PMem web, file lines 65-66 = src init
  + inline Read dst) has prio 46 and takes edi before Z's piece (#14/#30, prio 40) -> Z split to eax/ebx, frame weights shift
  (box weight 12 vs retail 14 -> box/GetPixelFormat-temp density tie 500/500 -> wrong frame order).
- Diagnostic what-if (NOT landable; $W/tools/wi2.py, wigp.py): force #10 prio 46 -> 30 => 919 B, only 2 lines differ
  (c1/this reload order after _free at 0xA69142: retail `mov ebx,[esp+14h]; mov edi,[esp+1Ch]`). exp/wi2.diff.
- Block arithmetic (v1.blocks.txt): Z-PMem gap -6 comes from blocks 26/28 (Z +32), 37/38 inline Read memcpy/fallback
  (Z -18, PMem +36), 39/40 loop entry (Z +16). #17 (vector _M_start, cost 0) counts in K of 37/38.
- Compile-only probes, all identical 911 B / 141 diff lines (no effect): fw1 (FableWin expression forms: depth*X,
  (u64)ll*Y*Z, ll*Y*Z), f1-f3 (FableWin for-scope `if (false) {} else for` on all 3 loops), o1-o6 (int64 cast spellings),
  h1 (GetPixelFormat with named hr, scratch hdrx only), r1 (default Read form), p3 (src before dst), q1 (dst=begin()).
  Worse: p1 (src before vector) 153 lines; p2 (Read(PMem) then src after Read) 917 B (Z kept in edi, but order contradicts
  FableWin 668-673); r2/r3 (no Lock body) 939 B.
- FableWin lines (lib_volume_texture.cpp 630-687): 668 data_length, 669 vector, 670 dst, 671 src, 673 Read(src, data_length).
- Threshold (what-if, diagnostic): PMem prio 43 -> still 911 B / 141 lines; 39 -> 919 B / 2 lines. So PMem must fall
  below Z's piece (40): a gap of >= 7 priority points that no statement-level spelling moved (every probe above left the
  candidate table untouched). Save control (prio.sh save): Z (#12) prio 104 in edi, no competing candidate -- no lever there.
- Lever analysis: each candidate fewer in K of blocks 37/38 (inline Read memcpy arm / overflow-call arm) moves PMem -4 and
  Z +2; #17 (src_buffer _M_start, escaped to the vector ctor) is counted there as a cost-0 (may-def) reference. If retail's
  K there were 4/3, PMem 38 < Z 44 => retail. Each extra candidate in block 26 (2nd GetPixelFormat + line_length +
  overflow2) moves Z +4. So the retail difference is most likely a HEADER inline form (vector ctor/operator[]/dtor, Read,
  GetPixelFormat/CPixelFormat) that changes the candidate set, not a statement of this row.
- Also left by the what-if: c1/this reload order at 0xA69142 (2 lines), which suggests the real retail IL differs from
  "v1 with PMem forced", i.e. a candidate-set difference.
- STATE (run 2): left OPEN at 1 grade after the advisor-agreed probe cap; next experiment: header-form variants measured by
  prio.sh (#10 / Z piece priorities and K of the two Read blocks), starting with the STLport vector forms.
