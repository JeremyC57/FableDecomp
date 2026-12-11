# NScript::CQ_NewOakValeIntroScript::Init

The selected primary now matches all 3,306 bytes and 212 bound operands in the factory and production RegisterScripts builds. The source, replay, provenance and current integration gates are in t1b/00daadd0/grouped/PROBES.md. The experiments below record earlier builds.

The debug class exposes Init inline. The register-scripts experiment restores that class in the original RegisterScripts translation unit and uses its normal Alloc registration. CONTEXT.tsv records the ordinary inline, STLport finish-local and forced push_back results using the in-class body on the current headers. The retail function has 42 overflow calls and twenty out-of-line _Construct calls, starting after the first 22 insertions. The forced push_back form emits 3,406 bytes and zero _Construct calls. The ordinary in-class form emits 1,757 bytes with 42 calls to push_back. Neither is a match. probe.py reconstructs the header experiment and compiles the real production registration function or the isolated class. No names changed.

The original Bard script members in `object-mates/` independently reproduce the 3,406-byte body with ordinary push_back. A separate compiler budget experiment there binds the first 2,797 bytes exactly. The final seven append sites still differ. See `object-mates/PROBES.md` for the source assumptions and replay.
