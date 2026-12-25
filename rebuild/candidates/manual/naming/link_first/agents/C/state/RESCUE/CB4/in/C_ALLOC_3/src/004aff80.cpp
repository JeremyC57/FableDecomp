// CQuestManager::RemoveAllBoasts  @ 004aff80

namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc> class _List_base { public:
    void* _M_node;                       // the sentinel node
    void clear();                        // 0x004B8C00 for CQuestManager::CBoast
};
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp, _Alloc> { };
}

class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};  // 0x49d870

class CQuestManager { public:
    class CBoast;
    unsigned char _pad_0x00[0x64];
    unsigned long FrameBoastsLastUpdated;   // +0x64
    std::list<CBoast> Boasts;               // +0x68
    std::list<CBoast> AcceptedBoasts;       // +0x6c
    void RemoveAllBoasts();
};

void CQuestManager::RemoveAllBoasts()
{
    Boasts.clear();
    AcceptedBoasts.clear();
    FrameBoastsLastUpdated = CWorld::GetFrame();
}