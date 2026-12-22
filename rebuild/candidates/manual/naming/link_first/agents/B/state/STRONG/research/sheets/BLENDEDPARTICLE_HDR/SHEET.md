# BLENDEDPARTICLE_HDR: one shared header for CBlendedParticleEffectSet (lane B)

include/CBlendedParticleEffectSet.h = the new rebuild/include/engine/CBlendedParticleEffectSet.h. src/ = whole files (14); alt/ = other forms (2);
after_B_DEFDTOR_1/0045185f.cpp = that row on the text of the kit at A. rows.tsv = every row; tables.tsv = table lines; edits.patch = the exact change.
READ = read in Fable.exe, a source, a PDB name list or a table. INFERRED = concluded. Nothing here was compiled or run.

## The header
- READ: Ego_r.pdb layout, 16 bytes: long Particle1Index +0, float Particle1Value +4, long Particle2Index +8, float Particle2Value +0xC.
- READ: TransferBinaryIn 0046944c and TransferBinaryOut 00469345 are in Ego_r and FableWin. The default constructor is in FableWin only; retail has it inline (00469435 stores 0, 0.0f, 0, 0.0f).
- No shared header defines the class today; engine/CMaterialDef.h only declares it forward and stays as it is.
- The size assert has a pinned name (FABLE_STATIC_ASSERT_AT), so that later line changes in the header are neutral.

## Which rows take it
13 of the 13 rows with a local model. 0045185f has none today; the text of B_DEFDTOR_1 brings a one-line model, so it becomes the 14th after that kit.

No change to the row's names, and none expected in the bytes (12): 008ee790 008ee890 00469381 00469345 00469435 0046944c 00469639 004695b3 00450fac 0045c212 0045c19f 0045c2a2.
- INFERRED for 00469639 004695b3 00450fac 0045c212 0045c19f 0045c2a2: their models have no constructor, the header has one. They only copy, compare or free values, and the copy constructor stays the implicit one. Retail's own class has the constructor too.
- 00469381: the model is the same class text as the header; new are one method declaration and the assert. The row has a frame, so look at it first.
- 008ee890: the opaque 4-byte class becomes the 16-byte class; find reads the key only.
- 00469345 also drops its local CDataOutputStream for the shared one (same two callee names).
- 0046944c keeps its local CDataInputStream, 00469435 its local pair, 008ee790 its local map nodes: not part of this sheet.

Name change (1): 00469309, below.

## Wrong names to mend at the same time
| row | today | right | evidence | draft |
|---|---|---|---|---|
| 00469309 | self has the made-up stream CDataOutputStreamWriter and a 3-argument map | ??$GFSerialiseMapBinaryOut@... (CDataOutputStream&, 4-argument map) | Ego_r 00470a7e and FableWin; the only caller 004692d4 binds it so already | src/ = shared map and traits, the form of landed 004ecd6b (LOW-MEDIUM: the zero stores of the traits' DefaultVal must vanish, as they do in 00469381). alt/ = only the stream and map names change in the local model, no change in code expected |
| 00450747 (extra row) | CLTextTreeWalkThrough::BuildTreeArray | _M_erase of this tree | called only by itself and by the clear 00450fac, which binds it so already | src/, the form of landed 004508d6 |
| 00450fac | label _global / RbTree_Clear_00450fac | the tree's clear | the self is right already | label only |
| 0045185f | dtor_0045185f with a made-up CActiveFile | the tree's destructor | calls 00450fac, frees the header node; called at 00455d4d on CMaterialDef +0x8C, and by a jump at 00453386 (~map) | done by B_DEFDTOR_1; here only the header swap |
| 008ee790 | calls 008ee890 as ?find@CBlendedEffectMap@@... | the const find of the tree | 008ee890's own Leaf | private stand-in: alias, leave. alt/008ee790 mends it with engine/CMaterialDef.h and the shared map, MEDIUM for bytes |

All other selves are right. File names that only look wrong stay (CTCCarryable_OnKill_00450fac, CActiveFile_OnReadFinished_0045185f, LTextTreeWalkThrough_BuildTreeArray_00450747).

## Seen on the way, not drafted
- 008ee850 (placeholder names CUnproven...): INFERRED to be _M_find of the same tree. It lies directly before 008ee890, as 007f97f0 lies before the find 007f9830; of 48 such bodies only these two have a find right behind. No reference in retail proves it: one source at most, needs a descriptive line.
- 008ee8e0 (11 bytes, no row, no reference): passes its arguments to 008ee890, so INFERRED map::find const of the same map.
- 00451835 and 0045336d (tree and map constructor) and their helper 00450fd5 still have placeholder names. 00455cd1 calls 0045336d for the map at CMaterialDef +0x8C. A separate small job.
- 006327e0, 004e910f and 004ec85a have the same made-up CDataOutputStreamWriter in their selves; their callers bind the right names.

## Claims and other lanes (at the commit below)
- In flight at A: 008ee890 (TH1), 00450fac (LF23). Ask A, or leave both out: the other rows do not depend on them.
- 0045185f is in B_DEFDTOR_1 at A: only after that kit has landed.
- Ours already: 00469381 (B_SH_SCALAR_READERS), 0045185f.
- No claim yet: 008ee790 00469345 00469309 00469435 0046944c 00469639 004695b3 0045c212 0045c19f 0045c2a2 00450747, and the new header.
- Only DEFDTOR_2 and scalar_readers name these rows among the sheets. No source or header includes a file edited here. All tests are self-contained: no edit.

STATUS: ready to build; 00469309 and 00469381 first. 12 rows can go now with new claims (00469381 is ours already), 2 wait for A's word, 0045185f waits for B_DEFDTOR_1
CHECKED AT a8fda4735463a64d68cfc38d5d52a67e4d42c59a
