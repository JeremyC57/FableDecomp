// CTCShopKeeper::AddNewCustomer(CIntelligentPointer<CThingCreatureBase>) -- remember a customer in the next of three places
// Leaf: ?AddNewCustomer@CTCShopKeeper@@QAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00798D90. Name: FableWin.pdb and Ego_r.pdb.
// Layout: PreviousCustomers +0x1c, CustomerIndex +0x28.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCSHOPKEEPER_CUSTOMER
#define FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CEngineGraphic.h"
#include "engine/CTCShopKeeper.h"
void CTCShopKeeper::AddNewCustomer(CIntelligentPointer<CThingCreatureBase> customer)
{
    PreviousCustomers[CustomerIndex++] = customer;
    if (CustomerIndex == 3)
        CustomerIndex = 0;
}
