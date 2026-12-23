#include "base.h"
inline CHashedItem::CHashedItem(unsigned long h) : m_hash(h) { }
namespace { CItem* Emit() { return new CHashedItem(0); } }
