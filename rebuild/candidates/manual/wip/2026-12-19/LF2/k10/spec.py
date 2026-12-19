import os
D = os.path.dirname(os.path.abspath(__file__))
KIT = 'LF2_SYSMGR_1'
DEFINERS = []
ROWS = []
HEADERS = [('rebuild/include/engine/CInputManager.h', D + '/hdr_im.h'),
           ('rebuild/src/compiled/00/9a/CSystemManager_SetHasInputFocus_009a5a30.cpp', D + '/a5a30.cpp'),
           ('rebuild/tests/00/9a/CSystemManager_SetHasInputFocus_009a5a30_test.cpp', D + '/t_a5a30.cpp'),
           ('rebuild/src/compiled/00/9f/CInputManager_SetHasInputFocus_009f4e20.cpp', D + '/f4e20b.cpp'),
           ('rebuild/tests/00/9f/CInputManager_SetHasInputFocus_009f4e20_test.cpp', D + '/t_f4e20.cpp'),
           ('rebuild/src/compiled/00/a5/CInkeyBuffer_AddChar_00a5fa70.cpp', D + '/fa70.cpp')]
OWNERS = [('009a5a30', '?SetHasInputFocus@CSystemManager@@AAEX_N@Z'), ('009f4e20', '?SetHasInputFocus@CInputManager@@QAEX_N@Z'),
          ('00a5fa70', '?AddChar@CInkeyBuffer@@QAEXG_N@Z')]
TABLE_CHANGES = [('delete', '?NotifyFocus@FocusSink@@QAEX_N@Z', '009f4e20', '009a5a30', KIT + ': invented focus-sink member of the old 0x009A5A30 model; the ported row calls the PDB ?SetHasInputFocus@CInputManager@@QAEX_N@Z, the respelt self of 0x009F4E20')]
DESCRIPTIVE = [('add', '00a5fa70', '?AddChar@CInkeyBuffer@@QAEXG_N@Z', 'best-evidence:pdb-name-wchar-mangling', 'PDB name (Ego_r + FableWin ?AddChar@CInkeyBuffer@@QAEX_W_N@Z) in VC7.1 default wchar_t mangling: the PDB spells the wchar_t parameter `_W` (native wchar_t, /Zc:wchar_t), the lane builds `unsigned short` `G`; the name is proven, the exact PDB spelling waits on the wchar_t flag family ruling (as 0x00540320)')]
EXPECTED_MOVES = []
README = open(D + '/README.md').read()
