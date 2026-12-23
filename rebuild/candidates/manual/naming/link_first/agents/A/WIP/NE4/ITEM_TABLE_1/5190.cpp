#include "b2.h"
inline CSingleItemTable::CSingleItemTable() : m_pEntry(0) { }
namespace { CItemTable* Emit() { return new CSingleItemTable; } }
