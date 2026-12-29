// CTCCreatureGenerator::AreAllCreaturesAlive() const -- always false in the shipped build
// Leaf: ?AreAllCreaturesAlive@CTCCreatureGenerator@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00749DC0.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_AREALLCREATURESALIVE
#include "engine/CTCCreatureGenerator.h"

bool CTCCreatureGenerator::AreAllCreaturesAlive() const
{
    return false;
}
