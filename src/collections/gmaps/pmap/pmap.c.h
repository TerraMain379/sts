#include "allocator.h"

// #define PNAME ...
// #define PTYPE ... (only pointer)
// #define PFREEFUN ...
// #define BASE_MAP ... (Map / ConstMap)

#define ELEMENT(name) CONCAT(name, element)
#define FUNCTION(fun) _FUNCTION(PNAME, fun)

void FUNCTION(freeElements)(PNAME* map) {
  #ifdef PFREEFUN
    ELEMENT(PNAME)* element = map->first;
    while (element) {
      PFREEFUN(element->value);
      A_free(element->value);
      element = element->next;
    }
  #endif
}

#undef ELEMENT
#undef FUNCTION
