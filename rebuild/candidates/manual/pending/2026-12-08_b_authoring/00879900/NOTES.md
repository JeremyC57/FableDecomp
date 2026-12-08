# 0x00879900 NCameraModes::CProjectileWeapon::Update (B12A run 14)

State: working, parked by run rule (not converging within the run budget). Best this run: c1/c2 DIFFER(3426v3415), 139/140 hunks.
Source: $W/00879900.cpp (= v/c2.cpp).

## What this run found
- The record acctC draft (wfE9) no longer compiles on current headers. Ported (v/a1.cpp) onto the codex pass-28 preamble:
  InvertY static (FABLE_RETAIL_CPROJECTILEWEAPON_INVERTY_PASS28) and the CThingCreatureBase rough-area filter.
  Result: DIFFER(3400v3415), 151 hunks, frame 0x130 = retail.
- The codex pass-28 body (rebuild/candidates/manual/batches/2026-11-22_landing_p28/codex/rows/00879900) is FableWin-faithful:
  it uses every FableWin local (Mod 0502 cm_projectile_weapon.obj, fw/scopes.txt) and the statement forms
  (fw/fw_ann.txt). On current headers: DIFFER(3430v3415), 141 hunks, frame 0x154 (+0x24).
- c1: + the 7 FableWin asserts as release dead arms (fable_assert.h): out.IsNonZero(); NOT _isnan(cam_pos.X/Y/Z);
  NOT _isnan(occlusion_pos.X/Y/Z). The two PeekTC "Failed success assert" sites stay plain calls. 3426v3415, 139 hunks.
- c2: + the FableWin template clamps GFLimitUpper(view_bounding_box.TLY, 1.0f) (FableWin 029cb418) and
  GFLimitLower(zoom_length, zoom_offset_distance) (029cbb14). These are bytes-neutral: 3426, 140 hunks.
- c3: double literals in the compares (FableWin fcomp qword). Worse (149 hunks). Retail uses dword constants.

## The leading residue: frame packing
tools/frame.py (normalised esp slots; frame_retail.txt / frame_ours.txt) shows the problem:
- Retail passes the base_pos slot (esp+0x74 at 0x00879D05) to the second GetPhiForPosition. bottom_right is stored
  into base_pos's home (0x00879CE5..0x00879CF5).
- VC7.1 scalarises `up` (fmul by the 0.0 constant at 0x00879BCD) and packs bottom_right onto base_pos.
- Ours keeps base_pos at 0xA4..0xAC and gives top_left and bottom_right their own homes at 0x100..0x114. That gap,
  plus a third vector slot, is the 0x24 frame difference.
- acctC's spelling `targetPos = targetPos - up*r + side*r` reaches frame 0x130 only by contradicting FableWin
  (no bottom_right local). It is not landable as is.
- The codex PROBES.md "camframe" / "cammath" series (~60 probes) already swept the operator and temporary forms.
  Next idea: work out why the packer's lifetime for base_pos overlaps bottom_right in our IL (operator-/+ return-slot
  RVO into bottom_right before base_pos's last read?). Compare against a sibling in cm_projectile_weapon.obj that
  matched with the same C3DVector operators.
