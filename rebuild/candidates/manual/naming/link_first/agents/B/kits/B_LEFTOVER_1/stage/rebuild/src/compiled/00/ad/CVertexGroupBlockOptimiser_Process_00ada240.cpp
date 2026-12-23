// CVertexGroupBlockOptimiser::Process(CVertexGroupBlockList& output, bool exhaustive) -- reset the optimiser state for the input list, seed one empty working block, run AddBlocks from block 0 and append the optimal block list to the output
// Leaf: ?Process@CVertexGroupBlockOptimiser@@QAEXAAVCVertexGroupBlockList@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADA240, 429 bytes, `ret 8`.
// The catalog row says AddBlocksFromOptimisation; the PDB's public ?Process@CVertexGroupBlockOptimiser@@QAEXAAVCVertexGroupBlockList@@_N@Z
// is the (list&, bool) method that drives AddBlocks and copies OptimalBlockList out.
// Callees: list<CVertexGroupBlock>::clear @ 0x00ADC250 (both lists), memmove @ 0x00BFEAE6 (the inlined byte-array clear),
// the byte-array _M_fill_insert @ 0x004676EF, CalcCurrentBlockSegments @ 0x00AD9B20, malloc @ 0x00BFEA0E (map header
// and list node), CArray<unsigned long> copy constructor @ 0x00535470, map copy constructor @ 0x00A96E40,
// ~CVertexGroupBlock @ 0x00A96DA0, the remaining-group count @ 0x00AD8ED0 (const, no arguments), AddBlocks(unsigned long)
// @ 0x00AD9F10, vector<CVertexGroupBlock>::_M_insert_overflow @ 0x00ADCE60 (the inlined CVertexGroupBlockList::AddBlock).
// Layout (retail, STLport containers 12 bytes, lists 4 bytes): InputList +0x00, OptimalBlockList +0x0c, Blocks +0x10,
// CurrentBlock +0x14, RemainingBlocks +0x18 (byte per block), MaxN +0x44, OptimalSize +0x48, Greedy +0x50,
// Iterations +0x54.
// NF75 (round 7, land1117fu q10917): the local CByteArray / CopyTrivial stand-ins of RemainingBlocks are replaced by the shared STLport
//   std::vector<bool> of stlport/fable_containers.h (Ego_r.pdb CVertexGroupBlockOptimiser::RemainingBlocks); the fill-insert call
//   binds ?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z (0x004676EF; was ?_M_fill_insert@CByteArray@@..).
// Callee name: 0x004507A1 is std::_Rb_tree<unsigned long, pair<const unsigned long, long>, ..>::_M_erase (STLport 4.6 _tree.h), called here through a thin
//   declaration of the tree, as in the landed 0x00AD9B20; the row's own map class stays (the shared std::map was tried on that row and does not match).
#include <new>
// NF258 (2026-11-22, L37): the CGroupArray stand-in (CArray<unsigned long>) is replaced by engine/CArray.h CArray<unsigned long> (Ego_r
//   CVertexGroupBlock::Groups; engine/CVertexGroupBlock.h); the STLport vector copy constructor is declaration-only
//   (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY), so CVertexGroupBlock's inline copy binds ??0?$vector@KV?$allocator@K@std@@@std@@QAE@ABV01@@Z
//   at 0x00535470 (the landed self row's spelling). The local CVertexGroupBlock model is HEAD debt (port queued).
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22   // STLport 4.6 insert(pos, n, x) forwarding to _M_fill_insert
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CArray.h"
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int size);   // 0x00BFEAE6
extern "C" void* __cdecl malloc(unsigned int size);            // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                     // 0x00BFEA14

struct __false_type { __false_type() { } };

struct CRbNode {
    unsigned char _M_color;
    CRbNode* _M_parent;
    CRbNode* _M_left;
    CRbNode* _M_right;
};


namespace std {
template <class _Pair> struct _Select1st;
template <class _Tp> struct less;
template <class _Value> struct _Rb_tree_node;
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc> class _Rb_tree {
    friend struct CGroupToIndexMapAccess;
    void _M_erase(_Rb_tree_node<_Value>* x);                   // 0x004507A1 (private, STLport 4.6 _tree.h)
};
struct CGroupToIndexMapAccess {
    typedef pair<const unsigned long, long> value_type;
    typedef _Rb_tree<unsigned long, value_type, _Select1st<value_type>, less<unsigned long>, allocator<value_type> > tree_type;
    static FABLE_FORCEINLINE void Erase(void* tree, void* x) { ((tree_type*)tree)->_M_erase((_Rb_tree_node<value_type>*)x); }
};
}
struct CGroupToIndexMap {                                      // map<unsigned long, long> (STLport _Rb_tree)
    CRbNode* _M_header;
    unsigned long _M_node_count;
    unsigned long _M_key_compare;
    CGroupToIndexMap() : _M_header(0)
    {
        _M_header = (CRbNode*)malloc(sizeof(CRbNode) + 8);
        _M_node_count = 0;
        _M_header->_M_color = 0;
        _M_header->_M_parent = 0;
        _M_header->_M_left = _M_header;
        _M_header->_M_right = _M_header;
    }
    CGroupToIndexMap(const CGroupToIndexMap& other);           // 0x00A96E40
    ~CGroupToIndexMap()
    {
        clear();
        if (_M_header)
            free(_M_header);
    }
    void clear()
    {
        if (_M_node_count != 0) {
            std::CGroupToIndexMapAccess::Erase(this, _M_header->_M_parent);
            _M_header->_M_left = _M_header;
            _M_header->_M_parent = 0;
            _M_header->_M_right = _M_header;
            _M_node_count = 0;
        }
    }
};

class CVertexGroupBlock {
public:
    CArray<unsigned long> Groups;                                          // +0x00
    CGroupToIndexMap GroupToIndexMap;                          // +0x0c
    ~CVertexGroupBlock();                                      // 0x00A96DA0
};


struct CBlockArray {                                           // CArray<CVertexGroupBlock>
    CVertexGroupBlock* _M_start;
    CVertexGroupBlock* _M_finish;
    CVertexGroupBlock* _M_end_of_storage;
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
    void _M_insert_overflow(CVertexGroupBlock* position, const CVertexGroupBlock& x, const __false_type& tag,
                            unsigned long fillLength, bool atEnd);   // 0x00ADCE60
    void push_back(const CVertexGroupBlock& x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) CVertexGroupBlock(x);
            ++_M_finish;
        } else
            _M_insert_overflow(_M_finish, x, __false_type(), 1, true);
    }
};

class CVertexGroupBlockList {
public:
    CBlockArray Blocks;
    void AddBlock(const CVertexGroupBlock& block) { Blocks.push_back(block); }
};

struct CBlockNode {
    CBlockNode* _M_next;
    CBlockNode* _M_prev;
    CVertexGroupBlock _M_data;
};
struct CBlockListIterator {
    CBlockNode* _M_node;
    CBlockListIterator(CBlockNode* node) : _M_node(node) { }
    CBlockListIterator(const CBlockListIterator& other) : _M_node(other._M_node) { }
    CVertexGroupBlock& operator*() const { return _M_node->_M_data; }
    CBlockListIterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator!=(const CBlockListIterator& other) const { return _M_node != other._M_node; }
};
struct CBlockList {                                            // list<CVertexGroupBlock> (STLport, 4 bytes)
    CBlockNode* _M_node;
    CBlockListIterator begin() const { return CBlockListIterator(_M_node->_M_next); }
    CBlockListIterator end() const { return CBlockListIterator(_M_node); }
    CVertexGroupBlock& front() const { return _M_node->_M_next->_M_data; }
    void clear();                                              // 0x00ADC250
    CBlockNode* _M_create_node(const CVertexGroupBlock& x)
    {
        CBlockNode* p = (CBlockNode*)malloc(sizeof(CBlockNode));
        new (&p->_M_data) CVertexGroupBlock(x);
        return p;
    }
    CBlockListIterator insert(CBlockListIterator position, const CVertexGroupBlock& x)
    {
        CBlockNode* tmp = _M_create_node(x);
        CBlockNode* n = position._M_node;
        CBlockNode* prev = n->_M_prev;
        tmp->_M_next = n;
        tmp->_M_prev = prev;
        prev->_M_next = tmp;
        n->_M_prev = tmp;
        return CBlockListIterator(tmp);
    }
    void push_back(const CVertexGroupBlock& x) { insert(end(), x); }
};

class CVertexGroupBlockOptimiser {
public:
    CBlockArray InputList;                                     // +0x00
    CBlockList OptimalBlockList;                               // +0x0c
    CBlockList Blocks;                                         // +0x10
    CVertexGroupBlock* CurrentBlock;                           // +0x14
    std::vector<bool> RemainingBlocks;                         // +0x18 (STLport 4.6 vector<bool>, stlport/fable_containers.h)
    unsigned char _pad24[0x44 - 0x24];
    unsigned long MaxN;                                        // +0x44
    unsigned long OptimalSize;                                 // +0x48
    unsigned long MaxIterations;                               // +0x4c
    bool Greedy;                                               // +0x50
    unsigned long Iterations;                                  // +0x54

    private:
    void CalcCurrentBlockSegments();
    public:
                           // 0x00AD9B20
private:
    unsigned long CountRemainingGroups() const;                // 0x00AD8ED0
public:
    private: void AddBlocks(unsigned long block); public:                       // 0x00AD9F10
    void Process(CVertexGroupBlockList& output, bool exhaustive);
};

void CVertexGroupBlockOptimiser::Process(CVertexGroupBlockList& output, bool exhaustive)
{
    if (InputList.size() == 0)
        return;
    OptimalBlockList.clear();
    RemainingBlocks.clear();
    RemainingBlocks.insert(RemainingBlocks.end(), InputList.size(), true);
    CalcCurrentBlockSegments();
    Blocks.clear();
    {
        CVertexGroupBlock block;
        Blocks.push_back(block);
    }
    CurrentBlock = &Blocks.front();
    unsigned long maxN = MaxN;
    OptimalSize = (CountRemainingGroups() + maxN - 3) / (maxN - 1);
    Greedy = !exhaustive;
    Iterations = 0;
    AddBlocks(0);
    for (CBlockListIterator it = OptimalBlockList.begin(); it != OptimalBlockList.end(); ++it)
        output.AddBlock(*it);
}