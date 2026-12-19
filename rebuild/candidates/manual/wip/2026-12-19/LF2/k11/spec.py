import os
D = os.path.dirname(os.path.abspath(__file__))
KIT = 'LF2_WLCTOR_1'
DEFINERS = []
ROWS = []
HEADERS = [('rebuild/include/engine/CCreatureAction_BuildUpWillLightningSpell.h', D + '/hdr.h'),
           ('rebuild/src/compiled/00/8b/CCreatureActionBuildUpWillLightningSpell_CCreatureActionBuildUpWillLightningSpell_008bcb80.cpp', D + '/bcb80b.cpp'),
           ('rebuild/src/compiled/00/7a/CTCWillLightning_FrameUpdate_007a2640.cpp', D + '/a2640.cpp')]
OWNERS = [('008bcb80', '??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z'),
          ('007a2640', '?FrameUpdate@CTCWillLightning@@UAEXXZ')]
TABLE_CHANGES = []
DESCRIPTIVE = []
EXPECTED_MOVES = []
README = open(D + '/README.md').read()
