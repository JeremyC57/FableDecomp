# shared pieces of the drafts of C_SCRIPTHANDLE_3
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
T='if (IsActiveThreadTerminating()) return _Fail_Val.Return();\n'
D=lambda *m: ''.join('#define FABLE_RETAIL_%s\n'%x for x in m)
I=lambda *h: ''.join('#include "%s"\n'%x for x in h)
BASE=('NSCRIPT','CLEVELSCRIPTBASE','CENTITYSCRIPTBASE_ORIGINAL_MEMBERS','BASE_OBJECT','CCHARSTRING','CDEFSTRINGTABLE','DEF_CLASS_BASE')
STB='CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_'
HOUT=(STB+'OUTOFLINE_CTOR',STB+'OUTOFLINE_DTOR')
HASG=('CCOUNTEDPOINTER_ASSIGN_DECL_ONLY',STB+'FORCEINLINE_ASSIGN')
MAPOUT=('STLP_TREE_MERASE_DECL_ONLY','STLP_TREE_DTOR_DECL_ONLY','STLP_MAP_INDEX_DECL_ONLY','STLP_MAP_DTOR_DECL_ONLY','STLP_MAP')
MAPIN=('STLP_TREE_MERASE_DECL_ONLY','STLP_MAP_INDEX_DECL_ONLY','STLP_MAP')
MOV=('CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR','GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31')
MO=('CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR','CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR')
INC0=('fable_string.h','engine/CCountedPointer.h','engine/CScriptThing.h')
INC1=('engine/CGameScriptInterfaceBase.h','engine/CScriptGameResourceObjectMovieBase.h','engine/CWideScreenMagicPauseEntities.h')
CUT=('engine/fable_script_cutscene.h',); RET=('engine/TRetVoid.h',)
DIST='bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF\n'
LOG='void FABLE_FASTCALL AddLogbookStoryEntry(long entry);   // 0x00CBE87F\n'
CAST='std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>'
H='CScriptGameResourceObjectScriptedThingBase'
def ind(n,t): return ''.join((' '*n+l if l.strip() else l) for l in t.splitlines(1))
def wait(c): return 'while (%s) {\n    Game.NewScriptFrame();\n    %s}\n%s'%(c,T,T)
def take(h,who): return 'if (%s.IsValid()) %s.Release();\n'%(h,h)+wait('!Game.StartScriptingEntity(%s, %s, (EScriptAIPriority)4)'%(who,h))
MOVIE='CScriptGameResourceObjectMovieBase speech_movie;\nGame.StartMovieSequence("", speech_movie);\nCWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);\n'
def head(a): return ''.join(l for l in open(R+'draft/%s.head.cpp'%a).read().split('#include',1)[0].splitlines(1) if l.startswith('//'))
def put(a,pre,body,flags=None,name='e'):
    fl='// Flags: %s\n'%flags if flags else ''
    open(R+'%s/%s.cpp'%(name,a),'w').write(head(a)+fl+'#include "fable_compiler.h"\n'+pre+'\n'+body)
    import csv,os
    p='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/extra/C_SCRIPTHANDLE_3/CATALOG_EDITS.tsv'
    L=[l for l in open(p).read().splitlines() if l and not l.startswith(a)]
    if flags: L.append('%s\tCompilerFlags\t-\t/O2 /Oy /W3 %s'%(a,flags))
    open(p,'w').write('\n'.join(L)+'\n')
