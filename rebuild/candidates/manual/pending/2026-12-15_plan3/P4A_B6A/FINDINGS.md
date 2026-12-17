# FINDINGS (P4A_B6A, PLAN5 agent A, round 22)

## 0x006A81F0 CThingFilter_NoiseCameFromThing::operator(): dropped after gate run 1
- The respell to `??RCThingFilter_NoiseCameFromThing@@QBE_NABVCThing@@@Z` (Ego_r + FableWin; landed caller 0x007461C0 binds it) is BYTES EQ.
- Step 6b stopped the run: the landed 0x00744FB0 builds `GFFilter_Bind2(CThingFilter_NoiseCameFromThing(...), ...)` and emits an inline
  pick-any copy of the new spelling, while the row would define it strongly (S2_CST-2).
- The old spelling is also the leaf of 0x00809210 (CENSUS_LINK: two homes).
- T3 candidate line (not added to this kit after gating): `P4A_B6A\t006a81f0\tCThingFilter_NoiseCameFromThing\tnew self emitted pick-any by landed 0x00744FB0 (inline operator() in its model); needs that model to declare it out of line`.
