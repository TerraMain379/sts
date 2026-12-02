#include "strings.h"

// #define MAP_NAME ...
// #define MAP_TYPE ...
// #define MAP_NULLV ...
// #define MAP_FREEFUN ...
// #define MAP_TYPEDEFS ...
// #include "gmap.c.h"
// #undef MAP_NAME
// #undef MAP_TYPE
// #undef MAP_NULLV
// #undef MAP_FREEFUN
// #undef MAP_TYPEDEFS

#ifndef GMAP_getHash_PRAGMA_ONCE
  #define GMAP_getHash_PRAGMA_ONCE
  static int GMAP_getHash(const ConstString key) {
    const char* buffer = key.buffer;
    unsigned int hash = 0;
    while (*buffer) {
      hash = hash * 31 + (unsigned char) *buffer;
      buffer++;
    }
    return (int)hash;
  }
#endif

#define ASOC_NAME MAP_NAME
#define ASOC_VALUE_TYPE MAP_TYPE
#define ASOC_VALUE_NULLV MAP_NULLV
#ifdef MAP_FREEFUN
  #define ASOC_VALUE_FREEFUN MAP_FREEFUN
#else
  #undef ASOC_VALUE_FREEFUN
#endif
#define ASOC_KEY_TYPE ConstString
#define ASOC_KEY_NULLV (ConstString) {0}
#define ASOC_KEY_FREEFUN ConstString_free
#define ASOC_KEY_HASHFUN GMAP_getHash
#define ASOC_KEY_EQLSFUN ConstStrings_equals
#define ASOC_KEY_COPYFUN ConstString_copyConstString
#define ASOC_TYPEDEFS MAP_TYPEDEFS
#define ASOC_VALUE_BEFORE_KEY false
#define ASOC_ONLY_2_POW_CAPACITY false
#define ASOC_PREPARE_ELEMENT_IN_BUCKET false
#include "gasoc.c.h"
#undef ASOC_NAME
#undef ASOC_VALUE_TYPE
#undef ASOC_VALUE_NULLV
#undef ASOC_VALUE_FREEFUN
#undef ASOC_KEY_TYPE
#undef ASOC_KEY_NULLV
#undef ASOC_KEY_FREEFUN
#undef ASOC_KEY_HASHFUN
#undef ASOC_KEY_EQLSFUN
#undef ASOC_KEY_COPYFUN
#undef ASOC_TYPEDEFS
#undef ASOC_VALUE_BEFORE_KEY
#undef ASOC_ONLY_2_POW_CAPACITY
#undef ASOC_PREPARE_ELEMENT_IN_BUCKET
