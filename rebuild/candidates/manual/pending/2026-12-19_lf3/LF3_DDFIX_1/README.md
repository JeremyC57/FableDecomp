# LF3_DDFIX_1: CCountedPointer<CContainmentVolume> / <C3DMeshFilePrimitiveChunk>::DeleteData define their own names, and their callers retype onto the shared headers

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_DDFIX_1.tsv`, `logs/edits.patch`). Built at 3f9adb4056. Gated at 3f9adb4056: `KIT_LF3_DDFIX_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00A110D0 `?DeleteData@?$CCountedPointer@VCContainmentVolume@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00ACF440 `?DeleteData@?$CCountedPointer@VC3DMeshFilePrimitiveChunk@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`).

**Headers.** None changed (callers use engine/CContainmentVolume.h and the chunk headers as at HEAD).

**Callers.** 0x00A2E9A0 retypes onto CContainmentVolume.h and 0x00ACD5A0 onto the chunk headers (RELOCATION_MATCH; the copies are EQ). HAND_ADD identity lines keep the two callers in the kit (respell_batch leaves out an owner with no respelt pair). RELABEL: 0x00A110D0.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Link items cleared (2).** 0x00A110D0 and 0x00ACF440 (both C_strong, W_nonrow_copy_pickany): each defines its own instance spelling instead of a shared stand-in; the callers bind them.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00a110d0 split_fixable -> agree_pdb; 00acf440 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<CContainmentVolume> / <C3DMeshFilePrimitiveChunk>::DeleteData define their own names, and their callers retype onto the shared headers, 2 rows, 2 tracker moves (LF3 kit LF3_DDFIX_1)`
- Body: `The two CCountedPointer<T>::DeleteData instances 0x00A110D0 / 0x00ACF440 take their own spellings; callers 0x00A2E9A0 / 0x00ACD5A0 bind them through the shared headers. Built at 3f9adb4056: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
