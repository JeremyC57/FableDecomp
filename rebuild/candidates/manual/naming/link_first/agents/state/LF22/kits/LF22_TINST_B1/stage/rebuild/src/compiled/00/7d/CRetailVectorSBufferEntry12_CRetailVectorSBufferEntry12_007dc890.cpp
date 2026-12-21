// public: __thiscall std::vector<class std::vector<class CCard *, class std::allocator<class CCard *>>, class std::allocator<class std::vector<class CCard *, class std::allocator<class CCard *>>>>::~vec
// Leaf: ??1?$vector@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@V?$allocator@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DC890; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x007DCA90 (CTCTavernGameCardBlackjack::~CTCTavernGameCardBlackjack) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ??1CRetailVector_SBufferEntry12@@QAE@XZ.
// Model: the caller 0x007DCA90's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void __cdecl free(void* block);
class CCard;
class CThing;
namespace std {
template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _Tp, class _Alloc> class _Vector_base {
public:
    typedef _Alloc allocator_type;
    ~_Vector_base() {
        if (_M_start != 0)
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
protected:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, allocator_type> _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
};
}
class CTCTavernGameCardBase {                             
public:
    virtual ~CTCTavernGameCardBase();                     
    unsigned char _base[0x314];
};
enum EBlackjackWinStates { BLACKJACK_WIN_STATE_NONE = 0 };
class CTCTavernGameCardBlackjack : public CTCTavernGameCardBase {    
public:
    std::vector<CCard*> DealersCards;                     
    std::vector<std::vector<CCard*> > PlayersCards;       
    std::vector<long> Bets;                               
    std::vector<CCard*>* CurrentPlayerCards;              
    std::vector<CCard*>* CurrentDealingCards;
    CCard* NewlyDealtCard;
    float MostMoneyWon;
    float MoneyWonThisSitting;
    long Answer;
    long CurrentPlayerCardsIndex;
    long CurrentDealingCardsIndex;
    long CurrentPackCardIndex;
    float CurrentBet;
    EBlackjackWinStates WinState;
    bool HasPlayerSplit;
    bool HasPlayerFinishedRound;
    bool HasDealerStartedTakingCards;
    long AmountWonThisRound;
    long NumHandsWonThisRound;
    bool Doubled;
};
template  std::vector<std::vector<CCard *, std::allocator<CCard *> >, std::allocator<std::vector<CCard *, std::allocator<CCard *> > > >::~vector<std::vector<CCard *, std::allocator<CCard *> >, std::allocator<std::vector<CCard *, std::allocator<CCard *> > > >();
