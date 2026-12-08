# Overlay for 0x0040A7F0 CUserProfileManager::ApplyVideoValues (B12B run 3) -- add-only opt-ins, default branches token-identical
- fable_user_profile.h: FABLE_RETAIL_CUSERPROFILEMANAGER_APPLYVIDEOVALUES -- declares the private
  ?ConvertFloatToVideoOptionQuality@CUserProfileManager@@AAE?AW4EEngineVideoOptionQuality@@M@Z (Ego_r.pdb / FableWin.pdb; retail 0x00406820,
  landed; FableWin ApplyVideoValues calls it 12 times) and includes engine/EEngineVideoOptionQuality.h under the same guard.
- engine/C2DExtentsF.h: FABLE_RETAIL_C2DEXTENTSF_INITIALISE -- FableWin.pdb ?Initialise@C2DExtentsF@@QAEXMM@Z (FableWin 0x01813328, 13 calls in
  ApplyVideoValues); inline in retail (two float stores into options.ScreenAspectRatio, 0x0040A834..).
- engine/NUISystem_CUIScreenUnitConverter.h: FABLE_RETAIL_CUISCREENUNITCONVERTER_RESETDIMENSIONS_INLINE -- ResetDimensions with its body
  visible (the landed 0x0040F0E0 row's text): retail expands it in ApplyVideoValues (0x0040AC2E..0x0040AC50 GFGetSystemManager,
  GetRenderTargetDimensions 0x009BEDC0, fild/fstp into BackBufferWidth/Height) and keeps the out-of-line COMDAT 0x0040F0E0 in the same object.
  Declares the member only when FABLE_RETAIL_CUISCREENUNITCONVERTER_RESETDIMENSIONS is not also defined.
pin_asserts.py run on all three (total pinned 0). None of these headers is on the do-not-touch / A-claimed list.
- engine/CEngineVideoOptions.h (B12B run 10): FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR_MEMBER_ORDER (nested under the existing
  FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR; the existing branch is kept unchanged after `#else`): the default ctor with BitsPerPixel /
  RefreshRate assigned before VerticalSync and the qualities -- FableWin.pdb ??0CEngineVideoOptions@@QAE@XZ (0x018844D0) stores the
  members in declaration order, and retail's inlined copy in ApplyVideoValues stores X, Y, BitsPerPixel, RefreshRate, VerticalSync,
  LandscapeDetail, Antialiasing (0x0040A800..0x0040A81D). No landed row defines FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR (grep of
  rebuild/src/compiled), so the existing body has no landed user. pin_asserts: 0 pinned.
