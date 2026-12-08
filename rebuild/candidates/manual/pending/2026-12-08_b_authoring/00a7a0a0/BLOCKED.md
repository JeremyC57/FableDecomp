# 0x00A7A0A0 CNavQuadTree::SetUpRegions -- BLOCKED (B12B run 12, 13 grades this run)
## Why blocked
The row expands CNavRegion::CNavRegion(long, long) three times. Retail ORs the region id at all three sites
(0x00A7A0CD `or eax,1`, 0x00A7A1D6 `or eax,esi`, 0x00A7A35B `or edi,eax`; Ego_r 0x00BC08CA / 0x00BC09ED / 0x00BC0B8B the same),
but the same TU (Ego_r lib_nav_quad_tree.obj: ctor index 92, SetUpRegions 104, LoadFromFile 108) XORs in the out-of-line ctor
0x00A78680 (zero callers; Ego_r 0x00BBEF57) and in LoadFromFile's expansion (0x00A7B079; Ego_r 0x00BC12BE). One TU has one ctor body.
- Probed (pc.py mini TUs + in-row probes, not grades): VC7.1 keeps the source operator. `|`, `|=`, FableWin's two-statement
  form, masks, merges, unsigned, /Gr /Os /Ox: all `or`; `^`: `xor`. c2 turns `+` of explicitly masked halves
  (`((m & 0xFFFF) << 16) + (i & 0xFFFF)`, `((m << 16) & 0xFFFF0000) + (i & 0xFFFF)`) into `xor`, but it does that at every site, including SetUpRegions.
  No single ctor text gives (a) xor out of line, (b) xor in LoadFromFile, and (c) or in SetUpRegions.
- A row-local `|` ctor (the stand-in that reproduces retail) is a strong duplicate of landed 0x00A78680 with a different body
  (R3 / 2026-11-20 pick-any rule): it cannot land. FableWin's later ctor is `|` (0x0327E05A), so the source changed between builds.
## State
- Best with the stand-in: v/v3.cpp DIFFER(1222v1222), 1 real hunk (fg also prints fake hunks for `mov [esp+N],0`, an fg
  normalisation artifact that turns our zero immediates into REL). Best honest source (landed `^` ctor text): differ/00a7a0a0.cpp = v/v4.cpp,
  4 real hunks: the 3 ops plus the part-2 Regions.back() load at 0x00A7A2DF (ours `mov ecx,[ebp+74h]` above the list-sentinel
  store `mov [esp+44h],eax`, retail `mov eax,[ebp+74h]` below it; the seed-loop site 0x00A7A160 hoists the load in both).
- What closed the old size residue (1270 -> 1222, copy-ctor 0x00A83110 called at sites 1-2 and expanded at 3): FableWin's
  structure: the for-scope macro on all 5 loops, `const_iterator pos_it` + `const CNavigationPosition& nav_pos`, long layer /
  current_node, pnode, GetBlockedNode(), `delete pnode; pnode = 0;`, ASSERT(Regions.empty()) dead arm (the assert itself is inert, v10),
  and the ctor text in the landed order (`: MostRecentSearchID(0)`, RegionID in the body).
- Inert on the load placement (all 9 hunks): bracket `&(Regions.back())` (v5), literal `if (0) ; else for` (v6), CArray bounds
  dead arm (v8), ARM / no assert (v9 / v10), include orders (v11 / v12). List declared before pnode: worse (v7, 25).
## Needs (evidence; advisor 2026-12-08: no second ctor text, see EXTRA_RULES)
Either an owner ruling on a different ctor text in this row (there is no evidenced one), or evidence that retail's SetUpRegions
built its regions with a different inline (none in the Ego_r / FableWin / Ego_d name sets: the only CNavRegion ctor is ??0CNavRegion@@QAE@JJ@Z).
If the row is ever reopened: check whether c2 can turn xor into or after CSE of the shifted map index (no probe here showed it).
