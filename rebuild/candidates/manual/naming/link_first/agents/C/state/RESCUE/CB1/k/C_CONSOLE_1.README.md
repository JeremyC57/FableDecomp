# C_CONSOLE_1: 4 rows, the console functions use the real console classes

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02. The two rows that C_STRINGS_2 left out, and the constructor that one of them expands. Every row's own function keeps its bytes.

| Row | Is | Change |
|---|---|---|
| 0x009EB260 | CConsole::SendMessageToUser(const CCharString&) | the local classes CConsole_Retail, CConsoleCommandLine and CCharString go; engine/CConsole.h takes their place |
| 0x009EB590 | CConsole::ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&) | the whole file stood in a namespace of its own with nine local types; now engine/CConsole.h, CGenericVar.h and the shared map. The two forced inlines of the local types go |
| 0x009EEA10 | CConsoleCommandLine::CConsoleCommandLine(const CCharString&) | name unchanged; the body stands in engine/CConsoleCommandLine.h now, because 0x009EB260 expands it |
| 0x009ED190 | CConsole::Initialise(char, EInputKey, const CFontBank*) | name unchanged; its three used deleting destructors equal their homes now, see below |

Both console names are in Ego_r.pdb and FableWin.pdb. 0x009EB590 is registered under this name by the landed CConsole::Initialise 0x009ED190.

## 0x009ED190: three used copies cured

C_CALLERNAMES_7 named them as open work. The class tables of the file use the deleting destructors of CConsoleInputBase, CConsoleVariable and CConsoleCommandBase. At HEAD each copy had 30 bytes and called the class's destructor; the homes 0x00413480 (39 bytes), 0x00413780 (39) and 0x00414FC0 (61) have it written out. The local classes now have the inline destructors that engine/CConsoleCommandBase.h gives the homes (CConsoleVariable declares none, as in engine/CConsoleVariable.h).
They also declare the other virtual functions, in the order and with the access of the shared headers. So the tables 0x0122E5B0, 0x0122E638, 0x0122E5C8 and 0x0129C4E0 have all their slots; at HEAD each held slot 0 alone. Every slot names the function that Fable.exe has there. The three copies and the fourth, `??_G?$CConsoleCommand@VCConsole@@` (0x009EFFF0), equal their homes, and the row's own function keeps its bytes.
The classes stay local: the row calls the constructor 0x00414F30 out of line, while the shared header has it inline, and it needs two more constructors that the header does not have.

## Header changes (all opt-ins, off by default)

- engine/CConsoleCommandLine.h: `FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY`, the body of 0x009EEA10, beside account B's `_CTOR_BODIES` for the other two constructors.
- engine/CConsole.h: `FABLE_RETAIL_CCONSOLE_SENDMESSAGE`, two declarations; `FABLE_RETAIL_CCONSOLE_CONSOLELIST`, RegisteredConsoleInputs as the map that Ego_r.pdb has (12 bytes at +0x40, no change of the layout) and one declaration.
- engine/CConsoleCommandBase.h: with the same switch, CConsole is a friend. That is a guess: a PDB does not record friends. It rests on the access: 0x009EB590, a static member of CConsole, reads the name of each input, and FableWin.pdb has GetName as a protected member (?GetName@CConsoleInputBase@@IBEABVCCharString@@XZ).

## Home change

0x009EEA10 turns from a strong definition into a pick-any one, like 0x009EA2B0 and 0x009EA2E0 of B_CONSTRUCT_2 (HOME_CHANGE.tsv, MAY list of home_change.py). An unnamed namespace holds one function that uses the constructor, so that the compiler writes it out.
- Fable.exe has it inline at 0x009EB260: inline_places.py says FOUND, the place holds 0x0099A2D0, 0x0099EC30 and the class table 0x0129C400, as the home does.
- Home and place come from the same object, lib_console2.obj, in Ego_r.pdb and FableWin.pdb. That alone would not be enough, because a plain function of the file could be expanded there too. What decides is the place inside the object (rule of account A in EXTRA_RULES.md: VC7.1 writes ordinary functions in source order, an inline one when something needs it):
  - FableWin.pdb: function 64 of the object, directly behind its first user SendMessageToUser (63) and before RunTextCommand (65).
  - Ego_r.pdb: function 99 of 146, between instances of std::_Tree (98) and std::vector (100); SendMessageToUser is number 51.
  - Fable.exe: 0x009EEA10 stands between the tree iterator's operator-- 0x009EE8A0 and list<CConsoleCommandLine>::insert 0x009EEB00; SendMessageToUser stands at 0x009EB260.

## Evidence and state

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All four are equal, and so is every copy with a known home.

**Counts.** Entries 228, 302 and 320 of plan C3, the three the plan has for 0x009EB590. The other three rows are in no entry.

**Tests.** The tests of the four rows are models, as before: they check what the functions do on their own small classes. They do not change.

**Copies.** COPIES

**Checks.** Behaviour tests on the staged kit: 4 PASS (logs/kit_tests.log). Call targets: logs/calltargets.log. Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the console's functions use the real console classes, 4 rows
- Body: CConsole::SendMessageToUser and the console command that lists the inputs containing a text had local copies of the console's classes. They use the shared headers now, and the constructor that the first one expands stands in the header. The classes of CConsole::Initialise get their inline destructors and all their virtual functions, so its deleting destructors and class tables equal Fable.exe. The function of every row keeps its bytes. The header additions are opt-ins, off by default.
