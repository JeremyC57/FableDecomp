// CNavigatorFlyer::GetCurrentDestination() const: vftable slot of CNavigatorFlyer (retail RTTI); returns DestinationPos (+0x24).
// Leaf: ?GetCurrentDestination@CNavigatorFlyer@@UBEABVC3DVector@@XZ
// Naming (PLAN5 agent A, E3): was a local stand-in class returning &this[+0x24]; now the engine header's retail class (FABLE_RETAIL_CNAVIGATORFLYER).
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORFLYER
#define FABLE_RETAIL_C2DVECTOR
#include <vector>
#include <utility>
#include "engine/C2DVector.h"
#include "engine/CNavigatorFlyer.h"
const C3DVector& CNavigatorFlyer::GetCurrentDestination() const { return DestinationPos; }
