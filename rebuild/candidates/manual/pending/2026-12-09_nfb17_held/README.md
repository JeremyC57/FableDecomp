# NFB17 held work (2026-12-09)

Agent NFB17 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB17.md`), coordinator account A. Agent files: AGENT_*.
- Landed (5 records, 23 rows): `batches/2026-12-09_landing_nfb17_{longfind2,longfind2b,setdtor,sndsys,less}`.
- Ruled: R-NFB17-1 (~CSoundEventManager is non-virtual in retail), built as sndsys.
- Held: 0x00519F50 (the second set<long> destructor copy): no provable name; keeps the made-up self, now at one address (D-NFB17-3).
- Debt (queued as PRIORITY nfb21): D-NFB17-1, the 14 long-key find binders left (local models; census in longfind2's evidence/CENSUS.tsv);
  D-NFB17-2, the CCrimeSet members onto std::set<long> (F-NFB16-5, not examined).
- Flags: F-NFB17-1, 0x00C10B30 is slot 0 of ??_7CSoundEventManager with a wrong made-up self (queued as PRIORITY nfb20); F-NFB17-2, the
  local CSoundEventManager / CSoundSystem models left in 0x00C13470 / 0x00C11D00 / 0x00C09380 (with nfb20).

## Ruling R-NFB20-1 (coordinator, 2026-12-09; agent NFB20, queue `PRIORITY nfb20`)
**Accepted.** Slot 0 of `??_7CSoundEventManager@@6B@` (0x012B2748, function 0x00C10B30) is LHA::CEngine::SetHeadroomBits(unsigned int), not the
header's `AddToWorld(void*)`.
- Evidence: Ego_r TPI 0x62cc0 and FableWin TPI 0x70bec both put it at vftable offset 0. The retail chain CSoundManagerLH::SetHeadroomBits
  0x00A3E330 calls GetEngine and then jumps to engine slot 0.
- Self: `?SetHeadroomBits@CSoundEventManager@@UAEXI@Z`. Its descriptive line is `style`, in the same form as the sibling slots
  0x00C10A90 / 0x00C10D40 / 0x00C12E50.
- Header: libpk/CSoundEventManager.h gets the add-only opt-in FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS, which swaps the slot-0
  declaration in the polymorphic branch (the PLAYEVENT pattern). The default is unchanged, and ppid must show every includer is identical.

## Ruling R-NFB20-2 (coordinator, 2026-12-09; agent NFB20, F-NFB17-2)
(a) **Which header owns which class:**
- libpk/CSoundEventManager.h owns CSoundEventManager, keyed `struct` as the landed selves mangle it (U).
- libpk/CSoundSystem.h owns CSoundSystem. Its duplicate `class CSoundEventManager` and its member-less CSoundSystem (no virtual dtor) cannot be
  fixed add-only.
- So 0x00C09380 stays parked, and the CSoundSystem.h unification is queued as a unit of its own (`PRIORITY nfb22`).

(b) **Approved: add-only, default-off opt-ins, each with a ppid proof:**
- declarations in libpk/CSoundEventSet.h (ctor 0x00C222D0, dtor 0x00C22520), libpk/CFader.h (ctor 0x00C26010, dtor 0x00C25E90) and
  libpk/CAudioResources.h;
- the new +0x7B8 layout branch for 0x00C13470 / 0x00C11D00, in libpk/CSoundEventManager.h.

**Respells:** 0x00C1C230 (`??1CTripleResource_00c1c230@@QAE@XZ`) -> `??1CAudioResources@@QAE@XZ`, and 0x00C1BED0 -> SetHeadroomBits (F-NFB20-1). Both
may join the same unit if every landed caller and every table witness is inside it. Use the exact PDB spelling where one exists, else a descriptive
line with its basis.

## Ruling R-NFB21-1 (coordinator, 2026-12-09; agent NFB21)
~CSoundEventSet (0x00C22520) is QAE and non-polymorphic.
- **Evidence:** no PDB set has the class. In the retail bodies, the ctor 0x00C222D0 stores only 0x012B3EC8. Slot 4 of 0x012B3EC8 is 0x00C25640,
  the ??_G of a 0x30-byte list, not the set. So the 0x784-byte set owns no vtable, and the 0x012B3EC8 list is its first member, not its base.
- **Header:** libpk/CSoundEventSet.h may get an add-only, default-off alternate body, FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE. It models the
  list as the member at +0, statically asserts the size and that offset, and pads only the remainder that can't be named. An opaque body is
  a fallback, and only with a reason.
- **Debt:** the default branch, which models the list as a base, is wrong. Flipping it is a later change that is not add-only.
