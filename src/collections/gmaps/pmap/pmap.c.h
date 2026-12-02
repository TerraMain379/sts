#include "utils.h"
#include "allocator.h"

// #define PMAP_NAME ...
// #define PMAP_TYPE ...
// #define PMAP_FREEFUN ...
// #define PMAP_BASE_MAP ...
// #include "pmap.c.h"
// #undef PMAP_NAME
// #undef PMAP_TYPE
// #undef PMAP_FREEFUN
// #undef PMAP_BASE_MAP

#define FUNCTION(fun) _FUNCTION(PMAP_NAME, fun)

void FUNCTION(freeElements)(PMAP_NAME* map) {
  #ifdef PMAP_FREEFUN
    for (size_t i = 0; i < map->capacity; i++) {
      struct CONCAT(PMAP_BASE_MAP, bucket_head)* bucket = &map->array[i];
      struct CONCAT(PMAP_BASE_MAP, element)* element;
      ASOC_BUCKET_HEAD_foreach(PMAP_BASE_MAP, element, bucket) {
        PMAP_FREEFUN(element->value);
        A_free(element->value);
      }
    }
  #endif
}

#undef FUNCTION
