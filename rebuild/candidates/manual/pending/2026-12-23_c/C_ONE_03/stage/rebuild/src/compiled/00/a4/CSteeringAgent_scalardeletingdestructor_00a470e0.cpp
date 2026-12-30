// Leaf: ?CSteeringAgent_scalar_deleting_destructor@@YIPAXPAVCSteeringAgent@@HI@Z
class CSteeringAgent { public: ~CSteeringAgent(); public:
    void* vftable;
};


void operator delete(void*);

void* __fastcall CSteeringAgent_scalar_deleting_destructor(CSteeringAgent* agent, int edx_unused, unsigned int flags)
{
    agent->CSteeringAgent::~CSteeringAgent();
    if (flags & 1)
        operator delete(agent);
    return agent;
}