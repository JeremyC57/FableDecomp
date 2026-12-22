# OWNNAMES_DELDTOR_2: the sound allocators and the font state blocks (blocks 5)

Written for HEAD 5af3fec296. No older sheet covers these rows. 9 edited rows, two headers with add-only opt-ins and one new header (header.patch). Nothing was compiled.

## Names
- 00a3e290, 00a3f9c0, 00a3f9e0 each stand in slot 0 of one class table: 0129d264 LHA::CAllocator, 0129d294 CBBBSoundAllocator, 0129d2a4 CBBBSoundPhysicalAllocator (type descriptors; both derive from
  the first). No PDB lists the three spellings; FableWin.pdb has the type record of LHA::CAllocator: written virtual destructor, Malloc, Free.
- 00a5ee70 (0129d594) and 00a63320 (0129da5c): CStreamingFontBankStateBlock and CFontBankStateBlock, ??_G in FableWin.pdb and Ego_d.pdb. The class they are named after today has its own row 009fcca0.
- 00a5ee40 is slot 3 of 0129d594: ?Set@CStreamingFontBankStateBlock@@MAEXPBVCBankStateBlock@@@Z in Ego_r.pdb and FableWin.pdb. Its twin 00a632f0 is in A's lane: do not touch it.

## Rows to edit (drafts in src/, tests unchanged)
- The five deleting destructors: the unit of the landed 00a61f70 (and of 0067f560 for the abstract LHA::CAllocator).
- 00a5ee40: member by member through the shared class; the nested state block comes from the Ego_r.pdb type record.
- 00a5f290: its local state block has a made-up Apply in slot 0; this is the open name of the list row 00a5ee70.
- 00a63630 and 00a3ef00 build the classes from local models. Their copies of the deleting destructors differ from retail and would face the new homes under one name, so both move to the shared headers.

## Deleting destructors: the three facts (A's standing permission of 14:51)
Each row has ONE 4-byte reference in the exe (the slot named) and no call or jump to it (whole file scanned). The drafts are units of their own; an include row is the alternative where permitted.
| row | only reference | destructor it runs | name in | candidate parent |
|---|---|---|---|---|
| 00a5ee70 | slot 0 of 0129d594 | base destructor expanded, store of 0129c82c (CBankStateBlock) | FableWin, Ego_d | 00a5f290 as edited here |
| 00a63320 | slot 0 of 0129da5c | the same | FableWin, Ego_d | 00a63630 as edited here |
| 00a3e290 | slot 0 of 0129d264 | own one expanded | type descriptor + FableWin type record | own unit; not covered by the permission |
| 00a3f9c0 / 00a3f9e0 | slot 0 of 0129d294 / 0129d2a4 | base destructor expanded, store of 0129d264 | type descriptor only | own unit; not covered by the permission |
The permission asks for a class name from two PDBs. The three allocator names do not have that, so an include row for them (parent 00a3ef00) needs a question to A first.

## Settled: do not decide again
- LHA::CAllocator is not `novtable` in the shared header: the deleting destructors store its table. In 00a3ef00 the base store stands directly before the derived one and falls away as dead. If it does
  not, keep the old local base class in 00a3ef00 with an inline destructor and only rename its slots.
- The other binders of 009fcca0's table (009febc0, 00a013d0: ??_7BankState@@6B@) are private stand-ins: alias, leave.

## Side findings, not in this sheet
- 00a3f960 / 00a3f990 are slot 1 and 00a3f970 / 00a3f9a0 slot 2 of the allocator tables: Malloc(unsigned int) and Free(void*) by the type record of the base. The last two carry generated link-only names
  and are in A's lane. When A has landed them, all four can take the names the new header declares.

## Order
After or before OWNNAMES_DELDTOR_1: no common row or header. Claim every edited row that rows.tsv marks as unclaimed.

STATUS: READY TO TRY (9 drafts must be compiled). Weakest: 00a3ef00 (561 bytes, long constructor) because of the base class store.
