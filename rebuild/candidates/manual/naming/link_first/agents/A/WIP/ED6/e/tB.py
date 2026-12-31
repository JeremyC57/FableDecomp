"""tB.py : tests of part 06B that link the row's object (or compile its text) under a name that goes. Writes w/06B/rebuild/tests/.. from HEAD's text."""
import sys,os; sys.path.insert(0,'.')
from base import *
def t(a,*e):
    p='rebuild/tests/'+ent[a]['TestSource']; x=open(W+p,encoding='latin1',newline='').read(); crlf='\r\n' in x; x=x.replace('\r\n','\n')
    for o,n in e: assert x.count(o)>=1,(a,o); x=x.replace(o,n)
    q='w/06B/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(x.replace('\n','\r\n') if crlf else x)
t('004022b0',('fable_u32 g_FableTextureBitDepth_013B7D68;','unsigned long GTextureBitDepth;'),('g_FableTextureBitDepth_013B7D68','GTextureBitDepth'),
  ('fable_u32 g_FableDisplayWidth_013B7D64;','unsigned long GMaxTextureWidth;'),('g_FableDisplayWidth_013B7D64','GMaxTextureWidth'),
  ('fable_u32 g_FableDisplayHeight_013B7D60;','unsigned long GMaxTextureHeight;'),('g_FableDisplayHeight_013B7D60','GMaxTextureHeight'),
  ('FableDisplayPrimitive* g_FableDisplayPrimitive_013B8384;','class CRenderManager; CRenderManager* GPRenderManager;'),('g_FableDisplayPrimitive_013B8384 != &g_displayPrimitive','(void*)GPRenderManager != (void*)&g_displayPrimitive'),
  ('class CGame { public: GFInitialiseState State; };','class CGame { public: GFInitialiseState State; bool Initialise(); };'),
  ('fable_u8 FABLE_FASTCALL GFInitialise_SetupProgressDisplay(\n    GFInitialiseState* state)\n{','bool CGame::Initialise()\n{\n    GFInitialiseState* state = &State;'))
t('00435530',('unsigned char g_RenderThrottleEnabled_013b860c, g_RenderThrottlePaused_013b8629;','bool GRenderOnlyWhenRecordingMovie, GRecordMovie;'),
  ('extern unsigned char g_RenderThrottleEnabled_013b860c;                   // 0x013B860C (landed spelling)','extern bool GRenderOnlyWhenRecordingMovie;                               // 0x013B860C ?GRenderOnlyWhenRecordingMovie@@3_NA (Ego_d.pdb)'),
  ('extern unsigned char g_RenderThrottlePaused_013b8629;                    // 0x013B8629 (landed spelling)','extern bool GRecordMovie;                                                // 0x013B8629 ?GRecordMovie@@3_NA (Ego_d.pdb)'),
  ('g_RenderThrottleEnabled_013b860c = 0','GRenderOnlyWhenRecordingMovie = false'),('g_RenderThrottleEnabled_013b860c = 1','GRenderOnlyWhenRecordingMovie = true'),('g_RenderThrottlePaused_013b8629 = 1','GRecordMovie = true'),('g_RenderThrottlePaused_013b8629 = 0','GRecordMovie = false'))
t('0057cdb5',('void CLongVector::resize(unsigned long size, const long& value)','template<> std::vector<long>::~vector() { free(((void**)this)[0]); }\ntemplate<> void std::vector<long>::resize(unsigned int size, const long& value)'),('"=%lu "','"=%u "'),('value == 0 && _M_start == 0 && _M_finish == 0 && _M_end_of_storage == 0','value == 0 && ((long**)this)[0] == 0 && ((long**)this)[1] == 0 && ((long**)this)[2] == 0'))
t('005814c9',('void CLongVector::resize(unsigned long size, const long& value)','template<> std::vector<long>::~vector() { free(((void**)this)[0]); }\ntemplate<> void std::vector<long>::resize(unsigned int size, const long& value)'),('"=%lu "','"=%u "'),('value == 0 && _M_start == 0 && _M_finish == 0 && _M_end_of_storage == 0','value == 0 && ((long**)this)[0] == 0 && ((long**)this)[1] == 0 && ((long**)this)[2] == 0'))
t('00413120',('CGameInitialiser::SetupProgressDisplay (0x00413120)','CGame::Initialise (0x00413120)'),('sizeof(CGameInitialiser)','sizeof(CGame)'),
  ('    CGameInitialiser& init = *reinterpret_cast<CGameInitialiser*>(storage);','    CGame& init = *reinterpret_cast<CGame*>(storage);\n    unsigned long& component = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(storage) + 8);         // CGame::CurrentGameComponent (private)\n    unsigned char& quit = *(reinterpret_cast<unsigned char*>(storage) + 0x20C);                                   // CGame::Quit (private)'),
  ('init.m_startupValue','component'),('init.m_startupFlag','quit'),('init.SetupProgressDisplay()','init.Initialise()'))
