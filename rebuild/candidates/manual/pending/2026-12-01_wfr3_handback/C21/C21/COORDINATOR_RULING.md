# Coordinator note (2026-12-02): C21

- 0x009AD410 keeps the row-local CSymbolMapPointer text `CSymbolMap* Object` unchanged; its pointee is now engine/CSymbolMap.h. That is the callee-class port (precedent C06), not an owner retype like the withdrawn u4. Lands.
