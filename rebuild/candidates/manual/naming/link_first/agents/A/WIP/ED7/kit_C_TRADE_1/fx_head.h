// Shared fixture of the tests that run the object of the unit 0x005A04F7 (tc_inventory_trade.cpp, part 1). A test defines ROW and PASS, includes this file and
// gives its cases, what it sets up (Prepare) and the call (Act).
// Every call that leaves the unit goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Calls from one
// function of the unit to another are real. Every text and every piece of memory has to be given back once, and the reference counts of the definitions have to be the
// old ones at the end. Every case runs twice: with other holders of the definitions, and without, so that the last release ends them ("ends def5" in the log).
