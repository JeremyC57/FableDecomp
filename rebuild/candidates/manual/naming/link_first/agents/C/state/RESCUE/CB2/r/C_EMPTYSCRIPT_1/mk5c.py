# mk5c.py [UNRESOLVED] : et/00ef5cb0.cpp from HEAD's test; the names the other scripts of the file need are given as functions nobody may call
import re,subprocess,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; O=S+'/lanes/CB2/r/C_EMPTYSCRIPT_1/'; W=S+'/wt_coord/'
T=open(W+subprocess.run('git ls-files rebuild/tests | grep _00ef5cb0_test',shell=True,cwd=W,capture_output=True,text=True).stdout.strip()).read()
n=[l for l in open(O+'un5c.txt').read().split('\n') if l]
a='// The script and the entity as far as their names go'; assert T.count(a)==1
T=T.replace(a,"// The other scripts of the row's file (escort trader, bandit walker, cinema man, undead fellow) are in its object too; nothing of them may run.\nextern \"C\" void Elsewhere() { std::printf(\"unexpected call into another script\\n\"); std::exit(1); }\n"+''.join('#pragma comment(linker, "/alternatename:%s=_Elsewhere")\n'%x for x in n)+a)
for x in ('const C3DVector& CScriptThing::GetPos() const { Unexpected(__LINE__); return *(const C3DVector*)0; }\n','bool CScriptThing::IsOpenDoor() const STUBR(0)\n','bool CScriptThing::IsAlive() const STUBR(0)\n',
 'CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }\n','NScript::CIsThingAlive::~CIsThingAlive() { }\n'):
    assert T.count(x)==1,x; T=T.replace(x,'')   # the ones in the row's object are used
i=T.index('namespace {'.replace(' {','')+' NScript {\ntemplate <class P1, class P2> CPredicate_And'); j=T.index('template class CPredicate_And<CIsThingAlive, CIsThingAlive>;\n}\n',i)+len('template class CPredicate_And<CIsThingAlive, CIsThingAlive>;\n}\n'); T=T[:i]+T[j:]   # the And of the row's object: it asks the second test only when the first says yes
def r(x,y):
    global T; assert T.count(x)==1,x; T=T.replace(x,y)
r('    case 0: g_stopFrame = 10; break;','    case 0: g_stopFrame = 10; Fact("Alive me"); break;')
r('    "Alive me = 0",\n','    "Alive me = 1",\n')
r('static void Run(int scene, const char* const* expected)','// how many lines stand in the log at each question: after a frame, at the head of the loop, after the wait\nstatic const int g_questions0[] = { 5, 6, 8, 10, 11, 13, 14, 16, 18, 19, 21, 22, 23, 25, 0 };\nstatic void Run(int scene, const char* const* expected, const int* linesAt)')
r('Gone(); int questions = g_asked;','Gone(); int questions = g_asked, known = 0; while (linesAt[known]) ++known; CHECK(questions == known);')
r('CHECK(g_asked == k && g_lines <= whole);','CHECK(g_asked == k && g_lines <= whole && k <= known && g_lines == linesAt[k - 1]);')
r('Run(0, g_expected0);','Run(0, g_expected0, g_questions0);')
open(O+'et/00ef5cb0.cpp','w').write(T); print(len(n))
