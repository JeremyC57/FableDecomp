# CTCLook::OnAppearanceDraw at 007542B0

The retail procedure matches across 2,266 bytes and 591 instructions under VC7.1 /O2 /Oy. PRIMARY_OPERANDS.tsv records each of its 43 relocation fields and 22 distinct targets. CONSTRUCTOR_EVIDENCE.tsv identifies both calls to the original CPrimitive enum/long constructor. The catalog owner uses a shortened leaf. The caller and owner-selection checks remain open.

The FableWin caller uses bitwise OR for the draw reasons at 025B39F8 and 025B3A03. It calls GetEyeGraphic on the live parent, checks the same head primitive separately for setup and attachment, and reads the parent scale at mesh initialization. Left and right scope-local matrices use the original TransformRightHandedSet path with copied up and forward vectors. The shared CRightHandedSet::Init definition receives the transformed vectors. The eye mesh and primitive names, interp, rotation angles and the repeated matrix scopes are recorded in PDB_LOCALS.txt.

FableWin constructs CEnginePrimitiveAttachmentInfo by zeroing Flags at 025B470F before constructing the two names at 025B471B and 025B472D. The opt-in change in HEADERS.patch restores this missing initializer. The direct retail comparison confirms each inline initialization. BOUNDARY.tsv records the return and following alignment.
