# MESH (homes 00a9b030, 00a9b0c0; Option S unit)

## Names
- 00a9b030 C3DMeshFileRootChunk::FindFirstSubMesh() const, 00a9b0c0 ::FindNextSubMesh(previous) const: selves already right (both PDBs; landed caller 00a6cc10 binds them so) (read).
- 00a9b460 CountVertices, 00a9b550 CountTriangles: selves right, unchanged.

## Rows to edit
- 00a9b030 = OWNER: recipes/00a9b030.cpp (all four bodies in PDB member order). Stays strong.
- 00a9b0c0, 00a9b460, 00a9b550 = THIN: thin/<addr>.cpp. The recipes/ files for them are the same unit with another Leaf line; they only show that each row grades.
- 00a9b460, 00a9b550: their own strong copies under the wrong names GetFirstSubMesh / GetNextSubMesh go.
- 00a6cc10: right names, no copy. Nothing.

## Settled, do not decide again
- The clash screen's "caller has no recipe" was only a file-name question: SR11's files are me_<addr>.cpp; B7 graded them under p9_b7/w2_out, copied here.
- All four bodies in the recipe objects are IDENTICAL to the landed ones (objects on disk).
- Parents first: the landed owner emits no strong copy of another landed row (read from its object).
- Opt-ins C3DMESHFILEROOTCHUNK_COUNTS and C3DMESHFILESUBMESHCHUNK_COUNTS are at HEAD; no header edit.
- No name changes, so only the two reloc_bindings lines go.
- First Option S kits get a look by A before queueing.

STATUS: READY
