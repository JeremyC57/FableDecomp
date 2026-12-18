# CXD_D13_ConsoleAndSort_1

Base: 50f2b33e8d3595c979d7f0a34c7d8b736617eaa7

Shared STLport rows in the 009b and 009e engine code. Decisions only. No header, source or relocation changes. The nine-name screening list passed. Only the five unshared owners were selected for a build. The shared 0088ab90 remains with MapAndGameplay.

- **009b58b0**  `void __fastcall std::__linear_insert<class CWideString *, class CWideString, struct std::less<class CWideString>>(class CWideString *, class CWideString *, class CWideString, struct std::less<class CWideString>)`  
  009b58b0 to 009b1870. The typed unguarded step carries std::less<CWideString>. The guarded branch shifts by copy_backward at 00497460 then assigns the by-value CWideString. Shared with B. The row uses stand-in declarations of both copy_backward and __unguarded_linear_insert. Coordinate 00497460 and 009b1870 before removing either binding.

- **009ee180**  `void __fastcall std::_Construct<class CConsoleCommandLine, class CConsoleCommandLine>(class CConsoleCommandLine *, class CConsoleCommandLine const &)`  
  Placement copy constructs CBaseClass, installs table 0129c400, then copies CurrentEntry, UserEntry and CursorPosition. These are the Ego_r fields of CConsoleCommandLine. The list insert at 009eeb00 identifies the same record. Shared with A and C. Coordinate the vftable at 0129c400 and string copy at 0099ec30. Use the landed engine/CConsoleCommandLine.h layout, and verify virtual tables on every emitting object.

- **009eee50**  `void __fastcall std::_Construct<struct std::pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>>, struct std::pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>>>(struct std::pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>> *, struct std::pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>> const &)`  
  The typed tree lower bound at 009eec10 and find at 009eed20 identify the 1ch-byte console tree node. This constructs its 12-byte value with a string key and counted CConsoleInputBase pointer. The deleting destructor 009eedc0 is immediately before this copy. No mesh bank operation occurs in this console unit. Shared with C. The local mesh-bank type must leave both source and test. Verify the counted pointer increment and null destination case. Coordinate the string copy at 0099ec30 before porting.
