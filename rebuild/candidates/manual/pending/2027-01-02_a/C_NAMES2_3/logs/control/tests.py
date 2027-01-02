"""tests.py : the behaviour tests of C_NAMES2_3, each run on the row's own object"""
from src import LEAF
import sys,os; sys.path.append(os.environ['L']+'/kit_C_NAMES2_2')
def alt(s,f): return '#pragma comment(linker, "/alternatename:%s=%s")\n'%(s,f)
def end(a): return '''    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''%(a,a)
REG='static jmp_buf g_before, g_after;\nstatic bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller\n'
def top(a,what,exp): return '// Behaviour test of 0x%s, %s, run on the row\'s own object.\n'%(a.upper(),what)+''.join('// %s\n'%l for l in exp.strip().split('\n'))+'#include <cstdio>\n#include <cstring>\n#include <setjmp.h>\n'
NODES='''struct Node { Node* Next; Node* Previous; void* Value; };
'''+REG+'''static Node g_nodes[5]; static int g_fails;   // 0 is the head of the list; the nodes are not in the order of their addresses
static void Make(int count) { static const int order[5] = { 0, 3, 1, 4, 2 }; for (int i = 0; i <= count; ++i) { Node* n = &g_nodes[order[i]]; n->Next = &g_nodes[order[(i + 1) % (count + 1)]]; n->Previous = &g_nodes[order[(i + count) % (count + 1)]]; n->Value = n; } }
static void Check(bool good, const char* what, int run) { if (!good) { ++g_fails; printf("%s, run %d\\n", what, run); } }
'''
LEVEL='setjmp(g_before); %s setjmp(g_after); Check(Kept(), "registers", run);'
CALLS={'0092b230':('the constructor of list<CThingGameObject*>::const_iterator','The node goes into the iterator, also a null pointer; the iterator is returned. The node is not touched.',
 'extern "C" void* __fastcall Function(Node** self, int, Node* node);','@Function@12','''    for (int run = 0; run < 2; ++run) {
        Make(4); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* words[3] = { &g_nodes[1], &g_nodes[2], &g_nodes[3] }; Node* node = run ? 0 : &g_nodes[4];
        '''+LEVEL%'void* result = Function(&words[1], 0, node);'+'''
        Check(result == &words[1] && words[1] == node && words[0] == &g_nodes[1] && words[2] == &g_nodes[3] && !memcmp(saved, g_nodes, sizeof saved), "iterator", run);
    }
'''),'0092b240':('++ of list<CThingGameObject*>::const_iterator','The iterator goes to the next node and is returned. The nodes stay.',
 'extern "C" void* __fastcall Function(Node** self);','@Function@4','''    for (int run = 0; run < 5; ++run) {
        Make(4); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* words[3] = { &g_nodes[1], &g_nodes[run], &g_nodes[3] };
        '''+LEVEL%'void* result = Function(&words[1]);'+'''
        Check(result == &words[1] && words[1] == g_nodes[run].Next && words[0] == &g_nodes[1] && words[2] == &g_nodes[3] && !memcmp(saved, g_nodes, sizeof saved), "iterator", run);
    }
''')}
def ends(a,name,want): return ('list<CThingGameObject*>::%s() const'%name,'An iterator at the %s is written to the place given on the stack, and the place is returned. For an empty list that is the head. List and nodes stay.'%('first node, the one behind the head,' if name=='begin' else 'head node'),
 'extern "C" void* __fastcall Function(Node** list, int, Node** place);','@Function@12','''    for (int run = 0; run < 5; ++run) {
        Make(run); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* list = &g_nodes[0]; Node* words[3] = { &g_nodes[1], &g_nodes[2], &g_nodes[3] };
        '''+LEVEL%'void* result = Function(&list, 0, &words[1]);'+'''
        Check(result == &words[1] && words[1] == %s && list == &g_nodes[0] && words[0] == &g_nodes[1] && words[2] == &g_nodes[3] && !memcmp(saved, g_nodes, sizeof saved), "iterator", run);
    }
'''%want)
CALLS['0092b250']=ends('0092b250','begin','g_nodes[0].Next'); CALLS['0092b260']=ends('0092b260','end','&g_nodes[0]')
def dist(name,tag): return ('std::%s of two list<CThingGameObject*>::const_iterator'%name,'The number of steps from the first iterator to the last; 0 when they are the same node. Iterators and nodes stay.%s'%(' The tag is not read.' if tag else ''),
 'extern "C" int __cdecl Function(Node* const* first, Node* const* last%s);'%(', const void* tag' if tag else ''),'_Function','''    for (int run = 0; run < 25; ++run) {
        Make(4); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* first = &g_nodes[run %% 5]; Node* last = &g_nodes[run / 5]; Node* was[2] = { first, last }; int steps = 0; for (Node* n = first; n != last; n = n->Next) ++steps;
        '''.replace('%%','%')+LEVEL%('int result = Function(&first, &last%s);'%(', (void*)1' if tag else ''))+'''
        Check(result == steps && first == was[0] && last == was[1] && !memcmp(saved, g_nodes, sizeof saved), "steps", run);
    }
''')
CALLS['0092b270']=dist('__distance',True); CALLS['0092b290']=dist('distance',False)
CALLS['0092b2b0']=('list<CThingGameObject*>::size() const','The number of nodes without the head; 0 for an empty list. List and nodes stay.','extern "C" unsigned int __fastcall Function(Node** list);','@Function@4','''    for (int run = 0; run < 5; ++run) {
        Make(run); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* list = &g_nodes[0];
        '''+LEVEL%'unsigned int result = Function(&list);'+'''
        Check(result == (unsigned int)run && list == &g_nodes[0] && !memcmp(saved, g_nodes, sizeof saved), "size", run);
    }
''')
def lists(a): w,e,f,s,b=CALLS[a]; return top(a,w,'Expected from the code of Fable.exe: '+e)+NODES+f+'\n'+alt(s,LEAF[a])+'int main()\n{\n'+b+end(a)
def minimum(a,what): return top(a,what,'''Expected from the code of Fable.exe: the links at +0x08 are followed until one is null; that node is returned, the given one when it has no left node. The tree stays. The links at +0x04
and +0x0C are not used.''')+'''struct Node { bool Black; Node* Parent; Node* Left; Node* Right; };
'''+REG+'''static Node g_nodes[6]; static int g_fails;
static void Check(bool good, const char* what, int run) { if (!good) { ++g_fails; printf("%s, run %d\\n", what, run); } }
extern "C" Node* __cdecl Function(Node* node);
'''+alt('_Function',LEAF[a])+'''int main()
{
    for (int run = 0; run < 6; ++run) {   // 0 <- 1 <- .. <- run by left links; parent and right lead elsewhere
        for (int i = 0; i < 6; ++i) { g_nodes[i].Black = i & 1; g_nodes[i].Parent = &g_nodes[5 - i]; g_nodes[i].Left = i ? &g_nodes[i - 1] : 0; g_nodes[i].Right = &g_nodes[(i + 3) % 6]; }
        g_nodes[2].Left = run & 1 ? &g_nodes[1] : 0; Node saved[6]; memcpy(saved, g_nodes, sizeof saved);
        '''+LEVEL%'Node* result = Function(&g_nodes[run]);'+'''
        Check(result == &g_nodes[run >= 2 && !(run & 1) ? 2 : 0] && !memcmp(saved, g_nodes, sizeof saved), "node", run);
    }
'''+end(a)
def tests():
    X={a:lists(a) for a in CALLS}; X['00ad01f0']=minimum('00ad01f0','_S_minimum of the tree of map<unsigned long, float>'); X['0041c7e0']=minimum('0041c7e0','std::_Rb_tree_node_base::_S_minimum'); return X
