# shape3 (NFB13): held. Nothing lands.

F-NFB12-2 (0x00762E10's stand-in bindings) and 0x007624E0 / T3 nf303 (F-NFB11-1) stay open. See HELD.tsv H-NFB13-3 and H-NFB13-4.

## Draft: held/00762e10.cpp
The draft builds on the headers 0x00762D80 EditUpdateDelete already uses, plus:
- FABLE_RETAIL_STLP_VECTOR_C, which gives an out-of-line operator= 0x0075B8D0 with its body visible;
- a new add-only opt-in, FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST, in held/HEADERS/engine/NShape_CClosedShapeBase.h. It is FableWin
  ?GetPointsList@CShape@NShape@@QBE?AV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@XZ (0x025D6340, one PDB set);
- a strong copy of UpdateDisplacePoints 0x00761200 (R3, pk EQ to retail).

The UpdateDisplacePoints copy is what lets VC7.1 fold delta.Z = 0 into the `mov edx,[eax] / mov [eax],edx` Z copy and reuse delta's slot.

**Result: DIFFER, 99 v 101 instructions.** Only one thing is left. Retail keeps `points._M_start` in ebx from after operator= to the final
free (0x00762E93 / 0x00762F0B `mov ebx,[esp+0Ch]`, 0x00762EC9 `test ebx,ebx`), with the else arm placed after the epilogue. For that,
VC7.1 must see that GetInstantiationFromEnum 0x007624E0, which takes `points` by non-const reference, never captures it. In retail that
body is in the same TU, together with its callees: the CBasicShape / CTrack ctors 0x00762440 / 0x00761F40 and Reset 0x007642C0.

That makes it an object-mode unit with 0x007624E0. A strong copy of 0x007624E0 is not possible: that landed row itself relies on a no-escape stand-in Reset.

## 0x007624E0
The enumerator respell (SHAPE_CLOSED / SHAPE_LINE; NFB12's draft in agentNFB12/runs/shape2/held/) changes no bytes. It cannot land while
T3 nf303 names the row, and nf303 resolves only once 0x00762E10 binds GetInstantiationFromEnum by its PDB spelling, which is the object-mode
unit above.
