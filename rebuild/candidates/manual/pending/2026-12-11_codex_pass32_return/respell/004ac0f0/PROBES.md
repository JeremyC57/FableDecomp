# STLport range erase

The landed 77-byte range erase calls the templated __copy at 004AA610. Its old local STLport wrapper omitted the assignment opt-in, so its own selectable copy used a 35-byte shallow pointer assignment. The corrected owner instantiates the range erase from the existing shared STLport and CIntelligentPointer headers. The 77-byte leaf, the 60-byte __copy with GetPItem and SetPItem, and the 26-byte smart-pointer assignment all rebind exactly.

The standalone and selected-object fixtures each exercise all 120 ordered half-open ranges for vector lengths zero through seven, including empty, interior, tail and full ranges. They check returned iterator, capacity, resulting values, object destructions and smart-pointer read/write counts. The 00766DD0 integrated fixture selects this erase with the stock resize and component-map lookup.
