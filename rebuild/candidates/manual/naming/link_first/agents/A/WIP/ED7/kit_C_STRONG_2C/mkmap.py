"""mkmap.py : writes the stage's libpk/PKCTRRedblackMap.h (class template with its bodies) from the landed rows' function texts"""
import os,re,glob
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_STRONG_2C/u/rebuild/include/libpk/'
src=lambda a: re.sub(r'(?m)^//.*$','',open(glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read())
def fn(a,sig):
    t=src(a); i=t.index(sig); return t[i:t.index('\n}',i)+2]
H='''#ifndef FABLE_LIBPK_PKCTRREDBLACKMAP_H
#define FABLE_LIBPK_PKCTRREDBLACKMAP_H
// PKCTRRedblackMap<K, V> -- libpk's second red-black container, from a key to a value. It has no class table and takes its nodes from an allocator. The file
// manager keeps its open files in one (PKCDefaultFileManager +0x20), the only instance in Fable.exe.
// Identity: descriptive names (libpk has no PDB and no RTTI). That it is a class template in a header and no unit of its own: its functions stand in Fable.exe between
//   those of PKCStaticQueue.h and PKCMailbox.h, all after the last ordinary function of PKCDefaultFileManager.cpp (0x00C1AC40). The compiler puts the ordinary functions
//   of a file together and every template or inline function after them. Under /Ob1 in that file, InsertFixup and DeleteFixup come out as in Fable.exe only as templates;
//   as `inline` functions of a class that is no template, or as ordinary functions of the same file, they differ.
// Needs /Ob1, as all of libpk/PKCDefaultFileManager: under /Ob2 the compiler writes the rotations into their callers.
template<class K, class V> struct PKCTRRedblackMapNode {   // 0x18 bytes for a number and a pointer
    PKCTRRedblackMapNode* Left;                            // +0x00
    PKCTRRedblackMapNode* Right;                           // +0x04
    PKCTRRedblackMapNode* Parent;                          // +0x08
    long Colour;                                           // +0x0C
    K Key;                                                 // +0x10
    V Value;                                               // +0x14
};
template<class N> class IMapNodeAllocator {                // class table 0x012B2FC0: two pure slots
public:
    virtual void Free(void* node) = 0;                     // slot 0
    virtual void* Allocate() = 0;                          // slot 1
    void Release(N** node);                                // 0x00C1B1E0: frees the node and clears the pointer
};
template<class N> class CMapNodeAllocator : public IMapNodeAllocator<N> {   // class table 0x012B30EC: nodes from the heap
public:
    virtual void Free(void* node);                         // slot 0: 0x00C1B320
    virtual void* Allocate();                              // slot 1: 0x00C1B330, one node
};
template<class K, class V> class PKCTRRedblackMap {        // 0x24 bytes
public:
    typedef PKCTRRedblackMapNode<K, V> Node;
    enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };
    PKCTRRedblackMap(IMapNodeAllocator<Node>* allocator);  // 0x00C1AE20
    long Find(const K* key, V* value);                     // 0x00C1AE50: 0 found, 3 not there
    long Insert(const K* key, const V* value);             // 0x00C1B720: 0 done, 1 no memory, 2 the key is there already
    long Remove(const K* key);                             // 0x00C1B7D0: 0 done, 3 not there
    void InsertFixup(Node* x);                             // 0x00C1B470
    void DeleteFixup(Node* x);                             // 0x00C1B560
    void RotateLeft(Node* x);                              // 0x00C1B200
    void RotateRight(Node* x);                             // 0x00C1B250
    IMapNodeAllocator<Node>* PAllocator;                   // +0x00
    Node Sentinel;                                         // +0x04, stands for every missing child
    Node* Root;                                            // +0x1C
    Node* LastFound;                                       // +0x20, the node that Find gave last
};

'''
M=[('00c1ae20','PKCTRRedblackMap::PKCTRRedblackMap('),('00c1ae50','long PKCTRRedblackMap::Find'),('00c1b200','void PKCTRRedblackMap::RotateLeft'),('00c1b250','void PKCTRRedblackMap::RotateRight'),
   ('00c1b470','void PKCTRRedblackMap::InsertFixup'),('00c1b560','void PKCTRRedblackMap::DeleteFixup'),('00c1a510','long PKCTRRedblackMap::Insert'),('00c1b7d0','long PKCTRRedblackMap::Remove')]
B=['''template<class N> void IMapNodeAllocator<N>::Release(N** node)
{
    Free(*node);
    *node = 0;
}''','''template<class N> void CMapNodeAllocator<N>::Free(void* node)
{
    ::operator delete(node);
}''','''template<class N> void* CMapNodeAllocator<N>::Allocate()
{
    return ::operator new(sizeof(N));
}''']
for a,s in M:
    t=fn(a,s)
    t=t.replace('PKCTRRedblackNode_00c1ae50','PKCTRRedblackMapNode').replace('CMapNodeAllocator* allocator','IMapNodeAllocator<Node>* allocator').replace('PAllocator->Release((PKCTRRedblackNode**)&y)','PAllocator->Release(&y)')
    t=t.replace('const unsigned long* key','const K* key').replace('void** value','V* value').replace('void* const* value','const V* value').replace('PKCTRRedblackMapNode*','Node*')
    B.append('template<class K, class V> '+t.replace('PKCTRRedblackMap::','PKCTRRedblackMap<K, V>::',1))
open(K+'PKCTRRedblackMap.h','w').write(H+'#ifdef FABLE_RETAIL_PKCTRREDBLACKMAP_BODIES\n// Opt-in: the bodies, for the file that instantiates the map.\n'+'\n\n'.join(B)+'\n#endif\n\n#endif\n')
