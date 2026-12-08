# 0x0040A7F0 CUserProfileManager::ApplyVideoValues -- open (B12B run 9), best DIFFER(1939v1941), 4 grades total
## Run 9 (2 grades)
- v3 = v2 + FableWin's VC6 for-scope macro on all three mode loops (`if (0) ; else for`, FableWin xor ecx,ecx/je/jmp at 0x01883192 /
  0x01883596 / 0x01883BD6): byte-identical to v2 (DIFFER(1939v1941) h115). Keep it (FableWin form) but it does not move c2 here.
- v4 = v3 with `long refresh_rate;` declared right after `modes` (FableWin S_BPREL32 neighbours: modes -84, refresh_rate -88, min_size -96,
  pdefaults -100, anti_aliasing_modes -120 in each of the three blocks; module 547 user_profile_manager.obj): identical h115. Negative.
- Residue read (exp/v3.lst v dis_all.txt, tools/cmp.py): same statements, same calls. Retail frame 0x78 keeps refresh_rate in a frame
  slot ([esp+14h]), pdefaults in ebx, edi = 0 for the whole function, mode.BitsPerPixel read late (`mov eax,[ecx]` after the X / Y
  compares); retail's stack packing also overlaps block-2 temporaries (GetRenderTargetDimensions result, the 0xC6 key) with block-1
  slots at [esp+18h]/[esp+1Ch]. Ours frame 0x7C: refresh_rate in ebx, pdefaults in ebp, edi reused for BitsPerPixel (re-zeroed after the
  loop); options at +0x58 instead of +0x54. FableWin's loop body (0x01883228..0x01883296) is the same statement form as ours.
- Untested next ideas: c2prio (lane_tools/c2probe/c2prio.py) on v3 for the zero-constant / refresh_rate / pdefaults priorities; a
  CDisplayModeDesc copy that is not scalar-replaced (header copy-ctor form: FableWin calls ??0CDisplayModeDesc@@QAE@ABV0@@Z 0x0187A530);
  whether `abs` should be FableWin's own `?abs@@YIJJ@Z` (FableWin 0x01882460, a fastcall wrapper of the CRT abs) as an inline overload.

# 0x0040A7F0 CUserProfileManager::ApplyVideoValues -- open (B12B run 3), best DIFFER(1939v1941), 3 grades

## Run 3
- v2 (best, v/v2.cpp, copied to differ/): FableWin-shaped rewrite on CURRENT repo headers + three add-only opt-ins (hdr/README.md).
  Three pasted copies of one block with the FableWin.pdb block locals (modes, pdefaults, min_size, refresh_rate, it, mode,
  anti_aliasing_modes); GetConfigOptionsDefaultsDef / GetDisplayModes / ConvertFloatToVideoOptionQuality bodies in the TU (siblings' forms).
- v1 -> v2: GetDisplayModes body visible (retail reads DisplayModes +0x80 in place): 2029 -> 1939 bytes.
- Residue (same family as hand733's): c2 register allocation / frame. Retail: frame 0x78, edi = 0 constant for the whole function,
  pdefaults in ebx, refresh_rate in the frame, mode.BitsPerPixel loaded late (`mov eax,[ecx]` after the X / Y compares), block-3
  pdefaults reloaded from memory at its destructor, and the block-3 cleanup placed at the end (jmp). Ours: frame 0x7C, refresh_rate in
  ebx, pdefaults in ebp, edi reused for BitsPerPixel (re-zeroed later), cleanup tail order differs.
- Next ideas (untested): the FableWin `xor ecx,ecx; je; jmp` before each mode loop (0x01883192) hints a macro wrapper round the loop;
  c2prio (tools/decomp_pipeline/linux_lane/lane_tools/c2probe/c2prio.py) on v2 to see the zero-constant / pdefaults / refresh_rate
  candidate priorities before trying spellings.

# 0x0040A7F0 CUserProfileManager::ApplyVideoValues -- open, not graded this run (B12B run 2)

Best on record: DIFFER(1925v1941) (hand733 v5), but that draft only compiles with hand733's non-additive overlays of
fable_user_profile.h, CDisplayEngine.h, CEngineVideoOptions.h, CTCInGameMenu.h, C2DExtentsI/F.h, CDisplayManager.h ... (prior/).
Under today's headers it fails to compile (VerticalSyncEnabledNewProfile, CDisplayEngine::Get3DEngine, ScreenAspectRatio ...).

## FableWin map for the next agent (this run)
- FableWin 0x01882F20, 0x114E bytes (FableWin.pdb GPROC32 "CUserProfileManager::ApplyVideoValues"; listing in fw.txt,
  `python3 ../00816410/tools/fwnames.py fw.txt` names the calls).
- PDB locals: `options` (CEngineVideoOptions, function scope) then THREE copies of one block with identical locals
  {anti_aliasing_modes (CArray<ESurfaceMultisampleType>), pdefaults (CDefPointer<const CConfigOptionsDefaultsDef>),
  min_size (C2DExtentsI), refresh_rate (long), modes (CArray<CDisplayModeDesc>), it, mode} -- a macro (or pasted block) used in
  the first top-level block, in the second top-level block, and inside `pHero` / `pInGameMenu` scopes nested in the second.
  Retail keeps three copies too (GetConfigOptionsDefaultsDef 0x004083E0 x3, ConvertFloatToVideoOptionQuality 0x00406820 x9,
  CDisplayManager calls 0x009C05C0 / 0x009C02D0 x3).
- Header work needed first (add-only opt-ins): fable_user_profile.h now has the NewProfile video members under
  FABLE_RETAIL_CUSERPROFILEMANAGER_NEWPROFILE_VIDEO in ../00409b70/hdr/ (this run); CDisplayEngine::Get3DEngine,
  CEngineVideoOptions, CDisplayManager::EnumerateDisplayModes / EnumerateAntiAliasingModes, CTCInGameMenu still to check.
- hand733's residue (frame 0x7C v 0x78, def in ebx v ebp) predates the FableWin scopes above: three block scopes with their own
  locals may well be the missing 4-byte local.
