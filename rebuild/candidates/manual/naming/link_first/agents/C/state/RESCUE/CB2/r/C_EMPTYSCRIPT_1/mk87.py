# mk87.py : et/00ef87d0.cpp from HEAD's test: the predicates are the ones in the row's object now
import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; O=S+'/lanes/CB2/r/C_EMPTYSCRIPT_1/'; W=S+'/wt_coord/'; OBJ=S+'/tmp1/mv/o/und/u7_d_87d0/x.obj'
def head(a): return open(W+subprocess.run('git ls-files rebuild/tests | grep _%s_test'%a,shell=True,cwd=W,capture_output=True,text=True).stdout.strip()).read()
T=head('00ef87d0'); open(O+'x_t.cpp','w').write(T)
q=subprocess.run(['python3',O+'sy.py',OBJ,O+'x_t.cpp'],capture_output=True,text=True).stdout; a,b=q.split('undefined, not mapped:'); gone=set(a.split('\n')[1:])-{''}; new=[l for l in b.split('\n')[1:] if l]
KEEP={'??2@YAPAXI@Z','??3@YAXPAX@Z','__fltused','__purecall','_free','_rand'}
T='\n'.join(l for l in T.split('\n') if not (l.startswith('#pragma') and re.search(r'alternatename:([^=]+)=',l)[1] in gone))
TW='?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@'; TH='?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@'
add='#pragma comment(linker, "/alternatename:_g_twoTable=??_7%s6B@")\n#pragma comment(linker, "/alternatename:_g_threeTable=??_7%s6B@")\n'%(TW,TH)
add+='// The other scripts of the file (escort trader, bandit walker, cinema man, look at me) are in the row\'s object too; nothing of them may run.\n'+''.join('#pragma comment(linker, "/alternatename:%s=_Unexpected")\n'%n for n in new if n not in KEEP)
def r(t,x,y,n=1): assert t.count(x)==n,(x,t.count(x)); return t.replace(x,y)
T=r(T,'\nextern "C" void Unexpected()',add+'\nextern "C" void Unexpected()')
i=T.index('// predicates: the row makes'); j=T.index('// the entity script and its game')
T=T[:i]+'''// the predicates are the ones in the row's object: three tests, an And of two, an And of three
extern "C" void* g_aliveTable[]; extern "C" void* g_twoTable[]; extern "C" void* g_threeTable[];
'''+T[j:]
T=r(T,'static void Drop(Thing* t) { if (t->Info && --t->Info->Count == 0) Unexpected(); t->Info = 0; }   // a predicate never holds the last reference\n','')
T=r(T,'static void Share(Thing* to, const Thing* from) { *to = *from; if (to->Info) ++to->Info->Count; }\n','')
T=r(T,'''    if (self != g_self.Raw || p->Table != &g_three) Unexpected();
''','''    if (self != g_self.Raw || p->Table != g_threeTable || p->First.Table != g_twoTable) Unexpected();
    if (p->First.First.Table != g_aliveTable || p->First.Second.Table != g_aliveTable || p->Second.Table != g_aliveTable) Unexpected();
    if (g_me.Count != 4 || (!g_noFour && g_four.Count != 4) || g_five.Count != 3) Unexpected();      // the test, the And of two and the And of three hold Me and Marker4, the test and the And of three Marker5
''')
T=r(T,'static int g_frames; static void __fastcall Frame(void* g) { Game(g); if (++g_frames > 40) Unexpected(); Log("frame;"); }',
 'static int g_frames; static void __fastcall Frame(void* g) { Game(g); if (++g_frames > 40) Unexpected(); if (g_frames == 1 && (g_me.Count != 1 || g_four.Count != !g_noFour || g_five.Count != 1)) Unexpected(); Log("frame;"); }')
T=r(T,'g_texts = g_taken = g_ends = g_checks','g_texts = g_checks')
T=r(T,'every text, predicate and handle ended','every text and handle ended')
T=r(T,'!g_texts && g_ends == 8 && g_taken == 5 && !g_handle','!g_texts && !g_handle')
T=r(T,'"predicate Me " F " 5;" "~5;~" F ";~Me;" "~" F ";~Me;" "~Me;~" F ";~5;"','"predicate Me " F " 5;"')
T=r(T,"the predicate over Me and the two markers, the spawned","the predicate over Me and the two markers (its tables, what each part holds, and that all of it has ended before the first frame), the spawned")
open(O+'et/00ef87d0.cpp','w').write(T); print('taken out',len(gone),'added',len([n for n in new if n not in KEEP]))
