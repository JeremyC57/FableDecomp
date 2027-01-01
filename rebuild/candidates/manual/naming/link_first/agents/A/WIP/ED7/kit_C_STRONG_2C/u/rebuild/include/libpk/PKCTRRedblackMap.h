#ifndef FABLE_LIBPK_PKCTRREDBLACKMAP_H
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

#ifdef FABLE_RETAIL_PKCTRREDBLACKMAP_BODIES
// Opt-in: the bodies, for the file that instantiates the map.
template<class N> void IMapNodeAllocator<N>::Release(N** node)
{
    Free(*node);
    *node = 0;
}

template<class N> void CMapNodeAllocator<N>::Free(void* node)
{
    ::operator delete(node);
}

template<class N> void* CMapNodeAllocator<N>::Allocate()
{
    return ::operator new(sizeof(N));
}

template<class K, class V> PKCTRRedblackMap<K, V>::PKCTRRedblackMap(IMapNodeAllocator<Node>* allocator)
    : PAllocator(allocator)
{
    Root = &Sentinel;
    LastFound = &Sentinel;
    Sentinel.Left = &Sentinel;
    Sentinel.Right = &Sentinel;
    Sentinel.Parent = 0;
    Sentinel.Colour = 0;
}

template<class K, class V> long PKCTRRedblackMap<K, V>::Find(const K* key, V* value)
{
    Node* node = Root;
    while (node != &Sentinel) {
        if (*key == node->Key) {
            *value = node->Value;
            LastFound = node;
            return 0;
        }
        if (*key < node->Key)
            node = node->Left;
        else
            node = node->Right;
    }
    return 3;
}

template<class K, class V> void PKCTRRedblackMap<K, V>::RotateLeft(Node* x)
{
    Node* y = x->Right;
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

template<class K, class V> void PKCTRRedblackMap<K, V>::RotateRight(Node* x)
{
    Node* y = x->Left;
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

template<class K, class V> void PKCTRRedblackMap<K, V>::InsertFixup(Node* x)
{
    while (x != Root && x->Parent->Colour == PKCTR_RED) {
        if (x->Parent == x->Parent->Parent->Left) {
            Node* y = x->Parent->Parent->Right;
            if (y->Colour == PKCTR_RED) {
                x->Parent->Colour = PKCTR_BLACK;
                y->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                x = x->Parent->Parent;
            } else {
                if (x == x->Parent->Right) {
                    x = x->Parent;
                    RotateLeft(x);
                }
                x->Parent->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                RotateRight(x->Parent->Parent);
            }
        } else {
            Node* y = x->Parent->Parent->Left;
            if (y->Colour == PKCTR_RED) {
                x->Parent->Colour = PKCTR_BLACK;
                y->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                x = x->Parent->Parent;
            } else {
                if (x == x->Parent->Left) {
                    x = x->Parent;
                    RotateRight(x);
                }
                x->Parent->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                RotateLeft(x->Parent->Parent);
            }
        }
    }
    Root->Colour = PKCTR_BLACK;
}

template<class K, class V> void PKCTRRedblackMap<K, V>::DeleteFixup(Node* x)
{
    while (x != Root && x->Colour == PKCTR_BLACK) {
        if (x == x->Parent->Left) {
            Node* w = x->Parent->Right;
            if (w->Colour == PKCTR_RED) {
                w->Colour = PKCTR_BLACK;
                x->Parent->Colour = PKCTR_RED;
                RotateLeft(x->Parent);
                w = x->Parent->Right;
            }
            if (w->Left->Colour == PKCTR_BLACK && w->Right->Colour == PKCTR_BLACK) {
                w->Colour = PKCTR_RED;
                x = x->Parent;
            } else {
                if (w->Right->Colour == PKCTR_BLACK) {
                    w->Left->Colour = PKCTR_BLACK;
                    w->Colour = PKCTR_RED;
                    RotateRight(w);
                    w = x->Parent->Right;
                }
                w->Colour = x->Parent->Colour;
                x->Parent->Colour = PKCTR_BLACK;
                w->Right->Colour = PKCTR_BLACK;
                RotateLeft(x->Parent);
                x = Root;
            }
        } else {
            Node* w = x->Parent->Left;
            if (w->Colour == PKCTR_RED) {
                w->Colour = PKCTR_BLACK;
                x->Parent->Colour = PKCTR_RED;
                RotateRight(x->Parent);
                w = x->Parent->Left;
            }
            if (w->Right->Colour == PKCTR_BLACK && w->Left->Colour == PKCTR_BLACK) {
                w->Colour = PKCTR_RED;
                x = x->Parent;
            } else {
                if (w->Left->Colour == PKCTR_BLACK) {
                    w->Right->Colour = PKCTR_BLACK;
                    w->Colour = PKCTR_RED;
                    RotateLeft(w);
                    w = x->Parent->Left;
                }
                w->Colour = x->Parent->Colour;
                x->Parent->Colour = PKCTR_BLACK;
                w->Left->Colour = PKCTR_BLACK;
                RotateRight(x->Parent);
                x = Root;
            }
        }
    }
    x->Colour = PKCTR_BLACK;
}

template<class K, class V> long PKCTRRedblackMap<K, V>::Insert(const K* key, const V* value)
{
    Node* parent = 0;
    Node* current = Root;
    while (current != &Sentinel) {
        if (*key == current->Key)
            return 2;
        parent = current;
        if (*key < current->Key)
            current = current->Left;
        else
            current = current->Right;
    }
    Node* x = (Node*)PAllocator->Allocate();
    if (x == 0)
        return 1;
    x->Parent = parent;
    x->Left = &Sentinel;
    x->Right = &Sentinel;
    x->Colour = PKCTR_RED;
    x->Key = *key;
    x->Value = *value;
    if (parent) {
        if (*key < parent->Key)
            parent->Left = x;
        else
            parent->Right = x;
    } else {
        Root = x;
    }
    InsertFixup(x);
    LastFound = 0;
    return 0;
}

template<class K, class V> long PKCTRRedblackMap<K, V>::Remove(const K* key)
{
    Node* z;
    if (LastFound != 0 && LastFound->Key == *key) {
        z = LastFound;
    } else {
        z = Root;
        while (z != &Sentinel) {
            if (*key == z->Key)
                break;
            if (*key < z->Key)
                z = z->Left;
            else
                z = z->Right;
        }
        if (z == &Sentinel)
            return 3;
    }
    Node* y;
    if (z->Left == &Sentinel || z->Right == &Sentinel) {
        y = z;
    } else {
        y = z->Right;
        while (y->Left != &Sentinel)
            y = y->Left;
    }
    Node* x;
    if (y->Left != &Sentinel)
        x = y->Left;
    else
        x = y->Right;
    x->Parent = y->Parent;
    if (y->Parent) {
        if (y == y->Parent->Left)
            y->Parent->Left = x;
        else
            y->Parent->Right = x;
    } else {
        Root = x;
    }
    if (y != z) {
        z->Key = y->Key;
        z->Value = y->Value;
    }
    if (y->Colour == PKCTR_BLACK)
        DeleteFixup(x);
    PAllocator->Release(&y);
    LastFound = 0;
    return 0;
}
#endif

#endif
