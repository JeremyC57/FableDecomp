// Behaviour test for 0x0041C580 NUISystem::CObserver::SetPreventObserving: the flag lands in PreventObservation (+0x10) (host model)
#include <stdio.h>
#include <stddef.h>
struct ObserverModel {
    void* vftable; unsigned char EventsToObserve[12]; bool PreventObservation;
    void SetPreventObserving(bool prevent) { PreventObservation = prevent; }
};
int main(void)
{
    ObserverModel o; o.PreventObservation = false;
    o.SetPreventObserving(true);
    if (offsetof(ObserverModel, PreventObservation) != 0x10 || !o.PreventObservation) { printf("FAIL_0041c580\n"); return 1; }
    o.SetPreventObserving(false);
    if (o.PreventObservation) { printf("FAIL_0041c580\n"); return 1; }
    printf("PASS_0041c580\n");
    return 0;
}
