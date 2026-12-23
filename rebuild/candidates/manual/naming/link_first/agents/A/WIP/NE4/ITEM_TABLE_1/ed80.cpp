#include "b2.h"
#pragma inline_depth(0)
namespace { void Destroy(CItem* p) { p->CItem::~CItem(); } }
#pragma inline_depth()
