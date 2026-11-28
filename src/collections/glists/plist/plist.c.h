#include "utils.h"
#include "allocator.h"

// #define PNAME ...
// #define PTYPE ...
// #define PFREEFUN ...
// #define BASE_LIST ...

#define FUNCTION(fun) _FUNCTION(PNAME, fun)

void FUNCTION(freeElements)(PNAME* list) {
  #ifdef PFREEFUN
    for (size_t i = 0; i < list->size; i++) {
      PFREEFUN(list->array[i]);
      A_free(list->array[i]);
    }
  #endif
}

#undef FUNCTION
