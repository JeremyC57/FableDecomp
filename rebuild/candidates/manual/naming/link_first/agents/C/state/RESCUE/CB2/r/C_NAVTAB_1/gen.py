import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K='C_NAVTAB_1'; R=S+'lanes/CB2/r/%s/'%K; W=S+'wt_cb2_h/'
def head(a):
    f=[l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/%s/%s'%(a[:2],a[2:4])],capture_output=True,text=True).stdout.split() if l.endswith(a+'.cpp')][0]
    return f,open(W+f).read()
def cm(a,drop=()):   # head comment lines of the landed row, without those that match drop
    o=[]
    for l in head(a)[1].splitlines():
        if not l.startswith('//'): break
        o.append(l)
    t='\n'.join(o)
    for d in drop:
        n=re.sub(d,'',t,flags=re.S|re.M); assert n!=t,(a,d); t=n
    if a in SELF: t=re.sub(r'(?m)^// Leaf: .*$','// Leaf: '+SELF[a],t) if '// Leaf:' in t else t+'\n// Leaf: '+SELF[a]
    return re.sub(r'\n+','\n',t).strip('\n')+'\n'
SELF={q[0]:q[1] for q in (l.split('\t') for l in open(W+'rebuild/oracles/self_symbols.tsv')) if len(q)>1}
w=lambda a,t: open(R+'e/%s.cpp'%a,'w').write(t)
D=lambda *x:''.join('#define FABLE_RETAIL_%s\n'%i for i in x)
BASE=('C2DVECTOR','C2DBOXF','STLP_VECTOR','CANAVQUADTREENODE','CANAVQUADTREENODE_ORIGINAL_ACCESS','CANAVQUADTREENODE_LOADSLOTS','NAVQUADTREE_BUILD_PASS30')
G=BASE+('CANAVQUADTREENODE_GENERATOR_CTOR',)
def body(a,start): t=head(a)[1]; return t[t.rindex('\n'+start)+1:]
Q=('CNAVQUADTREENODE','CNAVQUADTREENODE_GETLEAF_PASS26','CNAVQUADTREENODE_RTTI_DECLS')
w('00a75c20',cm('00a75c20')+D(*(BASE+Q+('CNAVBLOCKEDQUADTREENODE','CNAVQUADTREE')))+'''#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavQuadTree.h"

'''+body('00a75c20','CNavQuadTreeNode::~CNavQuadTreeNode()'))
LF=('CNAVNAVIGABLELEAFNODE','NAV_BUILD_LEAF_VTABLE_PASS30','CNAVNAVIGABLELEAFNODE_REGION','NAV_LEAF_DTOR_PASS33')
t=body('00a76a80','CNavNavigableLeafNode::~CNavNavigableLeafNode()').replace('CNodeNeighbours*','CSmallVector<const CANavQuadTreeNode*, 8>*')
w('00a76a80',cm('00a76a80')+'''void __cdecl operator delete[](void* p);           // 0x00BFEB1C
void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22
'''+D('STLP_FIND_NOINLINE_BODY','STLP_FIND_RANDOM_DISPATCH','CSMALLVECTOR_RESIZE','CSMALLVECTOR_DTOR_BODY',*(BASE+LF))+'''#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CNavNavigableLeafNode.h"

// Same file: CSmallVector::resize 0x00A7DB10 with the body of its own row; the compiler uses what it knows of it.
template <class T> inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
#pragma auto_inline(off)
template <class T, int N> void CSmallVector<T, N>::resize(long n, const T& fill)
{
    if (n > 0)
    {
        T* next = new T[n];
        for (int i = 0; i < Min(n, size()); ++i)
            next[i] = Start[i];
        int extra = n - Size;
        if (extra <= 0x7fffffff)
        {
            if (extra > 0)
                for (int j = 0; j < n - Size; ++j)
                    next[Size + j] = fill;
            Clear();
            Start = next;
            Size = n;
        }
    }
    else
        Clear();
}
#pragma auto_inline(on)
template <class T> inline void swap(T& a, T& b) { T tmp = a; a = b; b = tmp; }

'''+t+'\n')
t=body('00a772d0','CNavNavigableLeafNode::CNavNavigableLeafNode(const C2DVector& position')
t=t.replace('CRegionList& regions','const std::list<CNavRegion>& regions').replace('level, layer, true, false)','level, layer)').replace('CRegionIterator it','std::list<CNavRegion>::const_iterator it').replace('PRegion = &*it','PRegion = const_cast<CNavRegion*>(&*it)').replace('Neighbours.Data','Neighbours.Start')
U=body('00a76580','CNavQuadTreeNode::CNavQuadTreeNode(const')
U=U.replace('(const C2DVector& p, unsigned char level, unsigned char layer, CAFile& file)','(const C2DVector& pos, unsigned char quad_tree_level, unsigned char nav_layer, CAFile& file)').replace('(p, level, layer)','(pos, quad_tree_level, nav_layer)')
w('00a76370',cm('00a76370')+D('CAFILE','CNAVREGION','STLP_LIST','CSMALLVECTOR_RESIZE','CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR','CNAVBLOCKEDQUADTREENODE',*(BASE+Q+LF))+"""#include "engine/CAFile.h"
#include "engine/CNavRegion.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavNavigableLeafNode.h"

CANavQuadTreeNode::CANavQuadTreeNode(const C2DVector& pos, unsigned char quad_tree_level, unsigned char nav_layer)
    : Position(pos), QuadTreeLevel(quad_tree_level), NavLayer(nav_layer), LeafNode(true), Blocked(false)
{
}

"""+U.rstrip()+"""

inline void advance(std::list<CNavRegion>::const_iterator& it, long n)   // STLport's __advance for a bidirectional iterator
{
    if (n > 0)
        while (n--)
            ++it;
    else
        while (n++)
            --it;
}

CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char quad_tree_level, unsigned char nav_layer)
    : CANavQuadTreeNode(C2DVector(-1.0f, -1.0f), quad_tree_level, nav_layer)
{
    Blocked = true;
}

"""+t+'\n')
h=R+'inc/engine/CNavNavigableLeafNode.h'; t=open(W+'rebuild/include/engine/CNavNavigableLeafNode.h').read()
a='#ifdef FABLE_RETAIL_CSMALLVECTOR_PUSHBACK_OUTOFLINE\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CSMALLVECTOR_DTOR_BODY
    // Opt-in (row 0x00A76A80 ~CNavNavigableLeafNode): the destructor, expanded there, and
    // `Clear` (Ego_r.pdb: void ()), which 0x00A7DB10 `resize` expands too: `delete[]` of Start, then both members cleared (protected).
    // The PDB's non-const `size` and `operator[]` with it.
    ~CSmallVector() { Clear(); }
protected:
    void Clear() { delete[] Start; Start = 0; Size = 0; }
public:
    long size() const { return Size; }
    T& operator[](unsigned long index) { return Start[index]; }
#endif
'''+a); open(h,'w').write(t)
