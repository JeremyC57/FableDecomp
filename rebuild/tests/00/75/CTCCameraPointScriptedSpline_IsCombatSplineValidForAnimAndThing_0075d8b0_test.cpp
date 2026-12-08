// Behaviour test for 0075d8b0 (CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing(long, const CThing&) const): true only for a combat spline whose valid-animation set holds the index.
#include <cstdio>

class CThing { public: long m_id; };

struct SAnimNode { long m_key; };

struct CLongSetIterator {
    const SAnimNode* m_node;
    bool operator!=(const CLongSetIterator& other) const { return m_node != other.m_node; }
};

class CLongSet { public:                            // set<long> stand-in: end() is the header sentinel
    SAnimNode*    m_head;
    SAnimNode*    m_nodes;
    unsigned long m_size;
    CLongSetIterator find(const long& key) const
    {
        CLongSetIterator it;
        it.m_node = m_head;
        for (unsigned long i = 0; i < m_size; ++i)
            if (m_nodes[i].m_key == key) { it.m_node = &m_nodes[i]; break; }
        return it;
    }
    CLongSetIterator end() const { CLongSetIterator it; it.m_node = m_head; return it; }
};

class CTCCameraPointScriptedSpline { public:
    bool     m_combat;
    CLongSet ValidAnimList;
    bool IsCombatSpline() const { return m_combat; }
    bool IsCombatSplineValidForAnimAndThing(long anim, const CThing&) const
    {
        if (IsCombatSpline()) {
            CLongSetIterator it = ValidAnimList.find(anim);
            if (it != ValidAnimList.end())
                return true;
        }
        return false;
    }
};

int main()
{
    SAnimNode head = { 0 };
    SAnimNode nodes[2] = { { 3 }, { 7 } };
    CThing thing = { 1 };
    CTCCameraPointScriptedSpline s;
    s.m_combat = false; s.ValidAnimList.m_head = &head; s.ValidAnimList.m_nodes = nodes; s.ValidAnimList.m_size = 2;
    bool ok = !s.IsCombatSplineValidForAnimAndThing(7, thing);
    s.m_combat = true;
    ok = ok && s.IsCombatSplineValidForAnimAndThing(7, thing) && s.IsCombatSplineValidForAnimAndThing(3, thing) && !s.IsCombatSplineValidForAnimAndThing(5, thing);
    if (!ok) { std::printf("0075d8b0_TEST FAIL\n"); return 1; }
    std::printf("0075d8b0_TEST PASS\n");
    return 0;
}
