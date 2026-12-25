"""readme_pkl.py: README of C_PKLISTS_1 (k/C_PKLISTS_1.README.md); @@X@@ are filled after the checks"""
import os,re,glob,struct
L=os.environ['L']; K='C_PKLISTS_1'; D=L+'/v12/pkl/'; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]
rd=lambda a:[struct.unpack_from('<I',b,ro+a-va-0x400000)[0] for vs,va,rs,ro in S if va+0x400000<=a<va+0x400000+rs][0]
A=open(L+'/v12/%s.lst'%K).read().split(); X=lambda a:'0x'+a.upper(); src={a:open(D+'src/%s.cpp'%a,encoding='latin-1').read() for a in A}
HD=[l.rstrip('\n').split('\t') for l in open(L+f'/k/{K}/HAND.tsv')][1:]; own={q[0]:(q[1],q[2]) for q in HD if q[0]==q[3]}
P2=set(open(L+'/v12/pk2/all.lst').read().split())
OW=os.environ['KITS']+'/%s/OWNERS.tsv'%K; O=set(l.split('\t')[0] for l in open(OW).read().split('\n')[1:] if l.strip()) if os.path.exists(OW) else set(A); J=sorted(O-set(A))
T=sorted((int(t,16),n[4:].split('@@')[0]) for n,t in (l.rstrip('\n').split('\t')[:2] for l in open(L+'/v12/pk2/tabs.tsv')) if t.startswith('012b') and n.startswith('??_7') and '?$' not in n and 'CTypedListBase' not in n)
T=sorted(set(T)); rows=[]; seen=set()
for t,c in T:
    s=[]
    for i in range(18):
        v=rd(t+4*i)
        if not 0x401000<=v<0x1227000: break
        s.append('%08x'%v)
    seen|=set(s); rows.append('| %s | 0x%08X | %s |'%(c,t,' '.join('%d:%s%s'%(i,X(a),'*' if a in P2 else '' if a in A else '-') for i,a in enumerate(s))))
rest=[a for a in A if a not in seen]
print('not in a table:',rest)
out='''# C_PKLISTS_1: the functions in the slots of the audio library's list tables get their names

Account C link-first kit, @@NALL@@ rows. %(NROWS)s are edited.%(JOIN)s It lands before C_PKTABLES_2: that kit writes the %(NT)s class tables whole, and this one names the functions that stand in them. No row of this kit writes one of these tables.

## Why

The audio library (libpk) has a family of typed lists: a list class with its key type derives from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, which derive from `PKCTRList`. A keyed or multi-keyed list table has 18 slots, an unkeyed one 17: it has no `FindByKey`. At HEAD the functions in the slots have stand-in names, each invented for its own address, so a class table written by the compiler could not match them. With the names of this kit every slot has the function that the compiler names there.

## Where each function stands

`slot:function`. A star marks a function that C_PKTABLES_2 lands (the deleting destructor, slot 4). A minus marks one that neither kit edits; it has its name at HEAD.

| List class | Table | Slots |
|---|---|---|
%(TAB)s

%(REST)s

## Names

@@NNEW@@ functions get a new name. libpk has no PDB record and no RTTI, so all of them are descriptive, and rebuild/oracles/descriptive_names.tsv has a line for each with its table and slot.

- `PKCTRList` is the only class name with a direct source: the string `d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h` in Fable.exe (0x012B1D14).
- `PKCTRKeyedList`, `PKCTRMultiKeyedList` and `PKCTRUnkeyedList` are descriptive names in the style of it. The three kinds differ in Fable.exe in the comparison functions of slots 0 to 3. A keyed list has one item per key. A multi-keyed list may hold several items with one key: IsEqual compares the addresses, and items with equal keys are ordered by address. An unkeyed list compares addresses, its two key comparators report an error, and it has no FindByKey slot.
- The first argument is the class of the item, the second the type of the key, the third the function that reads the key from the item. Each was read from the instructions: the offset and width that the comparison functions read (slots 0 to 3), and the callers that fill the list.
- The function names follow the slot order of libpk/PKCTRList.h, which is landed.
- No address has two names, and no name stands on two addresses.

Descriptive names, all of this kit:

%(NAMES)s

## Headers

New: libpk/CSoundEventLists.h, libpk/CIndexNodeLists.h, libpk/CBankRecordLists.h (the list classes with their items).

New: libpk/CSoundControl.h, the interface with twelve functions that an event, a group of events and an emitter share. No name in it comes from a PDB or from the GameCODA SDK. The number and the order of the functions are read from three class tables of Fable.exe: 0x012B3674 (CSoundEvent), 0x012B40A4 (CSoundEventGroup) and 0x012B5370 (CSoundEmitter), twelve slots each. The function names are the ones that the landed rows of CSoundEvent and CSoundEventGroup already have, and those are descriptive. The class name CSoundControl is descriptive too. It is the item type of the list CSoundControlList (table 0x012B3F10), so it also stands in the template names of that list's functions. Fable.exe has no table of the class, so it is marked novtable.

Changed, each by a switch that is off by default: @@HDRS@@

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Callers

OPEN_CALLERS.tsv names four landed callers of 0x00C25C60 (`CSampleRef::GetSample`): 0x00C20880, 0x00C20950, 0x00C20B00 and 0x00C21780. They bind other names, which stood there at HEAD and which this kit does not retire. No other landed row calls one of the renamed functions by name; the lists reach them through the tables.

## Thin rows

The two operators of CSampleRef and `GetSample` are one unit now. Both operators call `GetSample` out of line and keep a register across the call, so the compiler had its body in view; the three stand side by side in Fable.exe. The library has no PDB, so the shared file is our reading. At HEAD each operator had a copy of the function under another name; under the right name that would be a second strong definition.

%(THIN)s

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@ Of these 0x00C23370 0x00C23420 (IsKeyEqual and IsKeyLess of PKCTRUnkeyedList, one pair per item class) have an unwind row of their own (0x01212EA0, 0x01212EC0), and the check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they stand there and on the list of account A. Proof: each of them loads the address of the file name d:/dev/audio/ver_fable_1.5_b/libpk/PKCTRList.h (with backslashes, 0x012B1D14) for its own error text in Fable.exe (0x00C23391: mov edx, 0x12B1D14), so its body stood in that header.
- **Tests.** @@TESTS@@
- **Rows that include the headers or a changed source (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Landing

- Queue subject: land: names for the functions in the audio library's list tables, @@NALL@@ rows
- Body: @@NALL@@ rows, %(NROWS)s of them edited. The functions in the slots of %(NT)s list tables of the audio library get descriptive names from one family of list templates, from three new shared headers. C_PKTABLES_2 then writes the tables.
'''
thin=[(a,re.search(r'_([0-9a-f]{8})\.cpp"',src[a])[1]) for a in A if re.search(r'#include "\.\./src/compiled/',src[a])]
F=dict(NROWS=len(A),JOIN=(' The other %d are unwind rows that include an edited file (%s); only their first comment line changes, it names the parent function by its new name.'%(len(J),', '.join(X(a) for a in J)) if J else ''),NT=len(T),TAB='\n'.join(rows),
 REST='Rows of the kit that stand in none of these tables:\n\n- 0x00C25C60, 0x00C25CE0 and 0x00C25D50: `GetSample` and the two comparison operators of CSampleRef. The operators are called from the comparison functions 0x00C24760, 0x00C247A0 (`==`) and 0x00C24780, 0x00C247C0 (`<`) of a list table.\n- 0x00C3B0B0: `GetKey` of SSampleIndexNode. Its file also holds the four comparison functions 0x00C3B4D0, 0x00C3B500, 0x00C3B520 and 0x00C3B540, which are thin rows of it.\n- 0x00C24990, 0x00C249A0 and 0x00C249C0: destructor and slots 0 and 1 of the adapter table 0x012B3BA0, which `ForEach` 0x00C24940 stores. The item type of the adapter is that of the list, CCodaPlayback; at HEAD all four had the stand-in type CSoundEventEntry. This is the one class table that a row of the kit writes; it has two slots before and after, and both agree with Fable.exe.',
 NAMES='\n'.join('- %s `%s`'%(X(a),re.sub(r'^// (.*?) -- .*',r'\1',src[a].split('\n')[0])) for a in A if a in own and own[a][0]!=own[a][1]),
 THIN='\n'.join('- %s of %s'%(', '.join(X(a) for a,q in thin if q==p),X(p)) for p in sorted(set(q for a,q in thin))) or 'None.')
t=out%F; t=t.replace('@@NNEW@@',str(sum(own[a][0]!=own[a][1] for a in own if a in A)))
if J: t=t.replace('@@NALL@@',str(len(A)+len(J)))
open(L+f'/k/{K}.README.md','w').write(t); print(len(t),len(A),len(J),len(T),sorted(set(re.findall('@@[A-Z0-9]+@@',t))))
