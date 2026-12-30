ALIVE='''class CThing; class CThingAICreature; template <class T> class CIntelligentPointer { D table; D item; };
template <class T> bool __fastcall IS_THING_ALIVE(const T& pointer);
template <> bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<%s>& pointer) { Look(); D item = ((const D*)&pointer)[1]; bool lives = item && !(FIELD(item, 0x91, char) & 1); Put("alive("); Value(item, 0); Put(")=%%d ", (int)lives); return lives; }
'''
SPEC['005e1a40'].update(templates=1,pre='''class CCharString { D text; }; namespace std { template <class T> struct less { }; template <class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C compare); }
// The value is given by its bytes: this function ends it.
template <> void __fastcall std::__unguarded_linear_insert(CCharString* last, CCharString value, std::less<CCharString>) { Look(); Put("unguarded(+%ld,'%s') ", (long)((D)last - (D)g_first) / 4, Text((D)&value)); EndText((D)&value); }
''')
SPEC['005e1a40']['pre']='static D* g_first;\n'+SPEC['005e1a40']['pre'];SPEC['005e1a40']['init']+=' g_first = texts;'
SPEC['005f8ec0'].update(templates=1,pre='''enum EHeroAbility { HERO_ABILITY_NULL }; namespace std { template <class I, class S, class T> I __fastcall uninitialized_fill_n(I first, S n, const T& value); }
template <> EHeroAbility* __fastcall std::uninitialized_fill_n(EHeroAbility* first, unsigned int n, const EHeroAbility& value) { Look(); Put("fill("); Value((D)first, 1); Put(",%u,%d) ", n, (int)value); return first + n; }
''')
SPEC['005f8ec0']['after']='EndWords(self, "vector");'
SPEC['005f9bfe'].update(templates=1,pre='''class CHeroAbilityDef; template <class T> class CDefPointer { D def; }; namespace std { template <class A, class B> struct pair { D words[2]; }; struct __false_type { }; template <class I, class S, class T> I __fastcall __uninitialized_fill_n(I first, S n, const T& value, const __false_type&); }
typedef std::pair<long, CDefPointer<const CHeroAbilityDef> > CEntry;
template <> CEntry* __fastcall std::__uninitialized_fill_n(CEntry* first, unsigned int n, const CEntry& value, const std::__false_type&) { Look(); Put("fill("); Value((D)first, 1); Put(",%u,", n); Value((D)&value, 0); Put(") "); return first + n; }
''')
SPEC['005f9bfe']['after']='EndWords(self, "vector");'
SPEC['005e1a40']['hand']={'??1CCharString@@QAE@XZ':('EndValue',0)};SPEC['005e1a40']['names']=['EndValue']
SPEC['005e1a40']['pre']+='extern "C" void __fastcall EndValue(D self, D) { if (Lives((void*)self) >= 0) EndText(self); else { Look(); Put("~value \'%s\' ", Text(self)); } }   // the value lies on the stack: written by its text\n'
SPEC['005e1a40']['call']='{ A2 a = { { Word(fresh[set >> 4]), 0 } }; Subject((D)texts, (D)(texts + n), a); }'
