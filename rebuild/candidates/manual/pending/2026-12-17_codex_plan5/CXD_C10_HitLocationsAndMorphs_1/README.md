# CXD_C10_HitLocationsAndMorphs_1

Base: 33016ed00552d43dd5f6f190f26f7c63841f03ee

## Scope and coordination

Seven decisions only. P2 reserves 008168b0 and 008169b0. P3 reserves 00818c20, 0081aa50, 0081b160 and 0081c490. One caller at 0081e1b0 is parked. The 008119a0 owner would stand alone below minimum size. No source or header changes.

## Evidence

Use the PDB anonymous namespace identity for comparison. The compiler chooses its own per-file hash. Keep the landed retail iterator type and the by-value pair parameter. The debug _Push_heap takes an rvalue reference that is absent in VC7.1. The additional 0081e030 callers include 0081b2a0 and 0081e150. The old MorphPair20 spelling at the former deserves a layout check during the coordinated port.

- 008119a0  CTCEntityEvents::AddEvent 008113c0 stores this deleter at 008113ee for its list of CCountedPointer<NEntityEvents::CEventBase>. It calls the deleting virtual with flag one. FableWin 025aa990.

- 00815f00  Ego_r 0080ebb0 agrees. The typed selection takes the intersection buffer, count, ray origin and two vector references at 00816993 and 00816a89. FableWin 024e31a0.

- 00817540  00818c20 calls at 00818c79. FableWin 024eb490 establishes both anonymous struct types for these 32-byte intersections. The retail loop inserts each hit without checking the lower bound. VC7.1 retail probe.

- 00819b10  0081aa50 builds the 24-byte texture pair in the call slot at 0081ab14. FableWin 027c6880 confirms element and comparator. The landed 004485e0 family gives the STLport spelling and int distance. VC7.1 retail probe.

- 00819ec0  CParticleMorphs::GetAllMorphsOfType 0081b160 calls at 0081b17a on the 40-byte pair map. FableWin 027b9c90 gives the const overload. Use CVectorMap.h const_iterator, a pointer in retail. VC7.1 retail probe.

- 0081bda0  0081d340 is the final insertion sort on texture pairs. It calls 0081c490 which passes the 24-byte value by copy at 0081c4d9. This inserts it at the front or shifts the larger entries. VC7.1 retail probe.

- 0081e030  CTextureMorphs::TransferBinaryIn 0081b300 calls at 0081b423. The sort passes its 24-byte pairs to 0081d340. The latter fixes the enum, class and comparator, independently of the former caller aliases. VC7.1 retail probe.

## Unresolved

- 00817f70  No direct or vtable reference identifies the container specialization. The constructor shape does not establish the type.

- 00819520  No caller or address-taken use. The 36-byte random-access copy alone cannot establish the element type.
