#include <limits.h>
#include "utils.h"
#include "strings.h"

int hash1fun(const void* key) {
  return (long) key % (INT_MAX / 17);
}
bool eqls1fun(const void* key1, const void* key2) {
  return key1 == key2;
}
void* copy1fun(const void* key) {
  return (void*) key;
}

#define ASOC_NAME StringByPtrAsoc
#define ASOC_VALUE_TYPE String
#define ASOC_VALUE_NULLV (String) {0}
#define ASOC_VALUE_FREEFUN String_free
#define ASOC_KEY_TYPE void*
#define ASOC_KEY_NULLV null
#define ASOC_KEY_FREEFUN String_free
#define ASOC_KEY_HASHFUN hash1fun
#define ASOC_KEY_EQLSFUN eqls1fun
#define ASOC_KEY_COPYFUN copy1fun
#define ASOC_TYPEDEFS true // ... (true/void) [-]
#undef ASOC_VALUE_BEFORE_KEY // ... (true/void) [-]
#undef ASOC_ONLY_2_POW_CAPACITY // ... (true/void)
#undef ASOC_PREPARE_ELEMENT_IN_BUCKET // ... (true/void)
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

#define ASOC_NAME StringByPtrAsoc
#define ASOC_VALUE_TYPE String
#define ASOC_VALUE_NULLV (String) {0}
#define ASOC_VALUE_FREEFUN String_free
#define ASOC_KEY_TYPE void*
#define ASOC_KEY_NULLV null
#undef ASOC_KEY_FREEFUN
#define ASOC_KEY_HASHFUN hash1fun
#define ASOC_KEY_EQLSFUN eqls1fun
#define ASOC_KEY_COPYFUN copy1fun
#define ASOC_TYPEDEFS true // ... (true/void) [-]
#undef ASOC_VALUE_BEFORE_KEY // ... (true/void) [-]
#undef ASOC_ONLY_2_POW_CAPACITY // ... (true/void)
#undef ASOC_PREPARE_ELEMENT_IN_BUCKET // ... (true/void)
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




#define UNROLL_NAME Unroll1
#define UNROLL_VALUE_TYPE String
#define UNROLL_VALUE_NULLV (String) {0}
#define UNROLL_VALUE_FREEFUN String_free
#define UNROLL_TYPEDEFS true
#define UNROLL_CHUNK_SIZE 16
#define UNROLL_COMPACT_FULLNESS_LIMIT 16
#include "gunroll.h"
#undef UNROLL_NAME
#undef UNROLL_VALUE_TYPE
#undef UNROLL_VALUE_NULLV
#undef UNROLL_VALUE_FREEFUN
#undef UNROLL_TYPEDEFS
#undef UNROLL_CHUNK_SIZE
#undef UNROLL_COMPACT_FULLNESS_LIMIT

#define UNROLL_NAME Unroll1
#define UNROLL_VALUE_TYPE String
#define UNROLL_VALUE_NULLV (String) {0}
#define UNROLL_VALUE_FREEFUN String_free
#define UNROLL_TYPEDEFS true
#define UNROLL_CHUNK_SIZE 16
#define UNROLL_COMPACT_FULLNESS_LIMIT 16
#include "gunroll.c.h"
#undef UNROLL_NAME
#undef UNROLL_VALUE_TYPE
#undef UNROLL_VALUE_NULLV
#undef UNROLL_VALUE_FREEFUN
#undef UNROLL_TYPEDEFS
#undef UNROLL_CHUNK_SIZE
#undef UNROLL_COMPACT_FULLNESS_LIMIT


void freeint(int* i) {
  printf("%s%i\n", "free int: ", *i);
}
#define VEC_NAME Name123
#define VEC_VALUE_TYPE int
#define VEC_VALUE_NULLV 0
#define VEC_VALUE_FREEFUN freeint
#define VEC_TYPEDEFS true
#define VEC_ENABLE_HEAP_ARRAY true
#define VEC_INLINE_VALUES 2
#define VEC_START_HEAP_CAPACITY 1
#undef VEC_NEW_CAPACITY_FUNCTION
#include "gvec.h"
#include "gvec.c.h"
#undef VEC_NAME
#undef VEC_VALUE_TYPE
#undef VEC_VALUE_NULLV
#undef VEC_VALUE_FREEFUN
#undef VEC_TYPEDEFS
#undef VEC_INLINE_VALUES
#undef VEC_START_HEAP_CAPACITY
#undef VEC_NEW_HEAP_CAPACITY_FUNCTION

void test_main2() {
  StringByPtrAsoc _asoc;
  StringByPtrAsoc* asoc = &_asoc;
  StringByPtrAsoc_init(asoc, 250);
  StringByPtrAsoc_set(asoc, asoc, String_ofStack("hello world"));
  StringByPtrAsoc_set(asoc, 0x00, String_ofStack("123"));
  #define printff(type, code) printf("%s: %" #type "\n", #code, code);
  printff(s, StringByPtrAsoc_get(asoc, asoc).buffer);
  printff(s, StringByPtrAsoc_get(asoc, (void*) 0x00).buffer);
  printff(zu, StringByPtrAsoc_get(asoc, (void*) 0x05).size);
  printff(zu, StringByPtrAsoc_get(asoc, asoc).size);
  printff(b, StringByPtrAsoc_contains(asoc, asoc));
  printff(b, StringByPtrAsoc_contains(asoc, (void*) 0x00));
  printff(b, StringByPtrAsoc_contains(asoc, (void*) 0x05));
  printff(b, StringByPtrAsoc_contains(asoc, (void*) 0x04));
  printff(b, StringByPtrAsoc_contains(asoc, (void*) 0x06));
  printf("\n\n\n");


  Name123 _vec;
  Name123* vec = &_vec;
  Name123_init(vec);
  printff(zu, _vec.inlineArraySize);
  printff(zu, _vec.heapArraySize);
  Name123_add(vec, 123);
  printff(zu, _vec.inlineArraySize);
  printff(zu, _vec.heapArraySize);
  int ptr = Name123_get(vec, 0);
  printff(i, errno);
  printff(i, ptr);
  ptr = Name123_get(vec, 1);
  Name123_set(vec, 0, Name123_get(vec, 1));
  printff(i, errno);
}
