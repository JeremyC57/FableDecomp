// Leaf: ??1?$CGenericList@VCMsg@@@@QAE@XZ
// Retail 0x00CB0CA0. CMsgThread::m_ThreadQueue in wxutil.cpp. 012173a0 releases the queue at +0x0c in 00cb0f10. Tail jump to CBaseList::~CBaseList at 00cb1890.
class CMsg;
template<class Message> class CGenericList {
public:
    ~CGenericList();
};

// Keep the existing CBaseList destructor binding at 00cb1890.
extern "C" void ForwardTarget_00cb1890();

template<> CGenericList<CMsg>::~CGenericList()
{
    ForwardTarget_00cb1890();
}
