# Repeated Z-sprite renderer

The full 4,600-byte body now matches after masking its 155 fields. The return pops four bytes and is followed by eight bytes of alignment before 00BABA70. The original
42-byte discrepancy included 19 bytes in slot four. Grouping the Y product in
the shared vector division helper instead of the Z product corrects the full
upload, with unchanged flags and arguments. The new nested switch defaults
off. The existing Normalise grouped sum and plain left-associative PostScale
quotients place the ESI load correctly, correcting another five bytes.
The radius quotient inside u_radius is still grouped. The full compiler,
individual owner orders and all 4096 scenarios were rerun.

The viewport now uses the original C2DBoxF accessors directly, removing the
temporary getter patch. Grouping the extent under the minus sign keeps the
index push at 00BAB37F and the manager operand aligned. Grouping the width
also works, but grouping both leaves the push late. The old relocation
finding is gone and the earlier bookmark at +DA1 now agrees. Explicit double arguments for the two pow calls select the CRT double
intrinsic at +655 and +678. All 155 relocation fields stay unchanged.
This fixes the final three register choices in the +EE8 bookmark.
All three executable links pass 4,096 scenarios apiece.

The last six differences concerned the Y sum of the back point. The existing
two-argument CMatrix3x4::TransformPoint now groups X with Z before Y under
FABLE_RETAIL_CMATRIX3X4_SPRITE_Y_PASS33. The separate front point starts as
a copy and uses the existing in-place overload. This yields the different
accumulations at 00BAAE27 and 00BAAE77 without inventing a third method.
The first exact scratch variant changed sts to long. FableWin module 913
records the local at -24 with type 0x40, so that variant was discarded.
The folded static const float preserves its type, value and name. The
storage qualifier is inferred. Ordinary automatic float leaves nine byte
differences across three state bookmarks. The final clean compile retains
all 155 fields and seven exact selectable copies including GetTransitionFade.
See the separate owner records for the mesh and shader names.

The initial strong fade helper conflicted in a real owner-first link, even
after the renderer copy became selectable. Both the 00BAA460 owner and the
renderer now use the same opt-in class body. The owner takes the address of
its own method in anonymous scaffolding. Both 112-byte copies have the same
field and equal retail after rebinding. A declaration alone changed the
renderer to 4662 bytes. The standalone test and both combined orders pass
4096 cases each. The tests check loading, caching, billboard regeneration,
the shader constant arguments, alpha state, draw dimensions, occlusion and
restoration. The renderer-first executable selects the renderer copy and the
reverse order selects the owner. See compatibility/OWNER_SELECTION.tsv.

## Naming and other owners

* 00BAA460 replaces the local _Methods class with the real const method on
  CEngineInternalPrimitiveRepeatedZSprite. 00BAA4E0 is the only registered
  caller. It now calls that same name. Both PDBs confirm the fade spelling.
* 00BAA4E0 becomes the virtual IsInsideFrustum on that class. Ego_r 00A60C80,
  FableWin 02ED26B0 and vtable 012A524C slot 20 agree. The previous source
  modelled a free fastcall function. The body ends with a three-byte return
  at +1BB, so the true size is 446, correcting the old comment's 444.
  The test passed 8192 cases separately and in both orders with 00BAA460.
* 00BAC0F0 uses the private reference parameter for RenderFromSortList,
  matching Ego_r 00A61800 and FableWin 02ED3E30. The sort list calls the
  actual STLport specialization named by the 00BAC800 source. The prior
  CSortList spelling was local. 00BAC990 still has a historical InsertN
  spelling for that address. Keep it visible for the coordinator.
* 00F36EE0 and 00F36F10 previously both exported S::M(int). The former is
  StartTextureUse, which selects Texture at +4. The latter is StartSurfaceUse,
  selecting Surface at +8. Named fields, donor order, both PDBs and the
  existing typed calls agree. The former's old catalog label StartSurfaceUse
  must change. Each optimized test passed 8224 lookups. The 553-byte caller
  passed 2728 cases separately and with both real accessors in each order.

The five companion directories under respell contain the replacements,
BINDINGS.tsv and the rebuilt field and digest receipts. All five frozen
primaries were recompiled and compared with their replacements and retail.
The combined tests exercise the two caller chains independently. They do
not imply that RenderFromSortList itself is ready.

## Mesh dependency and caller

The private reference parameter is present at Ego_r 00A61800 and FableWin 02ED3E30. Only 00BAC0F0 still names the old public pointer form in the frozen binding list. Its replacement keeps all 553 bytes. The actual renderer test runs separately and in both orders with the fade owner, and again in both orders with 00A25E70, 00A2ACC0 and 00BAA460. The last pair uses a populated level-zero metadata entry with both loaded and missing payloads. It exercises the actual GetMesh and counted-pointer assignment. In the standalone test the GetMesh observation fixture also checks non-best levels and request flags.

MESH_SELECTION.tsv checks 16 selections across six images and 22 physical calls between the selected methods. OPERANDS.tsv records all 191 rebound fields from the primary and nine other mapped code instances, including scoped shader setup and cleanup. Shader and capture replacements are shared with 00BF4570. All fixture names in FIXTURE_OWNERS.tsv are selectable. Keep the shader owners, incoming caller and mesh port together for coordinator review. 00B82100 and 00B90270 retain older mesh aliases upstream.

### Additional caller checks

The old GetMesh bindings from 00B82100 and 00B90270 are now both resolved in the proposed set. See respell/00b82100 and respell/00b90270 at the package root. Include 00B83750, 00B83520 and the Option S 00B91460 with those changes. This does not clear independent blockers in RenderFromSortList.
