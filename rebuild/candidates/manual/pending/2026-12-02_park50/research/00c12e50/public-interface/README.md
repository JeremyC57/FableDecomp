# Streamed PlayEvent at 00C12E50

Ego_r type 0x62CC0 and FableWin type 0x70BEC both place the same member at LHA::CEngine virtual slot 14. The signature is int PlayEvent(LHA::CBank&, unsigned int, unsigned int, const LHA::CEventPlayOptions&). The CSystem slot 6 returns that engine and its slot 10 returns that bank interface. Retail PlaySample at 00AABF60 calls the corresponding bank lookup and engine slot. The selected implementation owns 741 bytes and its only whole-image absolute reference is the physical slot at 012B2780 in the concrete manager's table.

The implementation downcasts the bank reference to the 0xA4 implementation CScriptHost supplied by CSystem::LoadBank. The concrete constructor at 00C0EDF0 installs the seven-slot bank interface, constructs independent 16-byte lookups at +38 and +50, and sets the +48 and +4C flags. The resident sample and driver constructors register in those respective lookups.

## Production behavior

The selected body has 741 of 741 bytes and 33 physical operands. Its options loader has 296 of 296 bytes and 12 physical operands. The original VC7.1 full LINK executable resolves 14 identified functions to distinct production or co-owning production objects. The behavior test passes 9,600 playback scenarios, three native unwind cases and all 1,024 resource override masks. The lower setters are controlled test doubles validating each value, receiving object and call order. The public options constructor runs separately compiled original production code. The source and tests directories contain the reproduced C++ and the receipts directory contains the alignments, per-function owners and test outputs. Stock group checks and selected-row naming promotion remain separate gates.

## Scope and remaining holds

These are private projections. The header views incorporate the proven partial source layouts used by the test. The active public positional-audio header and its newer fixtures must be rebased and recompiled before applying shared headers. The two loaded operands at 00C27C10 have a definitive donor-backed input class. The private setter owner and existing spelling at each of its twelve physical callees need complete naming accounting. The Release path must use the process-wide mapped owner and preserve its already duplicated IsActive side section, and the request construction and deleting-dtor companions still require strict whole-cohort pair/link certification. The three selected handle-pool spellings have a recorded narrow wave-12 owner ruling. Preserve the existing OPEN baseline and queues.
