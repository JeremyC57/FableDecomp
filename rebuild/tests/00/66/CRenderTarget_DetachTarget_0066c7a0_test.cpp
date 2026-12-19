#include <cstdio>
#include <cstring>
// Behaviour test for 0x0066C7A0 CRegionMinimap::ReleaseSurface (links the row object): the CSurface at +0x24 is uninitialised only
// when its PD3DSurface (+0x28) is set.
// CX1 link-first (2026-12-19): rewritten on engine/CRegionMinimap.h, the header the row now uses (the old test called the row's
//   free stand-in over a pad struct); CSurface::Uninitialise is the test's fixture. PassPattern unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DCOORDI_INITIALISE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_GETD3DSURFACE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CREGIONMINIMAP
#define FABLE_RETAIL_CREGIONMINIMAP_POPULATE
#define FABLE_RETAIL_CREGIONMINIMAP_BUILDTGA
#define FABLE_RETAIL_CREGIONMINIMAP_RELEASESURFACE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CRegionMinimap.h"

static const void* g = 0;
void CSurface::Uninitialise() { g = this; }

int main(){
 static double storage[(sizeof(CRegionMinimap) + 7) / 8];
 char* raw = (char*)storage;
 std::memset(storage, 0, sizeof storage);
 ((CRegionMinimap*)raw)->ReleaseSurface(); if(g){ std::printf("0066c7a0_TEST FAIL\n"); return 1;}
 void* surface = (void*)1; std::memcpy(raw + 0x28, &surface, 4);
 ((CRegionMinimap*)raw)->ReleaseSurface(); if(g!=raw+0x24){ std::printf("0066c7a0_TEST FAIL\n"); return 1;}
 std::printf("0066c7a0_TEST PASS\n"); return 0;}
