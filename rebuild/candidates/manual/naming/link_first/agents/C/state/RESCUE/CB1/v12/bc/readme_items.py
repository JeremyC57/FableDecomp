import os
TITLE='the sound bank is one class, CStreamSoundBank, and the rows that build it and the sound system write whole class tables'
TN={}
WHY='''The class with table 0x012B25A8 (0xA4 bytes) had these names in the tree: CScriptHost, CScriptHost_00c0e600, CUnprovenPKObject_00c099f0, CVtable_012b25a8, CCombatAbilityStrafeDef, CMemoryArena, CHobbeTorrent, CHTE_Executioner, CCollection and CFactory. Functions that work with it called each other under names that no row defines.

The constructor and the destructor of the bank, 0x00C0EDF0 and 0x00C0ECE0, wrote tables with one slot in place of seven (0x012B25A8, 0x012B221C), and the sound system's constructor and destructor, 0x00C094A0 and 0x00C09380, wrote 0x012B1E24 with one slot in place of 15 and 0x012B1C98 with one in place of 17. The functions in the slots of 0x012B1C98, the list of the banks, had names of other classes.

The kit has two parts, each with its list of rows in a file: PART_RENAME.tsv has the rows that the one name of the bank's class changes, PART_LIST.tsv the rows of the list of the banks. The classes stand in shared headers now, so VC7.1 writes the tables itself.'''
ITEMS=['''# Part 1: the class of the bank and the names that follow (PART_RENAME.tsv)

## The class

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
- **The load chain.** 0x00C16CE0 was RunProcessor in its row and RunBankProcessor in its callers; 0x00C174A0 was LoadBankFile in its row and LoadBankByFormat in 0x00C17640. Each has the callers' name now. The text of the chain stood in six rows, and each defined OpenBankFile 0x00C17640 as a strong function. It stands in the row of 0x00C17640 alone now; 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400 and 0x00C174A0 are thin rows of it. The five are file-local, each is called only from inside the chain, and VC7.1 gives them private calling conventions, so they need one file. All five are `static` in the text, as they were in their own rows at HEAD (0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0); OpenBankFile has external linkage and stays strong. The three unwind rows 0x01211E57, 0x01211E62 and 0x01211E6D still had the parent's older name LoadLookupTableBank; they follow the parent.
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

When a bank file does not open, 0x00C174A0 appends the wide path with the operator for pointers: the message shows an address, not the name. 0x00C100F0, called when a load is done, turns the first list of the dispatcher into an array and then the same list into a tree again; its counterpart 0x00C10100 handles both lists. The rows say so.''','''## One home of this part on the MAY list

The home 0x00C0F000 goes from strong to pick-any (HOME_CHANGE.tsv). It is ~CFindDriverByIndex, the destructor of the visitor that GetDriver 0x00C0EA70 sends over the drivers. Read by A and C in Fable.exe: 0x00C0EA70 builds the visitor (table 0x012B2240) on its stack, sets state 0, calls slot 10 and returns at 0x00C0EAC3 without a call of the destructor, while its unwind code 0x01211070 jumps to 0x00C0F000; the other reference is the call at 0x00C0F4B3 in the deleting destructor 0x00C0F4B0; no data word names it. So the destructor is inline: at the end of 0x00C0EA70 its only store goes into a dead object and is dropped. This is the dead table store that inline_places.py names as the exception to MISSING. The copy in the object of 0x00C0EA70 equals the home.

**Why its seven bytes name 0x012B2238 and not 0x012B2240:** 0x012B2238 is the table of the base class CDriverVisitor (slot 0 pure, slot 1 its deleting destructor 0x00C0F010). The base's destructor is expanded in the derived one, whose own store before it is dropped. 0x00C0F000 is not the base's destructor.''']

import re
def _unw():
    """the unwind rows by part of the kit: parent, row, and the one line that changes (HEAD's words and the kit's), read from the kit's patch of these rows"""
    L=os.environ['L']; B=L+'/v12/bc/'; lst=set(open(B+'part_list.lst').read().split()); T={1:[],2:[]}
    x=lambda a:'0x'+a.upper(); s=open(L+'/k/C_BANK_CLASS_1/unw.patch',encoding='latin-1').read(); R={1:open(B+'part_rename.lst').read().split(),2:open(B+'part_list.lst').read().split()}
    for d in [q for q in re.split(r'(?m)^(?=diff --git )',s) if q.startswith('diff')]:
        a=re.search(r'_([0-9a-f]{8})\.cpp',d)[1]; m,p=[[l[1:].lstrip('/ ') for l in d.split('\n') if l[:1]==c and l[:3]!=c*3] for c in '-+']
        assert len(m)==len(p)==1,a
        par=re.search(r'\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp',d) or re.search(r'parent @ 0x([0-9A-F]{8})',d); par=par[1].lower() if par else PAR[a]
        c=lambda w:'`'+(re.sub(r'^.* of (.*) \(parent @.*',r'\1',w) if '(parent @' in w else w).replace('|','\\|').replace('@@','@ @')+'`'
        k=2 if par in lst else 1; R[k].append(a); T[k].append((par,a,'(no sentence)',p[0][len(m[0]):].strip()) if p[0].startswith(m[0]) else (par,a,c(m[0]),c(p[0])))
    for k,f in ((1,'PART_RENAME.tsv'),(2,'PART_LIST.tsv')): open(L+'/k/C_BANK_CLASS_1/kitfiles/'+f,'w').write('address\n'+''.join(a+'\n' for a in sorted(R[k])))
    h='| Parent | Unwind row | At HEAD | Now |\n|---|---|---|---|\n'
    return {k:(len(T[k]),h+'\n'.join('| %s | %s | %s | %s |'%(x(a),x(b),c,d) for a,b,c,d in sorted(T[k]))) for k in T}
import glob
_H=glob.glob(os.environ['L']+'/v12/kt/head_*')[0]
PAR={}
for a in open(os.environ['L']+'/k/C_BANK_CLASS_1/model.tsv').read().split():
    if re.match('0[0-9a-f]{7}$',a):
        q=re.findall(r'#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"',open(glob.glob(_H+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin-1').read())
        if q: PAR[a]=q[-1]
_U=_unw()
ITEMS=ITEMS+['''## The %d unwind rows of the rename part

They have no code of their own: each includes the source of its parent and compiles again with it. One comment line changes in each. The table gives the words of that line that change.

%s'''%_U[1],'''# Part 2: the list of the banks (PART_LIST.tsv)

This part was a kit of its own, C_SYSTEM_LIST_1. Its destructors 0x00C0A160 and 0x00C09DB0 are called by the unwind code of the sound system's constructor and destructor, which the rename part changes; in one kit each of the two addresses keeps one name.

| Table | Class | Name before |
|---|---|---|
| 0x012B1C98 | CSoundSystemList, member +0x04 of CSoundSystem | CVtable_012b1c98 |
| 0x012B1DE0 | PKCTRUnkeyedList<CStreamSoundBank> | CVtable_012b1de0 |
| 0x012B1C00 | PKCTRList<CStreamSoundBank> | CVtable_012b1c00, PKCTRList<CUnprovenListItem_012b1c00> |

The 21 rows are the functions in the slots of the three tables, and the constructor and the destructors of the list. At HEAD they were functions of CTCCreatureNavigation and CLandscapeBackgroundPatch, of the shared stand-in `T`, or had generated names. No caller could reach them by the name of the list.

The bank's constructor 0x00C0EDF0 adds itself to the list, its destructor 0x00C0ECE0 takes itself out, and DeleteAllBanks 0x00C08A00 deletes the first one until the list is empty. The list has no key: IsEqual and IsLess compare the addresses, and IsKeyEqual and IsKeyLess only report that a key object in a list cannot be resolved, with PKCTRList.h and the lines 39 and 44 as their place. The lists of the atmospheres (C_EVENT_LISTS_1) use the same class templates.

**Two homes on the MAY list.** Both are inline functions of libpk/CSoundSystemOwner.h and go from strong to pick-any (HOME_CHANGE.tsv):

| Home | Function | Expanded in Fable.exe | What refers to the home |
|---|---|---|---|
| 0x00C0A660 | `CSoundSystemList::CSoundSystemList` | 0x00C094C1 to 0x00C094E6, in the constructor 0x00C094A0 | nothing |
| 0x00C0A160 | `CSoundSystemList::~CSoundSystemList` | 0x00C09467 to 0x00C09485, in the destructor 0x00C09380 | the call at 0x00C0A473 (deleting destructor 0x00C0A470) and the jumps at 0x01210B8C and 0x01210BC4 (unwind code) |

**Two template members on the MAY list.** 0x00C0A250 and 0x00C0A300, `PKCTRUnkeyedList<CStreamSoundBank>::IsKeyEqual` and `IsKeyLess`, go from strong to pick-any as members of a class template. They have an EH frame, so each is the parent of an unwind row (0x01210D00, 0x01210D20), and HOME_CHANGE.tsv has a line for each. Both load the text 0x012B1D14 (...\\libpk\\PKCTRList.h), at 0x00C0A271 and 0x00C0A321; nothing calls them, and the only references are slots 2 and 3 of 0x012B1C98 and 0x012B1DE0.

**0x00C09DB0 does not stay strong.** `PKCTRUnkeyedList<CStreamSoundBank>::~PKCTRUnkeyedList` is a member of a class template, and VC7.1 always writes those pick-any. At HEAD the row was an ordinary destructor of the stand-in class `T`, hence strong. It has no EH frame and is the parent of no unwind row, so it needs no line in HOME_CHANGE.tsv.

**One file.** 0x00C0A660 holds the constructor, the destructors 0x00C0A160 and 0x00C09DB0 and the deleting destructors 0x00C0A470 and 0x00C0A530; the last four rows are thin rows of it. 0x00C0A470, 0x00C0A530 and 0x00C09DB0 take its flags: without /EHsc the two deleting destructors have the destructor expanded, with it they call it, as in Fable.exe.

**Tests.** At HEAD the tests of these rows printed a line or ran a copy of the code. Now they run the row's own code; the pass text of each is the one of HEAD.

0x00C09E20 and 0x00C0A510, the constructors of the two lower classes, have no row.

The %d unwind rows of this part change one line each as well:

%s'''%_U[2],'''# For both parts

## Where the old name stays

After this kit no landed row, test, header or oracle line has an old name of the bank's class, except these:

@@OLDNAMES@@
- **Naming lines and earlier notes:** the lines `Naming (kit C_BANK_CLASS_1 ...): the self was ...` in the rows, one comment in libpk/CStreamSoundBank.h, and the notes of earlier dates in the journals.
- **File names.** A row's file keeps its name when the class changes, as in every naming kit.

The script class NScript::CQ_HobbeCaveScript::CHobbeTorrent and NUISystem::CChangingStateComponent are real classes; their rows are untouched. The descriptive lines of 0x00C09B10, 0x00C09B20 and 0x00C0E580 named the old class in their notes; the kit replaces the notes, not the names.

**The visitor of 0x00C088C0.** 0x00C09B10 and 0x00C09B20, the destructor and the deleting destructor of `CPurgeOwnersVisitor`, keep their names. Their files write the class table 0x012B1B70, whose slot 0 (Visit, 0x00C088C0) has the bank as its parameter, so they set FABLE_RETAIL_BANK_CLASS and name the one class there.''']
NAMETEXT='''The slot names of 0x012B25A8 are those of LHA::CBank, and CSoundSystem::LoadBank is that of LHA::CSystem (class records of Ego_r.pdb and FableWin.pdb). All other names are descriptive, since libpk has no PDB record and no RTTI; rebuild/oracles/descriptive_names.tsv has a line for each. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''libpk/CStreamSoundBank.h has the class now (`FABLE_RETAIL_BANK_CLASS`; `FABLE_RETAIL_BANK_LOAD_LOG` gives the load log and the request alone). 

**The old name in the headers.** libpk/CCustomDriver.h, CDriverGroup.h, CSoundSystemVisitors.h, PKCCustomDrivers.h and CBankProcessor.h still say `CScriptHost`. With FABLE_RETAIL_BANK_CLASS, off by default, the word is a typedef of `CStreamSoundBank` in the first four, and libpk/CBankProcessor.h includes libpk/CStreamSoundBank.h with the same typedef in place of libpk/CScriptHost.h. So the compiled names have one class, and no row outside the kit reads another text. libpk/CScriptHost.h, the sixth header, holds the class with the old name, and libpk/CLoadLog.h names it in a comment. C_BANK_CLASS_2 lands directly after this kit. It writes the one name into the headers, takes the typedef and the switch out and removes libpk/CScriptHost.h; it changes no name and no byte. Account A agreed to this (log, 2026-12-26 14:15 UTC).

A file that sets the switch must not reach libpk/CScriptHost.h: a declaration of the old class after the typedef stops VC7.1 with an internal error. I followed the includes of all changed sources and tests with their switches: none that sets it reaches the header. Four that do not set it still do, through libpk/CBankProcessor.h, as at HEAD: 0x00C17260, 0x00C17820 with its test, and 0x00C196A0. No symbol of their objects has the old name.

**No symbol has the old name after the kit.** 1,003 landed rows outside the kit read the word in their source or in a header. All were compiled with their flags, and every symbol of each object was searched. Two referred to it, 0x00C09B10 and 0x00C09B20, through slot 0 of the class table of `CPurgeOwnersVisitor`; both are rows of the kit now. The lines of self_symbols.tsv, reloc_bindings.tsv, descriptive_names.tsv and data_vas.tsv with the old name all belong to rows of the kit, but for one: the descriptive line of 0x00C308A0 names the file libpk/CScriptHost.h, not a symbol, and changes with C_BANK_CLASS_2.

**Changed without a switch:** libpk/CSoundSystemOwner.h. The list of banks is `CSoundSystemList m_banks` (was `CVtable_012b1c98 Tree`), the dispatcher `CItemDispatcher m_items`, and DeleteBank and DeleteAllBanks are declared. 43 rows are in the kit only because the text of this header changes for them; their own code is the same: 0x00C089F0 0x00C08B70 0x00C08C50 0x00C09270 0x00C092D0 0x00C0A550 0x00C0A560 0x00C0A570 0x00C0A580 0x00C0A590 0x00C0A5A0 0x00C0A5B0 0x00C15C70 0x00C1C110 0x00C34410 and the unwind rows 0x01210A77 0x01210A7F 0x01210B5A 0x01210B6C 0x01211C18 0x01212460; and, as rows of the kits C_PKTABLES_7, C_EVENT_LISTS_1 and C_ATMOS_1, which land before this one, 0x00C088D0 0x00C08B80 0x00C09AD0 0x00C0AB60 0x00C0AF20 0x00C0B380 0x00C11180 0x00C111C0 0x00C14C30 0x00C15A70 0x00C15C00 0x00C16050 0x00C2CAD0 with the unwind rows 0x01210A00 0x01210A5A 0x01210A62 0x01210E3E 0x01210F03 0x01211C06 0x01211C72 0x01211C7A 0x012139B7.

Three more rows of C_PKTABLES_7 read libpk/PKCBinaryDataWriterStream.h, where the interface of the write stream takes its one name `PKSerialiseCWriter`: 0x00C088B0, 0x00C08D20 and 0x00C09AE0. The objects of 0x00C08D20, 0x00C09AD0 and 0x00C09AE0 hold the class table 0x012B1AA0 of that interface, so the name of the table changes in them; their code does not.

libpk/PKCBinaryDataWriterStream.h names the interface of the writer `PKSerialiseCWriter` (was `CRequest_00c09110`). Only rows of the kit include it.

By small switches that are off by default: libpk/CItem.h declares Lock and Unlock of `CItemDispatcher` (FABLE_RETAIL_CITEMDISPATCHER_LOCK), engine/CString.h the one declaration of 0x00C0DF20 named above (FABLE_RETAIL_CSTRING_APPEND_POINTER), and libpk/CSoundSystemVisitors.h the driver visitors (FABLE_RETAIL_CDRIVERVISITOR_CLASSES).

Off by default, and set by 0x00C17640 alone: `FABLE_RETAIL_LIBPK_WORD_MEMBERS`. Under it libpk/PKCCriticalSection.h holds a CRITICAL_SECTION (engine/Win32Types.h) in place of 0x18 bytes, and the first 0x48 bytes of the reader in libpk/PKCBufferedReader.h are words, with the two known members by name. As byte arrays they gave our 0x00C16F00 a security cookie under /GS, which Fable.exe does not have. That shows only that no byte array stands there; the unnamed members of the reader are unknown.

Off by default: `FABLE_RETAIL_CAUDIOFORMAT_CTOR` (libpk/CAudioFormat.h), `FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK` (libpk/CSoundEventManager.h), `FABLE_RETAIL_SAMPLE_CLASSES` (libpk/CCustomDriver.h) and `FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS` (engine/PKSerialiseCParser.h: the two constructors, and the writer by its class).

Headers that another kit of account C changes too, with the order: engine/PKSerialiseCParser.h (after C_BANKREC_1), libpk/CBankProcessor.h (after C_BANKREC_1), libpk/CItem.h (after C_PKTABLES_5), libpk/CDriverGroup.h (after C_PKLISTS_3), libpk/CSoundEventManager.h (after C_PKTABLES_4, C_PKTABLES_7), libpk/CSoundSystemOwner.h (after C_PKTABLES_7, C_EVENT_LISTS_1, C_ATMOS_1), engine/CString.h (after C_PKTABLES_7), libpk/CSoundAtmos.h (after C_EVENT_LISTS_1), libpk/CAudioFormat.h (after C_DRIVERTAB_1), libpk/PKCBinaryDataWriterStream.h (after C_PKTABLES_7).

**Two tables of interface classes get a name.** The constructors of the kit hold the tables of two base classes that no row bound: `LHA::CCustomDrivers` 0x012B2AA8 (two pure slots, stored at 0x00C16612 by its constructor 0x00C16610, which has no row; in the object of 0x00C165A0 and its unwind row 0x01211CE4) and `LHA::CDriver` 0x012B33DC (five pure slots, stored at 0x00C1E252 by its constructor 0x00C1E250, which has no row; in the object of 0x00C1E5A0). TABLE_CHANGES.tsv binds both, and VT_ACCEPT.tsv has the record for the three rows: no landed row binds the address, there is no type descriptor, and every slot was read and is equal.

**0x00C0F010** (the deleting destructor of `CDriverVisitor`) makes the compiler write the table by a helper that calls the destructor. A first form with a derived class of its own would have left the table of that class in the object, which Fable.exe does not have.

**The load log.** libpk/CStreamSoundBank.h takes `CLoadLog` from libpk/CLoadLog.h, the landed header where the list is a member of the log. libpk/CScriptHost.h defines a class of the same name with the list as its base, so no file may include both. No file of the kit includes both (read from the includes of every changed source and test, with their switches), and with the switches left out of account no landed row from 0x00C00000 to 0x00C4FFFF or in the unwind block 0x0121xxxx includes both. 0x00C172F0 and 0x00C17640 call the destructor 0x00C30940 as a virtual one at HEAD; here they call `??1CLoadLog@@QAE@XZ`, the name of its own row.

**0x00C196A0.** This row joins because libpk/CSoundSystemOwner.h names the member at +0x3C `m_items` now, and the row reads it. Its code does not change.'''
FLAGTEXT='''**The load chain (ten rows).** 0x00C16CE0, 0x00C16D90, 0x00C16F00 and 0x00C17400 and their unwind rows 0x01211DAC, 0x01211DC1, 0x01211DE8, 0x01211DF3, 0x01211DFE and 0x01211E45 take the flags of the file they include, 0x00C17640: /GS is added. In Fable.exe only 0x00C174A0 and 0x00C17640 have a security cookie; the other four have no local byte array and need none.

**Nine rows with /EHsc.** Six of them belong to the rename part; the other three are named in part 2. Of the six, four are thin rows and take the flags of their files. 0x00C0FFA0 stands in slot 6 of 0x012B25A8 and 0x00C0E590 in slot 6 of 0x012B221C, which the file of 0x00C0ECE0 stores; 0x00C0E580 is the destructor of LHA::CBank, which that file defines. 0x00C1E230 stands in slot 0 of 0x012B33C0, which the file of 0x00C1E110 stores. 0x00C0F4B0, the deleting destructor of the visitor CFindDriverByIndex, calls the implicit destructor 0x00C0F000 in Fable.exe; VC7.1 writes that call only with /EHsc and expands the destructor without it. The same holds for 0x00C1D8B0, ~CStreamedSample: 0x00C1DD30 calls it, and without /EHsc the copy of the deleting destructor in its file had it expanded.

**The bank's file.** The file of 0x00C0ECE0 defines three functions in the order of Fable.exe: `LHA::CBank::~CBank` 0x00C0E580, `~CStreamSoundBank` 0x00C0ECE0 and the constructor 0x00C0EDF0. ~CBank is expanded in 0x00C0ECE0 (the store of 0x012B221C at 0x00C0EDDC) and in its deleting destructor 0x00C0E590; the table 0x012B221C is stored nowhere else but at 0x00C0E572, 0x00C0E580, 0x00C0E598 and 0x00C0EDDC. So it is an ordinary function of the same source file and stays strong. The rows 0x00C0E580, 0x00C0E590 and 0x00C0EDF0 are thin rows of that file.'''
CALLERS='''@@OPENC@@'''
OUTTEXT='''@@OUTTAB@@'''
OPEN='''- C_BANK_CLASS_2 follows directly, with no kit between that uses these headers or the switch. After it the typedef, the switch and libpk/CScriptHost.h are gone and the old name stands nowhere under rebuild/src, include, tests and oracles; it changes no name and no byte.
- 0x00C267E0, a row outside the kit, calls 0x00C0E7E0 and 0x00C0E870 by other names (OPEN_CALLERS.tsv).
- 0x00C098E0, the constructor of PKCAutoDelete<CStreamSoundBank> (11 bytes), has no row; nothing in Fable.exe refers to it.
- The file manager at +0x5C of the sound system is still declared as `CProcessor_00c09110*`; it is a PKCFileManager (0x00C08D40 and 0x00C09110 cast it, as 0x00C08D40 did at HEAD). That goes with the kit of the sound system's start-up, together with its two derived classes.'''
SUBJECT='the sound bank is one class, CStreamSoundBank, and the sound system writes whole class tables'
BODY='The class with table 0x012B25A8 had ten names in the tree. It is CStreamSoundBank now, and the functions that work with it have one name each. The constructors and destructors of the bank, its samples and the sound system stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive or those of the interfaces LHA::CBank and LHA::CSystem.'
