#include <cstdio>

class CTCPerceiveThing { public:
    int aCalls;
    int bCalls;
    bool lastArg;
    int seq;

    void ResetPerceptionVariables() { aCalls++; seq = seq*10 + 1; }
    void BaseOnSetInLimbo(bool a) { bCalls++; lastArg = a; seq = seq*10 + 2; }
    void OnSetInLimbo(bool in_limbo);
};

void CTCPerceiveThing::OnSetInLimbo(bool in_limbo)
{
    this->ResetPerceptionVariables();
    this->BaseOnSetInLimbo(in_limbo);
}

int main() {
    CTCPerceiveThing s = {0,0,false,0};
    s.OnSetInLimbo(true);
    bool ok = (s.aCalls==1) && (s.bCalls==1) && (s.lastArg) && (s.seq==12);
    if (ok) printf("00744f90_TEST PASS\n");
    else printf("FAIL a=%d b=%d seq=%d\n", s.aCalls, s.bCalls, s.seq);
    return 0;
}