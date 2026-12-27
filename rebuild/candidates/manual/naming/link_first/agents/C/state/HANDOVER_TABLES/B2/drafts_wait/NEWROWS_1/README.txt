Drafts of builder D2, 27 Dec 2026; no kit. Base commit in commit.txt. All own functions equal, tests on the rows' own objects pass.
0082cfd0 CThingBuilding::ConstructFromParams (new row, strong, thin row of 0082d920; thing_building.cpp 43 to 45), 0082d920 CThingBuilding::Create (landed),
00778de0 CTCDNavigationSeed::Create (new row; tcd_navigation_seed.cpp 16 to 40), 00778e40 CThing::GetTCDriver<CTCDNavigationSeed> (new row, thin),
007e8870 CTCDCameraPoint::Construct (landed). Asked C for claims on 0082d920 00778e40 007e8980 007e89e0.
A kit has to wait until the owner has decided about the bytes column of NEW_ROWS.tsv; nobody fills it before.
Open for the kit: step 6b, header readers with tests, home_change.py.
