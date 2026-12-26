import os
TITLE='the sound bank is one class, CStreamSoundBank, and the rows that build it and the sound system write whole class tables'
TN={}
WHY='''The class with table 0x012B25A8 (0xA4 bytes) had these names in the tree: CScriptHost, CScriptHost_00c0e600, CUnprovenPKObject_00c099f0, CVtable_012b25a8, CCombatAbilityStrafeDef, CMemoryArena, CHobbeTorrent, CHTE_Executioner, CCollection and CFactory. Functions that work with it called each other under names that no row defines.

The constructor and the destructor of the bank, 0x00C0EDF0 and 0x00C0ECE0, wrote tables with one slot in place of seven (0x012B25A8, 0x012B221C), and the sound system's constructor and destructor, 0x00C094A0 and 0x00C09380, wrote 0x012B1E24 with one slot in place of 15 and 0x012B1C98 with one in place of 17. The classes stand in shared headers now, so VC7.1 writes the tables itself.'''
ITEMS=['''## The class

It is CStreamSoundBank everywhere now, the name that CSoundEventManager::PlayEvent 0x00C12E50 and its neighbours have. It implements LHA::CBank: the type records of FableWin.pdb and Ego_r.pdb give that interface seven slots, the table has seven, and PlayEvent receives the object as `LHA::CBank&`.

| Slot | Function | Name before | Name now |
|---|---|---|---|
| 0 | 0x00C0E970 | `CScriptHost::Post` | DeleteMe |
| 1 | 0x00C0E980 | `CHTE_Executioner_00c0e980::Query` | GetAudioDriverCount |
| 2 | 0x00C0EB70 | `CCollection_00c0eb70::GetAt` | GetAudioDriver |
| 3 | 0x00C0EA10 | `CScriptHost::ClearEvents` | RemoveDeferredTriggerTable |
| 4 | 0x00C0E6B0 | `CScriptHost::GetQueuedEvent` | GetDeferredTriggerParams |
| 5 | 0x00C0E600 | `CScriptHost_00c0e600::TryActivate` | SetBinaryLocation |
| 6 | 0x00C0FFA0 | `CLandscapeBackgroundPatch_vector_deleting_destructor` | the deleting destructor |

The seven slot names are the interface's. libpk itself has no PDB and no RTTI, so all other new names are descriptive (basis `style`, DESCRIPTIVE.tsv): AddDeferredTrigger 0x00C0E9E0 (was QueueEvent), DeleteAllDrivers 0x00C0EAF0 (DeleteAllScripts), DeleteSample 0x00C0EC10 (DestroyOwner), DeleteAllSamples 0x00C0EC60 (ClearAll), DeleteUnreferencedSamples 0x00C0EC90 (PurgeUnreferencedOwners), GetDriver 0x00C0EA70, CreateBufferedSample 0x00C0E7E0, Lock 0x00C0E5E0, Unlock 0x00C0E5C0, GetAlignment 0x00C0E6E0.''','''## Names that follow from it

- **0x00C08D40** is CSoundSystem::LoadBank, slot 10 of LHA::CSystem. It called 0x00C17640 as `CProcessor_00c09110::Load`; that function is OpenBankFile. It called the bank's constructor 0x00C0EDF0 and the owner's accessors 0x00C09920 and 0x00C099F0 with a class of its own, and 0x00C10100 / 0x00C100F0 as `CLockPair_00c10100::Lock / Unlock`, while their rows were `C::Act` and a free function `Activate`: they are CItemDispatcher::Lock and Unlock.
- **0x00C098F0** is the destructor of the same owner, PKCAutoDelete<CStreamSoundBank>. It was `CScopedObjectPointer::~CScopedObjectPointer`. Its only reference in Fable.exe is the jump at 0x01210AB3, unwind code of 0x00C08D40, and it deletes through slot 6 of the object's table, the bank's deleting destructor. Its descriptive line is replaced.
- **The load chain.** 0x00C16CE0 was RunProcessor in its row and RunBankProcessor in its callers; 0x00C174A0 was LoadBankFile in its row and LoadBankByFormat in 0x00C17640. Each has the callers' name now. The three unwind rows 0x01211E57, 0x01211E62 and 0x01211E6D still had the parent's older name LoadLookupTableBank; they follow the parent.
- **0x00C08940** was `CEventQueue_00c08940::Process`; the bank's DeleteMe and 0x00C08A00 called it by two more names. It is CSoundSystem::DeleteBank. 0x00C08A00 was `CEventQueue_00c08a00::ProcessAll`; the destructor 0x00C09380 calls it. It is DeleteAllBanks.
- **PKCAutoFile**, the holder of an open file: its destructor 0x00C31D90 was `CChangingStateComponent::AddChildDynamically`, and GetChecked 0x00C31DB0 returned `void*` in its row and `CAudioFile*` for its callers.
- **0x00C2E0C0**, the constructor of the bank processor, had one spelling in its row and another in libpk/CBankProcessor.h.
- **The samples.** The classes of table 0x012B32A0 (CStreamedSample, the sample that stays in the file) and 0x012B33C0 (CBufferedSample, the one in memory that an event asked for) are complete in libpk/CCustomDriver.h, beside CSample and CMemorySample. Seven of their slots were `GetIntMember` / `ReturnZero` placeholders; 0x00C1D8C0, 0x00C1D950 and 0x00C1D820 were members of CScriptModuleTimer.
- **0x00C0DF20** (row outside the kit) is `CString::operator<<(const void*)`, which formats with "%p"; engine/CString.h declared it for `const unsigned short*`.

**One text for the load chain.** 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0 and 0x00C17640 are functions of one retail source file. The rows had five different copies of it. All six have the same text now; each compiles to retail's bytes, 0x00C16F00 with its own flags (no /GS) as before.''','''## The writer of the serialise parser

The class with table 0x012B1AA0 was `CRequest_00c09110`. It is `PKSerialiseCWriter` now. The name is landed already: ValidateWriter 0x00C31A70 returns `PKSerialiseCWriter*` from the parser's second member, and the constructor 0x00C31990 puts it there. SerialiseBankMetaData 0x00C17820 passes the object of 0x00C09110 to that constructor, so the two are one class. Six rows have it in a name: 0x00C09110, 0x00C09860, 0x00C17260, 0x00C172F0, 0x00C17820 and 0x00C31990. The last two had the names of a message event (`CMessageEventThingFilter::TestThing`, `CValueHolder_00c31990`).

**0x00C172F0** was `Process_00c172f0(CProcessor_00c09110*, void*, void*, CRequest_00c09110*)`. Its own name changes with the writer class, and it still had an address in it, so it gets a name that says what it does: `ExtractBankMetaData`. No PDB, SDK file or oracle has a name for it; the name is descriptive and has its line in rebuild/oracles/descriptive_names.tsv. The four parameter types come from the call at 0x00C09168 and from the body:

| Parameter | Passed at the call | Use in the body | Type |
|---|---|---|---|
| ecx | the member at +0x5C of the sound system | slot 0 is called with the path and gives the open file | PKCFileManager* |
| edx | the file name of LHA::CSystem::ExtractMetaData | converted from wide characters by 0x00C16760 | const unsigned short* |
| stack | the member at +0x80, which SetBankParsingBufferSize(unsigned int) sets | not read | unsigned int |
| stack | the local writer (table 0x012B1B40, its base 0x012B1AA0) | goes to 0x00C17260 and from there to 0x00C17820 | PKSerialiseCWriter* |''','''## Two slips in retail, kept

When a bank file does not open, 0x00C174A0 appends the wide path with the operator for pointers: the message shows an address, not the name. 0x00C100F0, called when a load is done, turns the first list of the dispatcher into an array and then the same list into a tree again; its counterpart 0x00C10100 handles both lists. The rows say so.''','''## One home on the MAY list

The home 0x00C0F000 goes from strong to pick-any (HOME_CHANGE.tsv). It is ~CFindDriverByIndex, the destructor of the visitor that GetDriver 0x00C0EA70 sends over the drivers. Read by A and C in Fable.exe: 0x00C0EA70 builds the visitor (table 0x012B2240) on its stack, sets state 0, calls slot 10 and returns at 0x00C0EAC3 without a call of the destructor, while its unwind code 0x01211070 jumps to 0x00C0F000; the other reference is the call at 0x00C0F4B3 in the deleting destructor 0x00C0F4B0; no data word names it. So the destructor is inline: at the end of 0x00C0EA70 its only store goes into a dead object and is dropped. This is the dead table store that inline_places.py names as the exception to MISSING. The copy in the object of 0x00C0EA70 equals the home.

**Why its seven bytes name 0x012B2238 and not 0x012B2240:** 0x012B2238 is the table of the base class CDriverVisitor (slot 0 pure, slot 1 its deleting destructor 0x00C0F010). The base's destructor is expanded in the derived one, whose own store before it is dropped. 0x00C0F000 is not the base's destructor.''']

import subprocess,glob
def _unw():
    L=os.environ['L']; K='C_BANK_CLASS_1'; m=open(L+'/k/%s/model.tsv'%K).read().split()[1:]; H=glob.glob(L+'/v12/kt/head_*')[0]; by={}
    import re
    for a in m:
        t=open(glob.glob(H+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin-1').read(); p=re.findall(r'#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"',t)[-1]; by.setdefault(p,[]).append(a)
    x=lambda a:'0x'+a.upper()
    return len(m),'| Parent | Unwind rows |\n|---|---|\n'+'\n'.join('| %s | %s |'%(x(p),', '.join(map(x,by[p]))) for p in sorted(by))
_n,_t=_unw()
ITEMS=ITEMS+['''## The %d unwind rows

They have no code of their own: each includes the source of its parent and compiles again with it. One comment line changes in each: the first line names the parent by its present name, or, where it did so already, a sentence says which object the code destroys or frees.

%s'''%(_n,_t),'''## Where the old name stays

After this kit no landed row, test, header or oracle line has an old name of the bank's class, except these:

@@OLDNAMES@@
- **Naming lines and earlier notes:** the lines `Naming (kit C_BANK_CLASS_1 ...): the self was ...` in the rows, one comment in libpk/CStreamSoundBank.h, and the notes of earlier dates in the journals.
- **File names.** A row's file keeps its name when the class changes, as in every naming kit.

The script class NScript::CQ_HobbeCaveScript::CHobbeTorrent and NUISystem::CChangingStateComponent are real classes; their rows are untouched. The descriptive lines of 0x00C09B10, 0x00C09B20 and 0x00C0E580, rows outside the kit, named the old class in their notes; the kit replaces the notes, not the names.''']
NAMETEXT='''The slot names of 0x012B25A8 are those of LHA::CBank, and CSoundSystem::LoadBank is that of LHA::CSystem (class records of Ego_r.pdb and FableWin.pdb). All other names are descriptive, since libpk has no PDB record and no RTTI; rebuild/oracles/descriptive_names.tsv has a line for each. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''libpk/CStreamSoundBank.h has the class now (`FABLE_RETAIL_BANK_CLASS`; `FABLE_RETAIL_BANK_LOAD_LOG` gives the load log and the request alone). These changes act without a switch, because the class has one name in all of them; the including rows are measured below:

- libpk/CCustomDriver.h, CDriverGroup.h, CBankProcessor.h, CSoundSystemVisitors.h, PKCCustomDrivers.h: CScriptHost becomes CStreamSoundBank.
- libpk/CSoundSystemOwner.h: the list of banks is `CSoundSystemList m_banks` (was `CVtable_012b1c98 Tree`), the dispatcher `CItemDispatcher m_items`; DeleteBank and DeleteAllBanks are declared.
- libpk/PKCBinaryDataWriterStream.h: the interface of the writer is `PKSerialiseCWriter` (was `CRequest_00c09110`).
- libpk/CItem.h: CItemDispatcher declares Lock and Unlock. libpk/CSoundAtmos.h: the accessor of the bank needs no cast.
- engine/CString.h: the one declaration of 0x00C0DF20 named above.

Off by default: `FABLE_RETAIL_CAUDIOFORMAT_CTOR` (libpk/CAudioFormat.h), `FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK` (libpk/CSoundEventManager.h), `FABLE_RETAIL_SAMPLE_CLASSES` (libpk/CCustomDriver.h) and `FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS` (engine/PKSerialiseCParser.h: the two constructors, and the writer by its class).

libpk/CScriptHost.h has no user after this kit and C_BANK_CLASS_2. The file stays as it is; A decides whether it goes.'''
FLAGTEXT='''Four are thin rows and take the flags of their files. 0x00C0FFA0 stands in slot 6 of 0x012B25A8 and 0x00C0E590 in slot 6 of 0x012B221C, which the file of 0x00C0ECE0 stores; 0x00C0E580 is the destructor of LHA::CBank, which that file defines. 0x00C1E230 stands in slot 0 of 0x012B33C0, which the file of 0x00C1E110 stores. 0x00C0F4B0, the deleting destructor of the visitor CFindDriverByIndex, calls the implicit destructor 0x00C0F000 in Fable.exe; VC7.1 writes that call only with /EHsc and expands the destructor without it. The same holds for 0x00C1D8B0, ~CStreamedSample: 0x00C1DD30 calls it, and without /EHsc the copy of the deleting destructor in its file had it expanded.

**The bank's file.** The file of 0x00C0ECE0 defines three functions in the order of Fable.exe: `LHA::CBank::~CBank` 0x00C0E580, `~CStreamSoundBank` 0x00C0ECE0 and the constructor 0x00C0EDF0. ~CBank is expanded in 0x00C0ECE0 (the store of 0x012B221C at 0x00C0EDDC) and in its deleting destructor 0x00C0E590; the table 0x012B221C is stored nowhere else but at 0x00C0E572, 0x00C0E580, 0x00C0E598 and 0x00C0EDDC. So it is an ordinary function of the same source file and stays strong. The rows 0x00C0E580, 0x00C0E590 and 0x00C0EDF0 are thin rows of that file.'''
CALLERS='''@@OPENC@@'''
OUTTEXT='''@@OUTTAB@@'''
OPEN='''- C_BANK_CLASS_2 follows: rows of the same family whose names do not change; it moves them to libpk/CStreamSoundBank.h.
- The names of the functions in the slots of 0x012B1C98 (CSoundSystemList) come with C_SYSTEM_LIST_1, which lands directly after this kit.
- 0x00C098E0, the constructor of PKCAutoDelete<CStreamSoundBank> (11 bytes), has no row; nothing in Fable.exe refers to it.
- The file manager at +0x5C of the sound system is still declared as `CProcessor_00c09110*`; it is a PKCFileManager (0x00C08D40 and 0x00C09110 cast it, as 0x00C08D40 did at HEAD). That goes with the kit of the sound system's start-up, together with its two derived classes.'''
SUBJECT='the sound bank is one class, CStreamSoundBank, and the sound system writes whole class tables'
BODY='The class with table 0x012B25A8 had ten names in the tree. It is CStreamSoundBank now, and the functions that work with it have one name each. The constructors and destructors of the bank, its samples and the sound system stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive or those of the interfaces LHA::CBank and LHA::CSystem.'
