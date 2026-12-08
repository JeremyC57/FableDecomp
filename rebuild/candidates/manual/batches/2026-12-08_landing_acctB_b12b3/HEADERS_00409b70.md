# hdr overlay for 0x00409B70 (B12B run 2)

## fable_user_profile.h -- FABLE_RETAIL_CUSERPROFILEMANAGER_NEWPROFILE_VIDEO (add-only)
Two `#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_NEWPROFILE_VIDEO ... #else <original block verbatim> #endif` sections inside the
FABLE_RETAIL_CUSERPROFILEMANAGER_PASS22_DEFAULTS layout. They name the opaque NewProfile members that
SetDefaultValuesForNewProfile 0x00409B70 stores:
- +0x100 float MeshDetailNewProfile, +0x104 unsigned long ResolutionNewProfile, +0x108 unsigned long RefreshRateNewProfile,
  +0x10C bool VerticalSyncEnabledNewProfile, +0x10D bool StereoReversedNewProfile (then the PASS22_STATE CWideStrings or a pad);
- +0x124 float EffectsDetailNewProfile, +0x128 unsigned long ScreenAspectRatioNewProfile, +0x12C bool CameraResettingNewProfile,
  +0x130 float CameraSensitivityNewProfile, +0x134 bool ShowTargetingStatusNewProfile (then the RENDERUIBACKGROUND members or a pad).
Evidence: Ego_r.pdb CUserProfileManager (ghidra_out/struct_layouts_egor.tsv, Ego_r offset - 4 = retail, as the header's other
PASS22 members); retail stores at 0x00409C14 (+0x130 = 0.5f), 0x00409C1E (+0x12C = 1) and the clamp / resolution / refresh calls on
+0x124, +0xF8, +0x100, +0xFC, +0x104, +0x108. Default branch token-identical; pin_asserts.py pinned 0 (no assert moved).
