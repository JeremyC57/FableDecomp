# CXD_D9_PKAudioOwners_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

All nine addresses were open on this base. Four parent names and two vftables passed the pending checker. Three unwind records inherit the associated parent symbols. This kit contains decisions only and shares the declarations and callers identified below. It has no staged sources or landing gate result.

## Dependencies and integration

- **CX_D8_PKCTROperations_1** establishes the two allocator slots. Apply those names before reconciling 012b2f60. The region-map construction and the tree constructor in CXD_D8_DispatcherLists_1 must agree on PKCTRAllocator.
- At 012b93d4 the first slot at 00c62f30 calls the ordinary virtual destructor. The inherited base cleanup in 00c62bb0 reaches the same body. Keep the two established method names at 00c62e40 and 00c62e60. The class stem comes directly from the retail error path.
- **CXD_C8_DecoderRequests_1** identifies the mailbox constructed at 00c48800. The adjacent 00c487b0 has no incoming retail call. Its exact cleanup shape and placement beside this constructor identify the request mailbox as the likely owner. The other decoder reply mailboxes share the cleanup pattern. The destructor assignment is descriptive.
- **CXD_D9_PKCQueues_1** identifies SReadRequest at 012b8364. Use that specialization when reconciling the +48h mailbox in PKCBufferedReader. Its Send takes a pointer to the one-word value. The thread-safe frame stack at +48h in the separate frame streamer has its own slot array and a different destructor.

## Unwind associations

The parent addresses are explicit in the three landed unwind sources. Keep each parent's spelling for its unwind record.

| Parent | Unwind | Operation |
|---|---|---|
| 00c487b0 | 012157d0 | Decoder request mailbox destruction |
| 00c49d00 | 01215b40 | Frame stack destruction |
| 00c4bd70 | 01215eb0 | Read-result mailbox send |

## Evidence

All addresses below are retail addresses. The class, operation and template names use existing bindings, the indicated class-file string and the two verified slot sequences.

- **00c487b0**  `public: __thiscall CDecoderRequestMailbox::~CDecoderRequestMailbox(void)`  
  The decoder unit has SDecoderMessage destruction at 00c48740 and this mailbox cleanup at 00c487b0. This releases PKCSemaphore at +1ch then PKCCriticalSection at +0. The constructor follows at 00c48800 with Take at 00c48860 and ProcessMessage at 00c48960. The enclosing constructor 00c485e0 creates the request mailbox at +18h. No direct caller.
- **00c49d00**  `public: __thiscall CFrameStack::~CFrameStack(void)`  
  00c49650 to 00c49d00. The frame streamer frees its +48h member here. The constructor at 00c49820 calls CFrameStack::CFrameStack at 00c49c90 for the same member. The slot block at +1ch is released before PKCCriticalSection at +0.
- **00c4bd70**  `public: long __thiscall PKCMailbox<struct SReadRequest>::Send(struct SReadRequest const *)`  
  00c4ab90 to 00c4bd70. OnReadComplete submits the address of a one-word request ID to the reader mailbox at +48h. This locks, returns one if full, otherwise releases the semaphore and calls Put via slot one of the queue at 012b8364. Send follows the const-pointer ABI at 00c1b130 and 00c1dc40.
- **00c62e10**  `public: virtual __thiscall PKRASlaveObject::~PKRASlaveObject(void)`  
  00c62f30 to 00c62e10 to 012b93d4. The first slot at 012b93d4 is the deleting destructor. It calls this body, which restores the same table used by the constructor at 00c62e20. The cleanup in 00c62bb0 also reaches this base.
- **012b2f60**  `const PKCTRAllocator::'vftable'`  
  00c194f0 to 012b2f60. The tree constructor installs this allocator table. Free at 00c19640 and Allocate at 00c19650 are established by CX_D8_PKCTROperations_1. The same declaration appears at 00c18e20 and the region map also installs it at 00c467f8.
- **012b93d4**  `const PKRASlaveObject::'vftable'`  
  00c62e20 to 012b93d4. Installed by the constructor and restored by the destructor. The three slots are deleting destructor 00c62f30, OnComplete 00c62e40 and PassToSlave 00c62e60. Slot two reports a null slave with the class file string.
