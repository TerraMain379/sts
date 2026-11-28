#include "utils.h"

typedef struct Struct1 {
  int v1;
  char v2;
  float v3;
} Struct1;
void Struct1_free(Struct1 struct1) {
  printf("struct1 free");
}
inline int charhash(char c) {
  return ((int)c + 152) >> 2;
}
inline bool chareql(char c1, char c2) {
  return c1 == c2;
}
inline char charcopy(char c) {
  return c;
}

#define ASOC_NAME Asoc1
#define ASOC_VALUE_TYPE Struct1
#define ASOC_VALUE_NULLV (Struct1) { .v1 = 0, .v2 = '\0', .v3 = 0.0f }
#define ASOC_VALUE_FREEFUN Struct1_free
#define ASOC_KEY_TYPE char
#define ASOC_KEY_NULLV '\0'
#undef ASOC_KEY_FREEFUN
#define ASOC_KEY_HASHFUN charhash
#define ASOC_KEY_EQLSFUN chareql
#define ASOC_KEY_COPYFUN charcopy
#define ASOC_TYPEDEFS true
#undef ASOC_VALUE_BEFORE_KEY
#undef ASOC_ONLY_2_POW_CAPACITY
#undef ASOC_PREPARE_ELEMENT_IN_BUCKET
#include "gasoc.h"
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

// #define ASOC_NAME ...
// #define ASOC_VALUE_TYPE ...
// #define ASOC_VALUE_NULLV ...
// #define ASOC_VALUE_FREEFUN ... [-]
// #define ASOC_KEY_TYPE ...
// #define ASOC_KEY_NULLV ...
// #define ASOC_KEY_FREEFUN ... [-]
// #define ASOC_KEY_HASHFUN ... [-]
// #define ASOC_KEY_EQLSFUN ... [-]
// #define ASOC_KEY_COPYFUN ... [-]
// #define ASOC_TYPEDEFS ... (true/void)
// #define ASOC_VALUE_BEFORE_KEY ... (true/void)
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/void) [-]
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/void) [-]
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN [-]
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV
// #undef ASOC_KEY_FREEFUN [-]
// #undef ASOC_KEY_HASHFUN [-]
// #undef ASOC_KEY_EQLSFUN [-]
// #undef ASOC_KEY_COPYFUN [-]
// #undef ASOC_TYPEDEFS
// #undef ASOC_VALUE_BEFORE_KEY
// #undef ASOC_ONLY_2_POW_CAPACITY [-]
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET [-]

// #define ASOC_NAME ...
// #define ASOC_VALUE_TYPE ...
// #define ASOC_VALUE_NULLV ...
// #define ASOC_VALUE_FREEFUN ... [-]
// #define ASOC_KEY_TYPE ...
// #define ASOC_KEY_NULLV ...
// #define ASOC_KEY_FREEFUN ... [-]
// #define ASOC_KEY_HASHFUN ... [-]
// #define ASOC_KEY_EQLSFUN ... [-]
// #define ASOC_KEY_COPYFUN ... [-]
// #define ASOC_TYPEDEFS ... (true/void)
// #define ASOC_VALUE_BEFORE_KEY ... (true/void)
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/void) [-]
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/void) [-]
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN [-]
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV
// #undef ASOC_KEY_FREEFUN [-]
// #undef ASOC_KEY_HASHFUN [-]
// #undef ASOC_KEY_EQLSFUN [-]
// #undef ASOC_KEY_COPYFUN [-]
// #undef ASOC_TYPEDEFS
// #undef ASOC_VALUE_BEFORE_KEY
// #undef ASOC_ONLY_2_POW_CAPACITY [-]
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET [-]

// #define ASOC_NAME ...
// #define ASOC_VALUE_TYPE ...
// #define ASOC_VALUE_NULLV ...
// #define ASOC_VALUE_FREEFUN ... [-]
// #define ASOC_KEY_TYPE ...
// #define ASOC_KEY_NULLV ...
// #define ASOC_KEY_FREEFUN ... [-]
// #define ASOC_KEY_HASHFUN ... [-]
// #define ASOC_KEY_EQLSFUN ... [-]
// #define ASOC_KEY_COPYFUN ... [-]
// #define ASOC_TYPEDEFS ... (true/void)
// #define ASOC_VALUE_BEFORE_KEY ... (true/void)
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/void) [-]
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/void) [-]
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN [-]
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV
// #undef ASOC_KEY_FREEFUN [-]
// #undef ASOC_KEY_HASHFUN [-]
// #undef ASOC_KEY_EQLSFUN [-]
// #undef ASOC_KEY_COPYFUN [-]
// #undef ASOC_TYPEDEFS
// #undef ASOC_VALUE_BEFORE_KEY
// #undef ASOC_ONLY_2_POW_CAPACITY [-]
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET [-]

// #define ASOC_NAME ...
// #define ASOC_VALUE_TYPE ...
// #define ASOC_VALUE_NULLV ...
// #define ASOC_VALUE_FREEFUN ... [-]
// #define ASOC_KEY_TYPE ...
// #define ASOC_KEY_NULLV ...
// #define ASOC_KEY_FREEFUN ... [-]
// #define ASOC_KEY_HASHFUN ... [-]
// #define ASOC_KEY_EQLSFUN ... [-]
// #define ASOC_KEY_COPYFUN ... [-]
// #define ASOC_TYPEDEFS ... (true/void)
// #define ASOC_VALUE_BEFORE_KEY ... (true/void)
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/void) [-]
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/void) [-]
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN [-]
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV
// #undef ASOC_KEY_FREEFUN [-]
// #undef ASOC_KEY_HASHFUN [-]
// #undef ASOC_KEY_EQLSFUN [-]
// #undef ASOC_KEY_COPYFUN [-]
// #undef ASOC_TYPEDEFS
// #undef ASOC_VALUE_BEFORE_KEY
// #undef ASOC_ONLY_2_POW_CAPACITY [-]
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET [-]
