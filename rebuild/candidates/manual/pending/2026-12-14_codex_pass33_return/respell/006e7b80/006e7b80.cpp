// Leaf: ??1CScriptGameResourceObjectMovieBase@@UAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"

// Fidelity: scaffolding, not retail. A constructor or destructor has no
// address-of expression. Request the member directly in an unselected function.
namespace {
typedef CScriptGameResourceObjectMovieBase Movie;
void DestroyMovie(Movie* movie) { movie->Movie::~Movie(); }
}
