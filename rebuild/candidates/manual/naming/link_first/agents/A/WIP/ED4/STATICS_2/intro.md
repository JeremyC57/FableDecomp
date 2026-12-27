**Problem.** Eight static variables had made-up names and types (`g_tree_013bca04`, `g_AutoTinyThunkObject_013badb4`, `CUnprovenGlobal_013CA8A8`), and the STLport functions that build and destroy them had names of a made-up tree class.

**Change.** %ROWS% rows:
- 8 initializers and 8 exit destructors: `LSocketServer::ListOfSocketContainers`, `CNavigatorExternalInterface::AgentLists`, `CTCAvoidRegionExit::DistMap`, `CAFile::DebugReadOnlyDrives`, `NProfileTimer::ProfilingInfo`, `DoorTypeSymbolMap`, `AttitudeSymbols`, `GVertexShaderConstantLayoutEmpty`.
- 14 STLport functions of these containers (`std::set<char>`, `std::map<long, NProfileTimer::CProfilingInfo>`, two lists): written from the shared `stlport/` headers by an explicit instantiation.
- 5 rows that read one of the variables under another name.
