import os
D = os.path.dirname(os.path.abspath(__file__))
KIT = 'LF2_GAMEMAP_1'
DEFINERS = []
ROWS = []
HEADERS = [('rebuild/src/compiled/00/a3/CGameMapInterface_GetFlagsAt_00a3f900.cpp', D + '/a3f900.cpp')]
OWNERS = [('00a3f900', '?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z')]
TABLE_CHANGES = []
DESCRIPTIVE = [('replace', '00a3f900', '?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z', 'one-source:fablewin-tpi-base-override',
                'was:?GetFlagsAt@CGameMapInterface@@UAEJMM@Z slot 1 of CGameMapInterface (RTTI, vtable 0x0129D288) overrides LHA::CGameMap::GetAtmosphereIndexAt(float, float) returning unsigned int (FableWin TPI class LHA::CGameMap: two pure slots GetHeightAt / GetAtmosphereIndexAt; engine/LHA_CGameMap.h, engine/CSoundManagerLH.h); the override takes the base name; no function-name set lists the CGameMapInterface override itself (LF2_GAMEMAP_1)')]
EXPECTED_MOVES = []
README = open(D + '/README.md').read()
