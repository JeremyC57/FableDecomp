## RD_2 probe: 0x00B314E0 CEngineCamera::Process FOV constants (agent C, 2026-12-17, at 756330e53e)

Retail converts each FOV with three separate multiplies, `fmul [0x01238020]; fmul [0x01238E00]; fmul [0x0128F608]` (360, 1/360, 2pi), at 0x00B3157D..0x00B3158C and 0x00B315A7..0x00B315BB. VC7.1 RTM (cl 13.10.3077, catalog flags) folds every literal and inline-helper spelling of that chain, so none of them reproduces it:
- inline TurnsToDegrees / DegreesToRadians helpers (`d*(1/360)*2pi` or `d/360*2pi`) emit `__real@43b40000` then `__real@3c8efa36` (or `3c8efa35`);
- three chained inline helpers emit a single `__real@40c90fdb`;
- the literal chain `fov*360.0f*(1.0f/360.0f)*6.2831855f` emits a single `__real@40c90fdb`, with or without `/Op`.

Only const objects stay unfolded: a TU `static const` (it emits its own `_kTwoPiP` datum) and HEAD's extern consts. The row therefore keeps `g_DegreesPerTurn` / `g_TurnsPerDegree` / `g_TwoPi`, the RD_1 T3 line stands, and 0x01238020 / 0x01238E00 / 0x0128F608 stay split. The three `_kTwoPi` definers 00c25e20, 00c25e50 and 00c25f40 define the datum but do not bind it. In 00c25f40 the 4 relocations sit in the inline GetValue / GetOutput COMDATs, not in Update, so dropping the definers would not close 0x0128F608.
