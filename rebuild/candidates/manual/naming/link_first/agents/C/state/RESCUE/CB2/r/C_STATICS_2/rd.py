FROM=', from a draft of A (E4_STATICS_2) with twelve more rows'
TITLE='eight static variables and their containers under their original names, NROWS rows'
SUBJECT='eight static variables, the functions that build and destroy them and their containers have their original names (NROWS rows)'
BODY='LSocketServer::ListOfSocketContainers, CNavigatorExternalInterface::AgentLists, CTCAvoidRegionExit::DistMap, CAFile::DebugReadOnlyDrives, NProfileTimer::ProfilingInfo, DoorTypeSymbolMap, AttitudeSymbols and GVertexShaderConstantLayoutEmpty had made-up names and types. Now one row defines each variable, its exit destructor includes that file, and every other row of the kit reads it by the same name, with the access letter of the PDBs.'
PROBLEM='Eight static variables had made-up names and types (`g_tree_013bca04`, `g_CStatic_009e5200_013badb4`, `CUnprovenGlobal_013CA8A8`), often a different one in each row that uses the variable. The STLport functions that build and destroy them had names of made-up tree and list classes. Two more were named, but not as in the PDBs: `ListOfSocketContainers` and `AgentLists` were public.'
SLOTLINE=''
NOTE_TABLES='The table of `CNavigatorExternalInterface` in 0x006CD890 and the two rows that include it is as at HEAD: 25 slots, all named, but the copy of its deleting destructor in these objects (31 bytes) is not the one of 0x004DF532. The kit does not touch it.'
WHAT={'FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES':'declares the private static `DebugReadOnlyDrives`, a `std::set<char>` (all three PDBs)','FABLE_RETAIL_CCRCSYMBOLMAP_CTOR':'declares the constructor and the destructor, both out of line (0x00A38500, 0x004D1D50)'}
ITEMS=['''**The eight variables.** Each name stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the raw files were read for this, not a list made from them.

| Address | Variable | Access | Defined in | Exit destructor |
|---|---|---|---|---|
| 0x013BB664 | `LHNetworkLib::LSocketServer::ListOfSocketContainers` | private | 0x01221840 | 0x0122A230 |
| 0x013D2834 | `CNavigatorExternalInterface::AgentLists` | protected | 0x01224320 | 0x0122AAA0 |
| 0x013BAF00 | `CTCAvoidRegionExit::DistMap` | private | 0x0121F430 | 0x01229E80 |
| 0x013BCA04 | `CAFile::DebugReadOnlyDrives` | private | 0x01223D40 | 0x0122A4F0 |
| 0x013CA86C | `NProfileTimer::ProfilingInfo` | - | 0x012240C0 | 0x0122A7C0 |
| 0x013BADB4 | `DoorTypeSymbolMap`, unnamed namespace | - | 0x0121EF30 | 0x01229B20 |
| 0x013B8A54 | `AttitudeSymbols`, unnamed namespace | - | 0x0121A630 | 0x01228DD0 |
| 0x013CA8A8 | `GVertexShaderConstantLayoutEmpty` | - | 0x01224140 | 0x0122A820 |

An exit destructor has no text of its own: it includes the file that defines the variable, and the compiler writes both functions from that definition. Their symbols `_$E1` and `_$E2` are the compiler's numbers within one file (SELF_MULTI_OK.tsv).''',
'''**STLport functions.** Fourteen functions of `std::set<char>`, `std::map<long, NProfileTimer::CProfilingInfo>` and the two lists come from the shared stlport/ headers. No PDB lists these names, because the PDBs belong to builds with another library; they follow from the type of the variable, which the PDBs do give. 0x0099A020 (`~_Rb_tree`) and 0x0099A0F0 (`~set`) have the same bytes; each stands next to the constructor of its class.''',
'''**`LSocketServer` in three landed rows.** 0x0090AA40, 0x0090AEC0 and 0x0090B160 bound the list under the public name. Their local classes now have the access of the PDB class records: all data private, the functions public. The class has no shared header.''',
'''**`GetDoorTypeSymbolMap` (0x0077F510).** The PDBs have it in an unnamed namespace, and it returns `const CSymbolMap&`; at HEAD it was a global function that returned a pointer. Its only caller, 0x0077F650, declares it the same way now. Both rows use engine/CSymbolMap.h in place of a local class.''',
'''**The digits of the unnamed namespace.** VC7.1 makes the eight digits in `?A0x........` from the path of the compiled file, so each object has its own and no text can give them all the same. The kit follows EXTRA_RULES.md (2026-11-20 and 2026-12-25): head, table and binding lines carry one set of digits, the objects are compared with the digits left out, and LEAFEQ.tsv and EXPECTED_MOVES.tsv have the form without digits. Fable.exe itself has five such strings in its class names and none of these namespaces, so the digits are those of the PDBs.

| Address | Name in heads, tables and bindings | Digits in the objects |
|---|---|---|
ANONTAB''',
'''**The old names are gone.** `g_CStatic_009e5200_013badb4` and `g_list_013bb664` were searched in the sources, headers, tests, manifest and tables. The kit replaces every line that has one, with two exceptions that are no kit files: `rebuild/oracles/data_vas.tsv`, which the landing makes again from the bindings, and `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/einit_proc/p3_pool.tsv` (lines 99 and 132), a list of work from an earlier round.''',
'''**0x006CC1E0 stays out.** It names `AgentLists` only in a comment; its object does not refer to 0x013D2834.''']
TESTS='The tests of 0x0077F510 and 0x0077F650 have the new signature and names. No other test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='The heads of the static rows name the three PDBs and the object file there. 0x004CDB10 said that the PDBs have no name for the map; they have `AttitudeSymbols`.'
OPEN='''- Rows outside the kit that still call one of its functions by another name: 0x00A399E0 (`~CCRCSymbolMap`, 0x004D1D50), 0x00B3EB90, 0x00BDB060, 0x00BDB310 and 0x00BDB5A0 (`~CVertexShaderConstantLayout`, 0x0098D710), 0x009D8570 (`_Rb_tree::_M_erase`, 0x009D8460).
- 0x00769270 is left out. Its pair is 16 bytes (long, bool, CCharString, long); a pair with `CProfilingInfo` of the PDBs (16 bytes, a double at the end) is 24. So the type in its name is wrong, and the right one is not known.
- 0x0090AC50 declares `ListOfSocketContainers` as public in a local class. Its object does not refer to the variable, so no name is affected.
- The loaded flag at 0x013BADB0 keeps the descriptive name `s_loaded`: no PDB lists the local variable.
- `CNavigatorExternalInterface`: the deleting destructor in the objects of 0x006CD890, 0x006CD7B0 and 0x006CE710 differs from 0x004DF532, as at HEAD.'''
import re as _re
_o=[]
for _a,_n,_rs in (('0x013BADB4','DoorTypeSymbolMap',('0121ef30','0077f510')),('0x0077F510','GetDoorTypeSymbolMap',('0077f510','0077f650')),('0x013B8A54','AttitudeSymbols',('0121a630','004cdb10','004ce1b0','004ce550'))):
    _h={'DoorTypeSymbolMap':'e24fd242','GetDoorTypeSymbolMap':'e24fd242','AttitudeSymbols':'d72a006d'}[_n]; _d=[]
    for _r in _rs:
        _b=open(M+'e/%s.obj'%_r,'rb').read(); _d.append('0x%s %s'%(_r.upper(),_re.search((r'\?%s@\?A0x([0-9a-f]{8})@'%_n).encode(),_b).group(1).decode()))
    _o.append('| %s | `?%s@?A0x%s@...` | %s |'%(_a,_n,_h,', '.join(_d)))
ITEMS=[i.replace('ANONTAB','\n'.join(_o)) for i in ITEMS]
