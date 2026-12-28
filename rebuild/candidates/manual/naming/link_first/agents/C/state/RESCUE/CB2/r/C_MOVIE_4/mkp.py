import os,re
S=os.environ['S']; R=S+'/lanes/CB2/r/C_MOVIE_4/'; M='CScriptGameResourceObjectMovieBase'
D0='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; D1='#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
t=open(S+'/tmp1/mv/p/00e292c0.cpp').read()
def rep(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
a=re.search(r'(?m)^    %s speech_movie;\n'%M,t)[0]
t=rep(t,a,'    unsigned long movie_storage[sizeof(%s) / sizeof(unsigned long)];\n    %s& speech_movie = *new (movie_storage) %s;\n'%(M,M,M))
t=rep(t,'    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);\n','    CGameScriptInterfaceBase& game = Game;\n    game.PauseAllNonScriptedEntities(true);\n')
t=rep(t,'    Game.RemoveThing(Me, false, true);\n}','    Game.RemoveThing(Me, false, true);\n    game.PauseAllNonScriptedEntities(false);\n'+D0+'    speech_movie.PImp.CCountedPointer<%s>::~CCountedPointer();\n'%M+D1+'    speech_movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();\n    if (false) speech_movie.%s::~%s();   // names the whole destructor, so that its body is compiled and the deleting destructor 0x006E7BD0 has its 87 bytes\n}'%(M,M))
i=t.rindex('#include'); j=t.index('\n',i)+1; t=t[:j]+'#include <new>\n'+t[j:]
t=t.replace('// Flags: /O2 /Oy /W3 /Og- /d2vol8\n','')
t=t.replace('#define FABLE_RETAIL_NSCRIPT\n','#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR\n#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33\n',1)
t=rep(t,'#include "engine/CScriptThing.h"\n','#include "engine/CScriptThing.h"\n#include "engine/CScriptGameResourceObjectScriptedThingBase.h"\n')
open(R+'e/00e292c0.cpp','w').write(t)

t=open(S+'/tmp1/mv/p/00d732f0.cpp').read()
a=re.search(r'(?m)^        %s speech_movie;\n'%M,t)[0]
t=rep(t,a,'        unsigned long movie_storage[sizeof(%s) / sizeof(unsigned long)];\n        %s& speech_movie = *new (movie_storage) %s;\n'%(M,M,M))
t=rep(t,'        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);\n','        CGameScriptInterfaceBase& game = *Game;\n        game.PauseAllNonScriptedEntities(true);\n')
t=rep(t,'        Game->Pause(1.0f);\n','        Game->Pause(1.0f);\n        game.PauseAllNonScriptedEntities(false);\n'+D0+'        speech_movie.PImp.CCountedPointer<%s>::~CCountedPointer();\n'%M+D1+'        speech_movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();\n        if (false) speech_movie.%s::~%s();   // names the whole destructor, so that its body is compiled and the deleting destructor 0x006E7BD0 has its 87 bytes\n'%(M,M))
i=t.rindex('#include'); j=t.index('\n',i)+1; t=t[:j]+'#include <new>\n'+t[j:]
t=t.replace('#define FABLE_RETAIL_NSCRIPT\n','#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR\n#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n',1)
open(R+'e/00d732f0.cpp','w').write(t)
BUD='''// Inline-budget: `#pragma inline_depth(0)` round the movie handle's counted release (0x006E7AB0) at the one end of the movie, %s: Fable.exe calls it there and expands the rest of ~CScriptGameResourceObjectMovieBase, where VC7.1 on the plain local expands all of it. The handle stands in storage of its own and is ended by hand for that, as in the other movie rows. `if (false)` names the whole destructor and writes no byte in this function; with it the deleting destructor 0x006E7BD0 has the 87 bytes of Fable.exe, without it 46.
'''
HD={'00d732f0':'''// NScript::CQ_HangingTreeGoodScript::RemoveParty(bool) -- collect the HTG_Guard things again; with the exit camera, play a paused fade-out on HTG_ExitCam; remove every live guard and empty the list, fetch the prisoner again and remove them; with the exit camera, give the camera back and fade in; the party is no longer set up.
// Leaf: ?RemoveParty@CQ_HangingTreeGoodScript@NScript@@QAEX_N@Z
'''+BUD%'0x00D73452'+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00D732F0, 789 bytes, `ret 4`; called from 0x00D6FB6C, 0x00D6FBFA and 0x00D74C03.
// Callees: vector<CScriptThing>::erase(iterator, iterator) 0x008AC9D0 (clear), CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940, CBaseObject 0x0099A380 / ~ 0x0099A430, the movie handle's counted release 0x006E7AB0,
//   operator delete 0x00BFE9BC and ~CBaseClass 0x0099A2E0 (the expanded ~CScriptThing), ~CScriptThing 0x004AA840 at the two early returns;
//   CScriptThing slots 0 and 75 IsAlive; CGameScriptInterfaceBase slots 72, 75, 108, 370, 373, 374, 376, 379, 411, 416.
// Strings: "HTG_Guard" 0x012D26F8, "HTG_ExitCam" 0x012D29FC, "" 0x0122D70E, "HTG_Prisoner" 0x012D270C.
// Layout: Ego_r.pdb: PartySuccessfullySetUp +0x49, ExitCutsceneStart +0x59, Prisoner +0x74, CurrentGuardVector +0xac.
''','00e292c0':'''// NScript::CQS_MeetSisterScript::CMeetSisterMessenger::Main() -- Arena exit, Theresa's messenger: wait until ArenaExterior is loaded, take the messenger (Me) and then the hero under scripted control, cast them as "Messenger" and "Hero", play CS_ARENA_LEAVE_THERESA_01 inside a paused movie sequence and remove the messenger from the world.
// Leaf: ?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@EAEXXZ
'''+BUD%'0x00E2959E'+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00E292C0, 791 bytes, plain `ret`; entity-script vtable 0x012E2230 slot 1 (Alloc 0x00E28F70).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 and the tree erase 0x00CD344A (the cast map's constructor, and its destructor at the first early
//   return, expanded), ~map 0x00CDBFB0 at the later ends, map operator[] 0x00CD3D2E, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject
//   0x0099A380 / ~ 0x0099A430, ScriptedThingBase IsValid 0x00CD23B9 / Release 0x00CD2770 / operator= 0x008ABD10 / ~ 0x007E74D0, the movie
//   handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D, IsActiveThreadTerminating 0x00F35B30;
//   CGameScriptInterfaceBase slots 7, 8, 12, 70, 108, 370, 379.
// Strings: "ArenaExterior" 0x012C6148, "Hero" 0x012C4570, "Messenger" 0x012E22A0, "" 0x0122D70E, "CS_ARENA_LEAVE_THERESA_01" 0x012E2284.
// Layout: Ego_r.pdb CMeetSisterMessenger, 0x1c bytes: ParentClass +0x14, PMasterData +0x18.
'''}
for a in HD:
    t=open(R+'e/%s.cpp'%a).read(); t=HD[a]+t[t.index('#include "fable_compiler.h"'):]
    t=t.replace('// names the whole destructor, so that its body is compiled and the deleting destructor 0x006E7BD0 has its 87 bytes','// names the whole destructor: the deleting destructor 0x006E7BD0 then has its 87 bytes; no byte here')
    open(R+'e/%s.cpp'%a,'w').write(t)
