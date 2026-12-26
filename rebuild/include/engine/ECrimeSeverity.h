#ifndef FABLE_ENGINE_ECRIMESEVERITY_H
#define FABLE_ENGINE_ECRIMESEVERITY_H
// Ego_r.pdb / FableWin.pdb enum ECrimeSeverity, the global enumeration that CPersistContext::Transfer<ECrimeSeverity> 0x007B45A0 names in its symbol.
// The enumerators are the ones that engine/CTCGuard.h has; do not include both headers with that header's own definition switched on.
enum ECrimeSeverity {
    CRIME_SEVERITY_NONE, CRIME_SEVERITY_MINOR, CRIME_SEVERITY_MODERATE, CRIME_SEVERITY_SERIOUS
};
#endif
