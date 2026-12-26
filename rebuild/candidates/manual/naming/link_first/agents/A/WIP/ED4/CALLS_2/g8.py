"""E4_CALLS_2, part 8: exit destructors of statics: thin rows of their initializer's unit (P4B_EP9 form); 0x01223D20 defines CThreadedFile::Manager"""
import os,sys,glob; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
P='Ego_r.pdb %s and FableWin.pdb have `dynamic atexit destructor for \'%s\'\''
#     row        initializer  static (as shown)                         bytes address     destructor                      name basis
A=[('01229270','0121e000','CTCBase::RegisteredTCs',10,'0x013BA894',P%('tc_base.obj','CTCBase::RegisteredTCs')),
('0122a4d0','01223d20','CThreadedFile::Manager',10,'0x013BC870',P%('lib_threaded_file.obj','CThreadedFile::Manager')),
('0122a6a0','01224010','NBankFileManager::GBankFileManager',10,'',P%('lib_bank_file_manager.obj','GBankFileManager')),
('0122a780','012240a0','GDefStringTable',10,'0x013CA828',P%('lib_definition_string.obj','GDefStringTable')),
('0122aaa0','01224320','CNavigatorExternalInterface::AgentLists',10,'0x013D2834',P%('lib_navigator_base.obj','CNavigatorExternalInterface::AgentLists')),
('0122ae00','01224b60','g_EmptyCString',10,'0x0143BB3C','the function is compiler-generated; the name of the static (libpk) is descriptive, see the initializer row'),
('0122ae10','01224b80','CODA_Buffers',10,'0x0143BC00','the function is compiler-generated; the static is named in the initializer row'),
('0122ae20','01224ba0','CODA',10,'0x0143BB58','the function is compiler-generated; the static is named in the initializer row')]
for a,i,s,n,ad,b in A:
    fresh(a); p=path(a); t,nl=rd(p); old=[x for x in t.split('\n') if x.startswith('// Leaf:')][0][9:].strip(); q=path(i).split('src/compiled/')[1]
    wr(p,"// `dynamic atexit destructor for '%s'' -- destroys the static %s at exit\n// Leaf: _$E2\n// Retail: Fable.exe @ 0x%s, %d bytes: the `_$E2` that the initializer row 0x%s registers with _atexit.\n// Name: %s.\n// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an\n//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (%s).\n#include \"../src/compiled/%s\"\n"%(s,s,a.upper(),n,i.upper(),b,old,q),nl)
fresh('01223d20'); p=path('01223d20'); t,nl=rd(p); i=t.index('class CThreadedFileManager { public:')
wr(p,'''// `dynamic initializer for 'CThreadedFile::Manager'' -- constructs the manager of the threaded files and registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223D20, 22 bytes.
// Name: Ego_r.pdb lib_threaded_file.obj and FableWin.pdb have `dynamic initializer for 'CThreadedFile::Manager''. The static is ?Manager@CThreadedFile@@0VCThreadedFileManager@@A,
//   0x013BC870 (kit E4_CALLS_2; was g_CThreadedFileManager_013bc870). Its exit destructor is the row 0x0122A4D0.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_GETMANAGER
#include "fable_threaded_file.h"
'''+t[i:].split('CThreadedFileManager g_CThreadedFileManager_013bc870;')[0].rstrip()+'\n\nCThreadedFileManager CThreadedFile::Manager;   // 0x013BC870\n',nl)
