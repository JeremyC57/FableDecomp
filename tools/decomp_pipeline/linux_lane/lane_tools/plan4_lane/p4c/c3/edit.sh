set -e
R() { old=$1; new=$2; shift 2; for f in "$@"; do [ -f "$f" ] || { echo "MISSING $f"; exit 1; }; grep -q -w "$old" "$f" || { echo "ABSENT $old $f"; exit 1; }; sed -i "s/\b$old\b/$new/g" "$f"; done; }
C=rebuild/src/compiled; T=rebuild/tests
R g_ProgressDisplayEnabled g_bProgressDisplayEnabled $C/00/49/*_00499d90.cpp
R g_ProgressBlackScreenB g_bSaveLoadFailed $C/00/49/*_00499d90.cpp
R g_ProgressDisplaySuppressed g_bProgressDisplaySuppressed $C/00/49/*_00499d90.cpp
R CUnprovenGlobal_01375cdc GInitialFadeAllowedToBeActive $C/00/43/*_00434c00.cpp $T/00/43/*_00434c00_test.cpp
R g_InitialFadeActiveMirror GInitialFadeAllowedToBeActive $C/00/43/*_00434c90.cpp $C/00/43/*_00434cd0.cpp $C/00/43/*_00435530.cpp $T/00/43/*_00434c90_test.cpp $T/00/43/*_00434cd0_test.cpp $T/00/43/*_00435530_test.cpp
R g_levitationOffset g_LevitationOffset $C/00/7f/*_007f8300.cpp
R g_WaspQueenCircleRadius g_HornetDiveBombRange $C/00/95/*_0095ab50.cpp $T/00/95/*_0095ab50_test.cpp
R g_hConfigDetectionModule g_hConfigDetection $C/00/40/*_00401b20.cpp $T/00/40/*_00401b20_test.cpp
R g_scaled_013bad24 g_HeroIdleParticleDelay $C/01/21/*_0121ec90.cpp
R g_bDefsLoaded g_bLoadBinaryDefinitions $C/00/9b/*_009b0ac0.cpp
R g_allocatorLock_013caa70 g_allocatorLock $C/00/9f/*_009f2550.cpp $C/00/9f/*_009f2660.cpp
R g_physicalMemoryInUseAtStartCopy g_GraphicsMemoryBytes $C/00/9f/*_009f2870.cpp $T/00/9f/*_009f2870_test.cpp
R g_UnprovenScaledFloat_013D2D64 g_MinGoalDistance $C/01/22/*_01224430.cpp $T/01/22/*_01224430_test.cpp
# NGlobalConsole::AllowSneakAtAnySpeed (Ego_d)
for f in $C/00/6a/*_006ab5d0.cpp $C/00/74/*_00747da0.cpp; do
  sed -i -E 's/^extern bool (g_bSneakSpeedOption|g_sneakToggleOption);( *)\/\/ 0x01375749.*$/namespace NGlobalConsole { extern bool AllowSneakAtAnySpeed; }   \/\/ 0x01375749 (Ego_d)/' $f
  grep -q 'namespace NGlobalConsole { extern bool AllowSneakAtAnySpeed; }' $f || { echo "NS_FAIL $f"; exit 1; }
  sed -i -E '/^\s*\/\//! s/\b(g_bSneakSpeedOption|g_sneakToggleOption)\b/NGlobalConsole::AllowSneakAtAnySpeed/g; /^\s*\/\// s/\b(g_bSneakSpeedOption|g_sneakToggleOption)\b/NGlobalConsole::AllowSneakAtAnySpeed/g' $f
done
echo EDIT_OK
