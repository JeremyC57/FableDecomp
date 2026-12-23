"""edit.py : (tree root, after NE3_MORPHABLE_1) the source edits of NE3_CONTAINERS_1"""
import glob,os,re,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def inc(a): return '#include "../%s"\n'%row(a)[len('rebuild/'):]
def sub(p,a,b,n=1):
    t=open(p,newline='').read(); assert t.count(a)==n,(p,t.count(a),a[:70]); open(p,'w',newline='').write(t.replace(a,b))
K='kit NE3_CONTAINERS_1, 2026-12-23'
I='rebuild/include/libpk/'
def headers():
    T=I+'PKCTRRedblackTree.h'
    L=open(T,newline='').read().split('\n')      # the asserts keep the names their old lines gave them (rebuild_abi.h)
    L=[l.replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%(n+1)) if l.startswith('FABLE_STATIC_ASSERT(') else l for n,l in enumerate(L)]; open(T,'w',newline='').write('\n'.join(L))
    sub(T,'''    void* Key;
};
class PKCTRRedblackTree : public PKCContainer_00c17b70 {
public:
''','''    void* Key;
};
#ifdef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
// Opt-in for the tree's own functions: its helpers, the node allocator and the field at +0x24 by its use. Descriptive names (libpk has no PDB or RTTI).
enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };                       // PKCTRRedblackNode::Colour
struct PKCTRAllocator {                                        // table 0x012B2F60: hands out tree nodes
    virtual void Free(void* block);                            // slot 0: 0x00C19640
    virtual void* Allocate();                                  // slot 1: 0x00C19650, 20 bytes
};
#endif
class PKCTRRedblackTree : public PKCContainer_00c17b70 {
public:
#ifdef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
    void RotateLeft(PKCTRRedblackNode* x);                     // 0x00C18A80
    void RotateRight(PKCTRRedblackNode* x);                    // 0x00C18AD0
    void InsertFixup(PKCTRRedblackNode* x);                    // 0x00C18B20
    void DeleteFixup(PKCTRRedblackNode* x);                    // 0x00C18C00
    void VisitInOrder(PKCTRRedblackNode* node, void* visitor); // 0x00C18D50
    void* FindNth(PKCTRRedblackNode* node, long index, long* counter);   // 0x00C18D90
    void CountNodes(PKCTRRedblackNode* node, long* counter);   // 0x00C18DF0
#endif
''')
    sub(T,'''    PKCTRRedblackNode* Root;
    long Count;
};
''','''    PKCTRRedblackNode* Root;
#ifdef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
    PKCTRRedblackNode* LastFound;                              // +0x24: the node of the last hit of Find / FindByKey; Remove looks there first, Add and Remove clear it
#else
    long Count;
#endif
};
''')
ID='''// Identity: descriptive, libpk has no PDB or RTTI. %s
'''
TREE='slot %d of the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\\\PKCTRRedblackTree.cpp").'
ARR='slot %d of the table 0x012B4E80, that of libpk/PKCTRArray.h (its functions log as ".\\\\PKCTRArray.cpp").'
TI='#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23\n#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS\n#include "libpk/PKCTRRedblackTree.h"\n\n'
AI='#include "libpk/PKCTRArray.h"\n\n'
CS='#define FABLE_RETAIL_CSTRING_BUILDERS\n#define FABLE_RETAIL_CSTRING_ALLOCCOPY\n#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR\n'
def head(a,line,leaf,size,ident,was,extra='',flags=''):
    return '// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n'%(line,leaf,flags and '// Flags: %s\n'%flags,a.upper(),size)+ID%ident+'// Naming (%s): %s\n'%(K,was)+extra
R={}
def add(a,leaf,t): R[a]=(leaf,t)
def tree(a,m,leaf,slot,size,line,was,body,extra='',pre=''): add(a,leaf,head(a,'PKCTRRedblackTree::%s -- %s'%(m,line),leaf,size,TREE%slot,was,extra)+pre+TI+body)
def arr(a,m,leaf,slot,size,line,was,body,extra=''): add(a,leaf,head(a,'PKCTRArray::%s -- %s'%(m,line),leaf,size,ARR%slot,was,extra)+AI+body)
G='it stood as a generated link-only stand-in (%s).'
C='the class was named by address in this row (%s); the landed tables and callers use the class of the header.'
tree('00c18a40','IsArray()','?IsArray@PKCTRRedblackTree@@UAEHXZ',0,3,'a tree is no array: 0',G%'ReturnZero_00c18a40','int PKCTRRedblackTree::IsArray()\n{\n    return 0;\n}\n')
tree('00c18a50','IsTree()','?IsTree@PKCTRRedblackTree@@UAEHXZ',1,6,'a tree is one: 1',G%'GetIntMember_00c18a50','int PKCTRRedblackTree::IsTree()\n{\n    return 1;\n}\n')
tree('00c18a60','MorphToTree(void* comparator)','?MorphToTree@PKCTRRedblackTree@@UAEXPAX@Z',3,3,'it is one already: nothing to do',G%'DoNothing_00c18a60','void PKCTRRedblackTree::MorphToTree(void* comparator)\n{\n}\n')
tree('00c18a70','Reserve(long count)','?Reserve@PKCTRRedblackTree@@UAEXJ@Z',4,3,'a tree has no room to set aside: nothing to do',G%'DoNothing_00c18a70','void PKCTRRedblackTree::Reserve(long count)\n{\n}\n')
ROT='''#pragma auto_inline(off)
void PKCTRRedblackTree::RotateLeft(PKCTRRedblackNode* x)
{
    PKCTRRedblackNode* y = x->Right;
    x->Right = y->Left;
    if (y->Left != &Sentinel) y->Left->Parent = x;
    if (y != &Sentinel) y->Parent = x->Parent;
    if (x->Parent) {
        if (x == x->Parent->Left)
            x->Parent->Left = y;
        else
            x->Parent->Right = y;
    } else {
        Root = y;
    }
    y->Left = x;
    if (x != &Sentinel) x->Parent = y;
}

void PKCTRRedblackTree::RotateRight(PKCTRRedblackNode* x)
{
    PKCTRRedblackNode* y = x->Left;
    x->Left = y->Right;
    if (y->Right != &Sentinel) y->Right->Parent = x;
    if (y != &Sentinel) y->Parent = x->Parent;
    if (x->Parent) {
        if (x == x->Parent->Right)
            x->Parent->Right = y;
        else
            x->Parent->Left = y;
    } else {
        Root = y;
    }
    y->Right = x;
    if (x != &Sentinel) x->Parent = y;
}
#pragma auto_inline(on)
'''
def fix(a,n):     # a fix-up's body as its row has it, on the header's class
    t=open(row(a)).read(); i=t.index('void PKCTRRedblackTree%s::%s('%('_00c18b20' if a=='00c18b20' else '',n)); return t[i:].rstrip('\n').replace('_00c18b20','')+'\n'
NB='the only references are the calls in this unit; the class is that of libpk/PKCTRRedblackTree.h, whose functions log as ".\\\\PKCTRRedblackTree.cpp".'
def unit():
    add('00c18a80','?RotateLeft@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z',head('00c18a80','PKCTRRedblackTree::RotateLeft(PKCTRRedblackNode* x) -- rotates node x left: its right child y takes its place, y\'s left subtree becomes x\'s right one, x becomes y\'s left child','?RotateLeft@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z',73,NB,
     'it stood as RotateLeft_00c18a80@PKCTRRedblackTree_00c18a80, and the units of the two fix-ups each defined it again under a class name of their own.',
'''// Shape: the textbook (Niemann) rotation; the sentinel's address is formed once, and a null parent (not the sentinel) means x was the root.
// TU: the four neighbours in retail's order: RotateLeft 0x00C18A80, RotateRight 0x00C18AD0, InsertFixup 0x00C18B20 and DeleteFixup 0x00C18C00; the last three are Option S thin
//   rows of this one. The compiler has to see the rotations when it compiles the fix-ups: they leave ecx alone, so `this` is never loaded again after a call. auto_inline is off
//   for them because retail calls them.
// InsertFixup: called by Add 0x00C18E20; recolours on a red uncle, otherwise rotates, then blackens the root. RED and BLACK stay in ebx and ebp; the two red-uncle arms share a tail.
// DeleteFixup: called by Remove 0x00C19340 after it unlinks a black node; walks x up while it is a black node other than the root, recolouring and rotating around its sibling.
''')+TI+ROT+'\n'+fix('00c18b20','InsertFixup')+'\n'+fix('00c18c00','DeleteFixup'))
    for a,n,s,line,was in(('00c18ad0','RotateRight',75,'the mirror of RotateLeft 0x00C18A80','it stood as RotateRight_00c18ad0@PKCTRRedblackTree_00c18ad0, and the units of the two fix-ups each defined it again under a class name of their own.'),
     ('00c18b20','InsertFixup',223,'restores the red-black properties after Add 0x00C18E20 has hung the red node x into the tree','the class was named by address (PKCTRRedblackTree_00c18b20), while Add calls it by the name it has now.'),
     ('00c18c00','DeleteFixup',335,'restores the red-black properties after Remove 0x00C19340 has unlinked a black node','no change of name; its unit had copies of the two rotations, which are in the one unit of the four now.')):
        lf='?%s@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z'%n
        add(a,lf,head(a,'PKCTRRedblackTree::%s(PKCTRRedblackNode* x) -- %s'%(n,line),lf,s,NB,was,'// Source: the unit of RotateLeft 0x00C18A80, included below with no code of its own.\n')+inc('00c18a80'))
tree('00c18d50','VisitInOrder(PKCTRRedblackNode* node, void* visitor)','?VisitInOrder@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@PAX@Z',-1,56,'shows the visitor every item of the subtree at node, in order',C%'PKCTRRedblackTree_00c18d50','''void PKCTRRedblackTree::VisitInOrder(PKCTRRedblackNode* node, void* visitor)
{
    while (node != &Sentinel) {
        VisitInOrder(node->Left, visitor);
        static_cast<CVtable_012b1c90*>(visitor)->Visit(&node->Key);
        node = node->Right;
    }
}
''','''// Shape: the right-hand recursion is the loop. The visitor (libpk/PKCTRList.h, table 0x012B1C90) gets the address of the node's item; the parameter is `void*` as in ForEach.
''','#define FABLE_RETAIL_ITEM_ADAPTERS                     // CVtable_012b1c90, the container visitor\n')
tree('00c18d90','FindNth(PKCTRRedblackNode* node, long index, long* counter)','?FindNth@PKCTRRedblackTree@@QAEPAXPAUPKCTRRedblackNode@@JPAJ@Z',-1,86,'the index-th item of the subtree at node in order, counting in *counter; 0 when it has fewer',C%'PKCTRRedblackTree_00c18d90','''void* PKCTRRedblackTree::FindNth(PKCTRRedblackNode* node, long index, long* counter)
{
    if (node == &Sentinel)
        return 0;
    void* key = FindNth(node->Left, index, counter);
    if (key)
        return key;
    if (*counter == index)
        return node->Key;
    ++*counter;
    return FindNth(node->Right, index, counter);
}
''','''// Shape: written fully recursive; VC7.1 turns the right-hand tail call into the loop back to the entry test. The `while` form merges the two exits and differs.
''')
tree('00c18df0','CountNodes(PKCTRRedblackNode* node, long* counter)','?CountNodes@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@PAJ@Z',-1,48,'adds the number of nodes of the subtree at node to *counter',C%'PKCTRRedblackTree_00c18df0','''void PKCTRRedblackTree::CountNodes(PKCTRRedblackNode* node, long* counter)
{
    while (node != &Sentinel) {
        CountNodes(node->Left, counter);
        ++*counter;
        node = node->Right;
    }
}
''','// Shape: the right-hand recursion is the loop.\n')
def search(n,p,eq,lt): return '''void* PKCTRRedblackTree::%s(void* comparator, const void* %s)
{
    const CTypedListBase* list = static_cast<const CTypedListBase*>(comparator);
    PKCTRRedblackNode* node = Root;
    while (node != &Sentinel) {
        if (list->%s(%s, node->Key)) {
            LastFound = node;
            return node->Key;
        }
        if (list->%s(%s, node->Key))
            node = node->Left;
        else
            node = node->Right;
    }
    return 0;
}
'''%(n,p,eq,p,lt,p)
tree('00c19010','FindByKey(void* comparator, const void* key)','?FindByKey@PKCTRRedblackTree@@UAEPAXPAXPBX@Z',8,103,'the item with this key, 0 without one; remembers the node of the hit in LastFound',C%'PKCTRRedblackTree_00c18b20',search('FindByKey','key','IsKeyEqual','IsKeyLess'),'// Shape: the comparator is the list (CTypedListBase, slots 2 and 3).\n')
tree('00c19080','Find(void* comparator, const void* item)','?Find@PKCTRRedblackTree@@UAEPAXPAXPBX@Z',7,102,'the item equal to this one, 0 without one; remembers the node of the hit in LastFound',C%'PKCTRRedblackTree_00c18b20',search('Find','item','IsEqual','IsLess'),'// Shape: the comparator is the list (CTypedListBase, slots 0 and 1).\n')
tree('00c190f0','GetItemByIndex(long index)','?GetItemByIndex@PKCTRRedblackTree@@UAEPAXJ@Z',9,31,'the index-th item in order, 0 when there are fewer','it stood as CVtable_012b2f0c::GetItemByIndex, and called 0x00C18D90 by a second name.','''void* PKCTRRedblackTree::GetItemByIndex(long index)
{
    long counter = 0;
    return FindNth(Root, index, &counter);
}
''')
tree('00c19110','ForEach(void* visitor)','?ForEach@PKCTRRedblackTree@@UAEXPAX@Z',13,17,'shows the visitor every item in order',C%'PKCTRRedblackTree_00c18d50','void PKCTRRedblackTree::ForEach(void* visitor)\n{\n    VisitInOrder(Root, visitor);\n}\n')
tree('00c19130','GetCount()','?GetCount@PKCTRRedblackTree@@UAEJXZ',10,27,'the number of items, counted by a walk over the tree',C%'PKCTRRedblackTree_00c18df0','long PKCTRRedblackTree::GetCount()\n{\n    long count = 0;\n    CountNodes(Root, &count);\n    return count;\n}\n')
def end(n,s): return '''void* PKCTRRedblackTree::%s()
{
    PKCTRRedblackNode* node = Root;
    while (node != &Sentinel) {
        if (node->%s == &Sentinel)
            break;
        node = node->%s;
    }
    if (node != &Sentinel)
        return node->Key;
    return 0;
}
'''%(n,s,s)
tree('00c19150','GetFirst()','?GetFirst@PKCTRRedblackTree@@UAEPAXXZ',11,39,'the smallest item, 0 for an empty tree',C%'PKCTRRedblackTree_00c18b20',end('GetFirst','Left'))
tree('00c19180','GetLast()','?GetLast@PKCTRRedblackTree@@UAEPAXXZ',12,40,'the largest item, 0 for an empty tree',C%'PKCTRRedblackTree_00c18b20',end('GetLast','Right'))
def warn(f,n,m,i): return '\n'.join(' '*i+x if x else x for x in ('''{
    CString line;
    line << ".\\\\%s" << "(" << %dL << ") : " << "%s" << "\\n";
    if (g_pfnAssertHook)
        g_pfnAssertHook(line.m_pchData);
}
CDebugBreak();'''%(f,n,m)).split('\n'))+'\n'
add('00c194f0','??0PKCTRRedblackTree@@QAE@PAUPKCTRAllocator@@@Z',head('00c194f0','PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) -- an empty tree on this node allocator, or on one of its own when it gets none','??0PKCTRRedblackTree@@QAE@PAUPKCTRAllocator@@@Z',268,'it stores the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h, and logs as ".\\\\PKCTRRedblackTree.cpp(35)".',
 'the class was named by address in this row (PKCTRRedblackTree_00c18b20), while the ported callers call it by the header\'s name.','''// Shape: the interface's own table store is dead and dropped; its inline destructor gives the frame EH state 0 (funclets 0x012120D8 and 0x012120E0).
''','/EHsc')+'#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT\n'+CS+TI.rstrip('\n')+'\n#include "engine/CString.h"\n\n'+'''PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator)
    : PAllocator(allocator), POwnedAllocator(0), Root(&Sentinel), LastFound(0)
{
    if (allocator == 0) {
        POwnedAllocator = new PKCTRAllocator;
        if (POwnedAllocator == 0) {
'''+warn('PKCTRRedblackTree.cpp',35,'Error: EMEM',12)+'''        }
        PAllocator = POwnedAllocator;
    }
    Sentinel.Right = &Sentinel;
    Sentinel.Left = &Sentinel;
    Sentinel.Parent = 0;
    Sentinel.Colour = 0;
    Sentinel.Key = 0;
}
''')
arr('00c32130','IsArray()','?IsArray@PKCTRArray@@UAEHXZ',0,6,'an array is one: 1',G%'GetIntMember_00c32130','int PKCTRArray::IsArray()\n{\n    return 1;\n}\n')
arr('00c32140','IsTree()','?IsTree@PKCTRArray@@UAEHXZ',1,3,'an array is no tree: 0',G%'ReturnZero_00c32140','int PKCTRArray::IsTree()\n{\n    return 0;\n}\n')
arr('00c32150','MorphToArray(void* comparator)','?MorphToArray@PKCTRArray@@UAEXPAX@Z',2,3,'it is one already: nothing to do',G%'DoNothing_00c32150','void PKCTRArray::MorphToArray(void* comparator)\n{\n}\n')
arr('00c325e0','GetCount()','?GetCount@PKCTRArray@@UAEJXZ',10,4,'the number of items',G%'GetIntMember_00c325e0','long PKCTRArray::GetCount()\n{\n    return Count;\n}\n')
arr('00c32b80','Reserve(long count)','?Reserve@PKCTRArray@@UAEXJ@Z',4,25,'makes room for count items in all; grows by what is missing','it stood as CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant, a propagated label.','''void PKCTRArray::Reserve(long count)
{
    if ((unsigned long)count <= Capacity)
        return;
    ResizeAllocation(count - Capacity);
}
''','// Shape: the compare is unsigned; ResizeAllocation 0x00C32950 is reached by a tail jump.\n')
AN='it stores the table 0x012B4E80, that of libpk/PKCTRArray.h%s'
add('00c32ba0','??0PKCTRArray@@QAE@I@Z',head('00c32ba0','PKCTRArray::PKCTRArray(unsigned int capacity) -- an empty array with room for capacity items','??0PKCTRArray@@QAE@I@Z',80,AN%'.','it stood as CActionParamString::CActionParamString, a propagated label; PKCTRMorphable (0x00C185B0, 0x00C18870) calls it by the name it has now.','''// Shape: the interface's own table store is dead and dropped; its inline destructor gives the frame EH state 0 (funclet 0x01214276). Reserve 0x00C32B80 is called directly.
''','/EHsc')+'#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT\n#define FABLE_RETAIL_PKCTRARRAY_CTOR\n'+AI+'''PKCTRArray::PKCTRArray(unsigned int capacity)
    : Entries(0), Capacity(0), Count(0)
{
    Reserve(capacity);
}
''')
add('00c32bf0','??1PKCTRArray@@UAE@XZ',head('00c32bf0','PKCTRArray::~PKCTRArray() -- frees the entries; logs an error when items are still in it','??1PKCTRArray@@UAE@XZ',223,AN%', and logs as ".\\\\PKCTRArray.cpp(59)".','it stood as CResourceArray_00c32bf0::~CResourceArray_00c32bf0, named by address, and gave the interface\'s table 0x012B2DB0 a second name.','''// Shape: the interface's inline destructor stores its table at the end; EH state 0 covers the body (funclets 0x01214288 and 0x01214290).
// TU: the unit also emits the array's table and with it the scalar deleting destructor 0x00C32F10, which is an Option S thin row of this one.
''','/EHsc')+'#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT\n'+CS+AI.rstrip('\n')+'\n#include "engine/CString.h"\n\n'+'''PKCTRArray::~PKCTRArray()
{
    if (Count) {
'''+warn('PKCTRArray.cpp',59,'Error: this array collection still has items in it!',8)+'''    }
    if (Entries) {
        operator delete(Entries);
        Entries = 0;
    }
}
''')
add('00c32f10','??_GPKCTRArray@@UAEPAXI@Z',head('00c32f10',"PKCTRArray::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00C32BF0, then operator delete when bit 0 of flags is set",'??_GPKCTRArray@@UAEPAXI@Z',30,ARR%14,'it stood as the hand-written ?VecDel@T@@QAEPAXI@Z. It is the compiler\'s own function, emitted with the table by the unit of the destructor, included below with no code of its own.',flags='/EHsc')+inc('00c32bf0'))
def main():
    headers(); unit()
    p=row('00c17be0'); t=open(p,newline='').read(); i=t.index('class CString { public:'); j=t.index('void PKCTRMorphable::MorphToTree(void* comparator)\n')
    b=t[j:].replace('m_pImplementation','Implementation')
    b=re.sub(r'CString s\(_afxPchNil\);','CString s;',b).replace('g_pfnErrorReport','g_pfnAssertHook').replace('s.m_pBuffer','s.m_pchData').replace('<< 62 <<','<< 62L <<').replace('<< 66 <<','<< 66L <<')
    q=t[:i].rstrip('\n').split('\n'); q=[l for l in q if not re.match(r'(extern )?void\*? __cdecl operator new',l)]
    c='\n'.join(q).rstrip('\n').replace('g_pfnErrorReport 0x0143BB2C','g_pfnAssertHook 0x0143BB2C')
    open(p,'w',newline='').write(c+'\n// Naming (%s): on libpk/PKCTRMorphable.h and libpk/PKCTRRedblackTree.h; its local models called the tree\'s constructor with `class PKCTRAllocator*`, a name that nothing defines.\n'%K+
      '#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23\n#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23\n#include "libpk/PKCTRMorphable.h"\n#include "libpk/PKCTRRedblackTree.h"\n'+CS+'#include "engine/CString.h"\n\nvoid __fastcall MoveAllItems(void* owner, PKCContainer_00c17b70* source, PKCContainer_00c17b70* dest);   // 0x00C17B70\n\n'+b.rstrip('\n')+'\n')
    for a,(l,t) in R.items(): open(row(a),'w',newline='').write(t.replace('slot -1 of the table 0x012B2F0C, that','a helper of the class with the table 0x012B2F0C, that'))
    if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)),'tests.py')):
        import tests; tests.main()
if __name__=='__main__': main()
