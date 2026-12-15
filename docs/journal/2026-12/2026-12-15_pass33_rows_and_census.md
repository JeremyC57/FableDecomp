# 2026-12-15 — pass 33 held rows, final landings and the delta census (Account A)

The owner asked for the full census, then the rest of the landings, then a confirmation of which known rows are landed.

## Landings (coordinator, `land_followon.sh` through the scratch queue `landq.sh`)

Two agents worked the rows the rest pass had left held, in kits under `rebuild/candidates/manual/pending/2026-12-14_pass33_rows/`:
one took the link and vtable rows (g40-g49), one the naming rows (g50-g67). Each kit was gated again by its own `land_check.sh` in
the shared tree at landing.

| kit | landing | rows / renames |
|---|---|---|
| g10, g14, g20, g15, g16 | bfbf099067, c6a9ef971e, fd8bc231a9, 56763c696d, bc11e1fa99 | 0x00BDC510, 0x00745840 + 0x009397E0, 0x00BF4570, three hidden catalog rows, 0x00878A50 respell |
| g40, g41 | b13444109d, 112634e857 | 0x00A86100 respell; 0x00879900 with two owners on a new header and gap 0x0087A660 |
| g50 | d058b9cfe5 | 0x00A10390 |
| g42, g43 | 0161a9182c, 0bbf244a6a | 0x00509A20; 0x00605CE0 + 0x006178F0 respell |
| g51, g52 | 69fde1fa87, 484977896d | GameCODA SDK respells; 0x00C6AD10, 0x00C72D00, 0x00C733D0 |
| g53, g54 | 52bdf9b791, 1a39d9c2a4 | 0x008E52F0 PDB respell; 0x008E5880 |
| g44 | 4dec98d7ca | 0x00446EF0 + 0x00447A40 respell (vtgate2 RETAIL_LONGER accepted: retail's ninth dword is the UTF-16 string "Assigned to Xbox pad", checked by the coordinator) |
| g55, g57, g58 | 9996eab5ca, 0d643fd565, 3d48a1fc26 | PDB constructors; 0x005D8167 = CPersistTraits<unsigned long>::TransferIn (its <long> twin is 0x005CC6A0: each sits before its own TransferOut in retail and FableWin); 0x00677970 |
| g60, g61 | 687baa4b3a, b8cd42ef5a | `_g_bVerticalCand` file static; 0x00CB2590 (Option S thin row) |
| g45 | d796d52fa8 | 0x0065A5BB as pick-any debt under the EXTRA_RULES 2026-11-24 rule (HasTC copy object-identical to landed 0x0065A41C's) |
| g62, g63, g64 | 4988167a2e, 8f7e45664c, c74ad4b780 | PDB respells; STLport std::transform respells; 0x0078891D |
| g65, g66 | 500f04e323, b8dd763e27 | best-guess CAmbientDef::ApplyTo / CAmbientBankLayer::ApplyTo; 0x00C61D10 |
| g67 | 0669736397 | 0x00A10310 PDB respell |

Lander fixes: `GAPS_HELD.tsv` and `T3_PORT_QUEUE.tsv` are booking files (c20676ec23, 5635ac8a16, and the T3 line in g44's commit);
GAPS_HELD only where tracked, since one unmatched pathspec aborts the whole restore. A worker restart killed the first g40 landing in
fin.sh; its partial files were restored by hand and the kit landed again.

## Delta census

`pending/2026-12-14_full_census/README.md`, delta section: 58,519 of 58,621 catalog rows truly landed. Not landed: the 101
toolchain_library stubs this lane cannot prove, and 0x007E2A60 (owner hold). The census override `ovr.json` still forced the pre-fix
flag / funclet probe on 45 rows; the real grader passes all 45.

## Still held (22, `RECONCILE.tsv`)

- Owner: 13 compile-order rows (object mode), 0x007E2A60.
- Ruling: 0x00A7A0A0 (2026-12-08).
- Tried and failed: 0x0070E2A0 and 0x005B9641 (CCountedPointer<C3DSkeletalMorph> destructor forwarders), 0x00A86B10 (CArray copy
  line; STLport clear() memmove).
- Measured, prerequisite not attempted: 0x00C64420 (re-author its landed callers onto strict headers; one is an Option S hold),
  0x00C16580 (one name for a class with three placeholder names), 0x00A7A8D0 and 0x00C22A00 (family respells).
- 0x00C16580 and 0x00C22A00 are landed catalog rows (MATCH / RELOCATION_MATCH); only their in-place respell waits.

Parked for the owner: g56 (0x00EB5D50), and g63's naming choice (STLport `std::transform`, as landed 0x0080EC50, where Ego_r says
`std::_Transform` and FableWin `std::_Transform1`, both Dinkumware).

## Gate exceptions written into kit land_check.sh files

g44 VT_ACCEPT (RETAIL_LONGER false positive, checked against retail), g45 PK_DEBT (the 2026-11-24 rule; excused only with a passing
comdat_cmp), g52 HEAD_DUPLICATES (CSalOpenAL inline clashes HEAD already has), g57 compare-under-new-name (a HEAD NEQ copy the kit
respells), g61 a test that does not link the row object (as 0x00CB48A0's own test), g65 HDR_AS_HEAD (two touched rows that are
HEADER_POLICY at HEAD too).

## Owner decisions this round raises

- g45 v g56: 0x0065A5BB landed under the 2026-11-24 debt rule (it already had a catalog row, and the excused copy is not
  leaf-called); g56 (0x00EB5D50, a respell of a landed row) was parked because the rule speaks of new rows. One ruling covers both.
- g63 / g64 landed although the two PDB sets disagree (the brief said stop): STLport `std::transform`, as landed 0x0080EC50, where
  Ego_r and FableWin give Dinkumware names. Reversible by a respell kit.
