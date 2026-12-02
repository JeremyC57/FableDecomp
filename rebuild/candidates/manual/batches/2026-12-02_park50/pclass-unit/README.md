# Game-definition-manager storage and Boost reset

The two donor PDBs both record the initializer and atexit destructor for CGameDefinitionManager::PClass. The original counted pointer holds Data at +0 and Info at +4. The retail initializer registers the destructor that releases this same eight-byte object. Each address retains its own test. The linker takes the single translation unit once under the branch Option S rule.

The local-function check verifies both complete function bodies, static COFF symbol indices and sections, CRT startup registration, storage and both external call targets. A separately run native control rejects changed bytes, wrong addresses, externalized storage, and a same-named symbol in another section. Run test_compiler_local_pair.py with the repository, the compiled initializer object and --initializer 0121a389.

The separate 23-byte Boost reset uses the existing scoped_ptr body. Its native code contains no relocations. The 11-object baseline and equivalent 10-object reconstruction each have zero duplicate symbols. A planted second copy of the PClass owner produces a duplicate definition. The surrounding CMainGameComponent::Init has its own landing checks.
