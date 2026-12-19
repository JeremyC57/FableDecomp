import os
D = os.path.dirname(os.path.abspath(__file__))
KIT = 'LF2_WEATHERMASK_1'
DEFINERS = []
ROWS = []
HEADERS = [('rebuild/include/engine/CWeatherMask.h', D + '/hdr_wm.h'),
           ('rebuild/include/engine/CEngineWeatherRenderer.h', D + '/hdr_ewr.h'),
           ('rebuild/src/compiled/00/b5/CEngineWeatherRenderer_AddWeatherMask_00b50c80.cpp', D + '/b50c80b.cpp'),
           ('rebuild/src/compiled/00/bb/CEnginePrimitiveManagerWeatherMask_RenderSubPrimitive_00bb6b50.cpp', D + '/bb6b50b.cpp')]
OWNERS = [('00b50c80', '?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z'),
          ('00bb6b50', '?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z')]
TABLE_CHANGES = []
DESCRIPTIVE = []
EXPECTED_MOVES = []
README = open(D + '/README.md').read()
