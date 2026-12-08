// Behaviour test for CWorldMap::PopulateRegionWithVillagers (0x00502E90), modelled on the matched source: weight normalisation, the
// under-represented-sex pick of CreateRelevantPersonAndUpdateStats, the house fill (a woman, a man, a child while spaces remain), the
// couple / parent pairing of each home, and the dummy-villager kind for the empty houses (largest shortfall; zero weight = -1000).
#include <cstdio>
#include <vector>

enum Kind { NONE = 0, MALE = 1, FEMALE = 2, CHILD = 3 };

// CreateRelevantPersonAndUpdateStats: male when men are under their share (num_men * fw < num_women * mw), else female; falls back
// to the other sex when the preferred def index is 0.
static Kind PickSex(long num_men, long num_women, float mw, float fw, long male_def, long female_def)
{
    if (num_men * fw < num_women * mw) return male_def ? MALE : (female_def ? FEMALE : NONE);
    return female_def ? FEMALE : (male_def ? MALE : NONE);
}

// Segment 14: fill one house of `spaces` free places from the backs of the three lists, woman first.
static void FillHouse(int spaces, std::vector<int>& women, std::vector<int>& men, std::vector<int>& children, std::vector<int>& home)
{
    while (spaces && (women.size() || men.size() || children.size())) {
        if (spaces && women.size()) { home.push_back(women.back()); women.pop_back(); spaces--; }
        if (spaces && men.size()) { home.push_back(men.back()); men.pop_back(); spaces--; }
        if (spaces && children.size()) { home.push_back(children.back()); children.pop_back(); spaces--; }
    }
}

struct Person { Kind sex; bool adult; int spouse; int father, mother; };

// Segment 16: pair single adults of one home in order; children without parents get the last couple.
static void PairHome(std::vector<Person>& p)
{
    int wife = -1, husband = -1, dad = -1, mum = -1;   // plooking_for_wife / plooking_for_husband / plast_dad / plast_mum
    for (int i = 0; i < (int)p.size(); ++i) {
        if (!p[i].adult) continue;
        if (p[i].sex == MALE && p[i].spouse < 0) {
            if (husband >= 0) { p[husband].spouse = i; p[i].spouse = husband; dad = i; mum = husband; husband = -1; }
            else wife = i;
        } else if (p[i].sex == FEMALE && p[i].spouse < 0) {
            if (wife >= 0) { p[wife].spouse = i; p[i].spouse = wife; dad = wife; mum = i; wife = -1; }
            else husband = i;
        }
    }
    if (mum >= 0 || dad >= 0)
        for (int i = 0; i < (int)p.size(); ++i)
            if (!p[i].adult && p[i].father < 0 && p[i].mother < 0) {
                if (dad >= 0) p[i].father = dad;
                if (mum >= 0) p[i].mother = mum;
            }
}

// Segment 18: which kind of dummy villager an empty house gets next.
static Kind DummyKind(int total, float mw, float fw, float cw, long men, long women, long children)
{
    float males_left = total * mw - men, females_left = total * fw - women, children_left = total * cw - children;
    if (mw == 0.0f) males_left = -1000.0f;
    if (fw == 0.0f) females_left = -1000.0f;
    if (cw == 0.0f) children_left = -1000.0f;
    if (males_left > females_left && males_left > children_left) return MALE;
    if (females_left > children_left) return FEMALE;
    return CHILD;
}

int main()
{
    bool ok = false;
    // Normalised weights (total_weight = m + f + c; each divided by it).
    float m = 2.0f, f = 1.0f, c = 1.0f, t = m + f + c; m /= t; f /= t; c /= t;
    // Sex pick.
    bool sexOk = PickSex(1, 1, 0.5f, 0.25f, 10, 20) == MALE && PickSex(2, 0, 0.5f, 0.25f, 10, 20) == FEMALE &&
                 PickSex(0, 3, 0.5f, 0.5f, 0, 20) == FEMALE && PickSex(5, 0, 0.5f, 0.5f, 10, 0) == MALE;
    // House fill: 4 spaces, two women, one man, three children -> W2 M1 C3 W1.
    std::vector<int> w, mm, ch, home; w.push_back(1); w.push_back(2); mm.push_back(11); ch.push_back(21); ch.push_back(22); ch.push_back(23);
    FillHouse(4, w, mm, ch, home);
    bool fillOk = home.size() == 4 && home[0] == 2 && home[1] == 11 && home[2] == 23 && home[3] == 1 && ch.size() == 2 && w.empty();
    // Pairing: woman, man, child -> couple (dad = man, mum = woman), child gets both.
    std::vector<Person> p(3);
    p[0].sex = FEMALE; p[0].adult = true; p[1].sex = MALE; p[1].adult = true; p[2].sex = MALE; p[2].adult = false;
    for (int i = 0; i < 3; ++i) { p[i].spouse = -1; p[i].father = -1; p[i].mother = -1; }
    PairHome(p);
    bool pairOk = p[0].spouse == 1 && p[1].spouse == 0 && p[2].father == 1 && p[2].mother == 0;
    // Dummy kinds.
    bool dummyOk = DummyKind(10, 0.5f, 0.25f, 0.25f, 0, 0, 0) == MALE && DummyKind(10, 0.5f, 0.25f, 0.25f, 5, 0, 1) == FEMALE &&
                   DummyKind(10, 0.5f, 0.25f, 0.25f, 5, 3, 0) == CHILD && DummyKind(10, 0.0f, 0.5f, 0.5f, 0, 5, 4) == CHILD;
    ok = m == 0.5f && f == 0.25f && c == 0.25f && sexOk && fillOk && pairOk && dummyOk;
    if (ok) printf("00502e90_TEST PASS\n"); else printf("00502e90_TEST FAIL %d %d %d %d\n", sexOk, fillOk, pairOk, dummyOk);
    return ok ? 0 : 1;
}