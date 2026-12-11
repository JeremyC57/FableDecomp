# CGameTimeManager::IsTimeBetween

Both game PDB sources support the named long parameters. The FableWin editor routines at 02460770 and 024607E0 distinguish the input conversion from the normalized clock comparison. The latter accepts the start, excludes the end and wraps across midnight. The assertion text at 04216F70 is "Time >= 0.0f && Time < 1.0f". Hours and minutes use signed division and remainder by 100.

## Exact 265-byte reconstruction

The ordinary VC7.1 13.10.3077 release build now reproduces all 265 bytes and all 14 fields of the clock query. The helper initializes the hour fraction and adds the minute fraction using the two original divisions. Grouping the hour initializer gives the native fourth inlined conversion, which evaluates hours first. The other three conversions evaluate minutes first. The same source also reproduces the 51-byte standalone conversion and its three fields. PRIMARY_AND_HELPER.tsv records the true COFF offsets and all four physical literal values. The standard release comparison and both 30,259-case fixtures passed on this source. Neither the compiler nor a shared header needs a change.

## Earlier 259-byte trial

Retail ends at 006BB499 after ret 8 with seven bytes of alignment before IsVillageTimeBetween. Both methods occupy 265 bytes. The selected source reproduces the independently callable conversion at 006BB350 (51 bytes and all three float constants). The inlined parent is 259/265. The optimizer shares a multiply across the comparison tails and assigns the minute and hour registers differently. Two direct divisions collapsed to 235 bytes. Forcing an intermediate cast gave 314. A double-precision variant reached 265 but changed a constant's operand width and still differed. Retain the source with the verified conversion until the parent matches.

Standalone and independently linked tests each pass 30,259 cases. They cover wrapping, ordinary intervals, invalid inputs and exact zero and one. Nonzero boundaries within 1e-6 were excluded where the standalone oracle has rounded an x87 intermediate. 
