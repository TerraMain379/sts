#include "utils.h"
#include "allocator.h"

// #define PLIST_NAME ...
// #define PLIST_TYPE ...
// #define PLIST_FREEFUN ...
// #define PLIST_BASE_LIST ...
// #include "plist.c.h"
// #undef PLIST_NAME
// #undef PLIST_TYPE
// #undef PLIST_FREEFUN
// #undef PLIST_BASE_LIST

#define FUNCTION(fun) _FUNCTION(PLIST_NAME, fun)

void FUNCTION(freeElements)(PLIST_NAME* list) {
  #ifdef PLIST_FREEFUN
    for (size_t i = 0; i < list->size; i++) {
      PLIST_FREEFUN(list->array[i]);
      A_free(list->array[i]);
    }
  #endif
}

#undef FUNCTION
