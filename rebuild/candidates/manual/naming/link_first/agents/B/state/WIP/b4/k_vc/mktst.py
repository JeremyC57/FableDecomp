import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
D='class %s;'
R={'00460d67':('CAtmosBankEntry',D%'CAtmosBankEntry',0),'0046131b':('CObjectFamilyEntry',D%'CObjectFamilyEntry',0),
'0046f68c':('CLensFlareElementDef',D%'CLensFlareElementDef','0x00450A74'),'00478469':('CAppearanceModifierScalingDef',D%'CAppearanceModifierScalingDef','0x00450AB2'),
'004786ac':('CAbilityTrackDef',D%'CAbilityTrackDef','0x00450ACE'),'00478a02':('CAbilityTrackLevelDef',D%'CAbilityTrackLevelDef','0x00478751'),
'004e1bfb':('std::pair<CCharString, CTCBase::CRegisteredTCInfo>','class CCharString;\nclass CTCBase { public: class CRegisteredTCInfo; };','the range destroy'),
'006568cf':('std::pair<C3DVector, CCharString>','class CCharString;\nclass C3DVector;','the range destroy'),
'007890c7':('std::pair<CIntelligentPointer<CThing>, long>','class CThing;\ntemplate <class T> class CIntelligentPointer;','0x004DBE73'),
'00cd325f':('CScriptGameResourceObjectScriptedThingBase',D%'CScriptGameResourceObjectScriptedThingBase','0x00CD2725'),
'00cd3d0b':('CScreenFilterSThingByPass','struct CScreenFilterSThingByPass;','0x00CD3625')}
for a,(T,decl,d) in R.items():
    i=cat.index("Address = '%s'"%a); pp=re.search(r"PassPattern = '([^']*)'",cat[i:])[1]; two=a=='00478a02'
    tag='' if two else ', const __false_type&'; fn='_Destroy' if two else '__destroy_aux'
    s='// Behaviour test for 0x%s std::vector<%s>::_M_clear(): %sthe block is freed once, and an empty vector frees nothing.\n'%(a.upper(),T,'the elements are destroyed as one range (first, last), then ' if d else '')
    s+='// Links with the row\'s object: the member is declared only; %sfree is the hooked stub below.\n#include <stdio.h>\n\n'%('the range destroy and ' if d else '')
    s+='static int g_hook = 0;                       // the run-time library frees blocks of its own before main\nstatic int g_frees = 0;\nstatic void* g_freed = 0;\nextern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }\n\n'
    s+=decl+'\nnamespace std {\n'
    if not two and d: s+='struct __false_type { };\n'
    if 'pair' in T: s+='template <class _T1, class _T2> struct pair;\n'
    s+='template <class _Tp> class allocator;\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector {\npublic:\n    _Tp* _M_start;\n    _Tp* _M_finish;\n    _Tp* _M_end_of_storage;\nprotected:\n    void _M_clear();\n};\n'
    if d: s+='template <class _ForwardIterator> void __fastcall %s(_ForwardIterator, _ForwardIterator%s);\n'%(fn,tag)
    s+='}\ntypedef %s Element;\n'%T
    if d: s+='\nstatic int g_ranges = 0;\nstatic void* g_first = 0;\nstatic void* g_last = 0;\nnamespace std {\ntemplate <> void __fastcall %s<Element*>(Element* first, Element* last%s) { ++g_ranges; g_first = first; g_last = last; if (g_frees) g_ranges = 100; }\n}\n'%(fn,tag)
    s+='\nclass CTestVector : public std::vector<Element> {\npublic:\n    void Clear() { _M_clear(); }\n};\n\nint main()\n{\n    static char block[64];\n    CTestVector v;\n    g_hook = 1;\n'
    s+='    v._M_start = (Element*)block;\n    v._M_finish = (Element*)(block + 48);\n    v._M_end_of_storage = (Element*)(block + 64);\n    v.Clear();\n'
    if d: s+='    if (g_ranges != 1 || g_first != block || g_last != block + 48) { printf("FAIL range %d\\n", g_ranges); return 1; }   // before the free\n'
    s+='    if (g_frees != 1 || g_freed != block) { printf("FAIL free %d\\n", g_frees); return 1; }\n\n    g_frees = 0;\n'
    if d: s+='    g_ranges = 0;\n'
    s+='    v._M_start = 0;                          // no block\n    v._M_finish = 0;\n    v.Clear();\n    if (g_frees != 0) { printf("FAIL empty %d\\n", g_frees); return 1; }\n'
    if d: s+='    if (g_ranges != 1 || g_first != 0 || g_last != 0) { printf("FAIL empty range %d\\n", g_ranges); return 1; }\n'
    s+='    g_hook = 0;\n    printf("%s\\n");\n    return 0;\n}\n'%pp
    open(B+'k10/tst/%s.cpp'%a,'w').write(s)
