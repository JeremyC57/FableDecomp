p='tests2.py'; t=open(p).read()
NS="""class CHeroAbilityDef; template<class T> class CDefPointer; typedef CDefPointer<const CHeroAbilityDef> DefP;
namespace std { struct __false_type { }; struct random_access_iterator_tag { };
template<class I, class O> O __fastcall __uninitialized_copy(I, I, O, const __false_type&);
template<class I, class O, class D> O __fastcall __copy(I, I, O, const random_access_iterator_tag&, D*);
template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
"""
t="NS='''"+NS+"'''\n"+t
t=t.replace('''extern "C" void* __fastcall Copy(void* first, void* last, void* result, void* tag, int* distance) { ++g_calls; CHECK(first == (void*)1 && last == (void*)2 && result == (void*)3 && tag != 0 && distance == 0); return (void*)4; }
ALT ??$__copy@ = Copy/0
''',"'''+NS+'''"+'''template<> DefP* __fastcall std::__copy(const DefP* first, const DefP* last, DefP* result, const std::random_access_iterator_tag& tag, int* distance) { ++g_calls; CHECK(first == (void*)1 && last == (void*)2 && result == (void*)3 && &tag != 0 && distance == 0); return (DefP*)4; }
DEF ??$__copy@
''')
t=t.replace("AUX='''static char* g_from;","AUX=NS+'''static char* g_from;").replace("UCOPY='''","UCOPY=NS+'''")
t=t.replace('''extern "C" void __fastcall DestroyAux(char* first, char* last, void* tag) { ++g_destroyed; g_from = first; g_to = last; CHECK(tag != 0);''','''template<> void __fastcall std::__destroy_aux(DefP* first, DefP* last, const std::__false_type& tag) { ++g_destroyed; g_from = (char*)first; g_to = (char*)last; CHECK(&tag != 0);''').replace('ALT ??$__destroy_aux@ = DestroyAux/0','DEF ??$__destroy_aux@')
t=t.replace('''extern "C" char* __fastcall UninitCopy(char* first, char* last, char* result, void* tag) { ++g_copies; g_target = result; CHECK(tag != 0); memcpy(result, first, last - first); return result + (last - first); }''','''template<> DefP* __fastcall std::__uninitialized_copy(const DefP* first, const DefP* last, DefP* result, const std::__false_type& tag) { int size = (const char*)last - (const char*)first; ++g_copies; g_target = result; CHECK(&tag != 0); memcpy(result, first, size); return (DefP*)((char*)result + size); }''').replace('ALT ??$__uninitialized_copy@ = UninitCopy/0','DEF ??$__uninitialized_copy@')
# operator= : NS once; __copy given too
t=t.replace("""+UCOPY+AUX+'''static Def* g_new[8];""","""+UCOPY+AUX.replace(NS,'')+'''static Def* g_new[8];""")
t=t.replace('''const Vec* x);
\'\'\'+UCOPY''','''const Vec* x);
\'\'\'+UCOPY''')
t=t.replace('''extern "C" char* __fastcall AllocCopy(Vec* self, void*, unsigned int n, char* first, char* last) {''','''struct Alloc { char* Go(unsigned int n, char* first, char* last); };
extern "C" char* __fastcall AllocCopy(Vec* self, void*, unsigned int n, char* first, char* last) {''').replace('struct Alloc { char* Go(unsigned int n, char* first, char* last); };\n','')
open(p,'w').write(t)
