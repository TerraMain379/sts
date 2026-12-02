#include "utils.h"

// #define VEC_NAME ...
// #define VEC_VALUE_TYPE ...
// #define VEC_VALUE_NULLV ...
// #define VEC_VALUE_FREEFUN ...
// #define VEC_TYPEDEFS ... (true/false)
// #define VEC_ENABLE_HEAP_ARRAY ... (true/false)
// #define VEC_ENABLE_NO_INCREASE_CAPACITY (true/false)
// #define VEC_INLINE_VALUES ... (0 and bigger)
// #define VEC_START_HEAP_CAPACITY (1 and bigger)
// #define VEC_NEW_HEAP_CAPACITY_FUNCTION (undef for default)
// #include "gvec.h"
// #undef VEC_NAME
// #undef VEC_VALUE_TYPE
// #undef VEC_VALUE_NULLV
// #undef VEC_VALUE_FREEFUN
// #undef VEC_TYPEDEFS
// #undef VEC_ENABLE_HEAP_ARRAY
// #undef VEC_ENABLE_NO_INCREASE_CAPACITY
// #undef VEC_INLINE_VALUES
// #undef VEC_START_HEAP_CAPACITY
// #undef VEC_NEW_HEAP_CAPACITY_FUNCTION

#if VEC_INLINE_VALUES < 1 && !VEC_ENABLE_HEAP_ARRAY
  #error The vector has no length and cannot be extended due to the given configuration.
#endif

#define VEC_FUNCTION(fun) _FUNCTION(VEC_NAME, fun)


#if VEC_TYPEDEFS
  typedef struct VEC_NAME VEC_NAME;
#endif

struct VEC_NAME {
  #if VEC_ENABLE_HEAP_ARRAY
    size_t heapArraySize;
    size_t heapArrayCapacity;
    VEC_VALUE_TYPE* heapArray;
  #endif
  #if VEC_INLINE_VALUES > 0
    size_t inlineArraySize;
    VEC_VALUE_TYPE inlineArray[VEC_INLINE_VALUES];
  #endif
};


#ifdef VEC_ENABLE_HEAP_ARRAY
type_errno(size_t) VEC_FUNCTION(calculateHeapIndex)(size_t index);
#endif

void VEC_FUNCTION(init)(struct VEC_NAME* vec);
#ifdef VEC_ENABLE_HEAP_ARRAY
void VEC_FUNCTION(initByCapacity)(struct VEC_NAME* vec, size_t heapCapacity);
void VEC_FUNCTION(initByHeapArray)(struct VEC_NAME* vec, owner VEC_VALUE_TYPE* array, size_t size, size_t capacity);
void VEC_FUNCTION(initCapacity)(struct VEC_NAME* vec);
void_errno VEC_FUNCTION(setCapacity)(struct VEC_NAME* vec, size_t heapCapacity);
#endif
type_errno(VEC_VALUE_TYPE*) VEC_FUNCTION(getPtr)(struct VEC_NAME* vec, size_t index);
type_errno(VEC_VALUE_TYPE) VEC_FUNCTION(get)(struct VEC_NAME* vec, size_t index);
type_errno(owner VEC_VALUE_TYPE) VEC_FUNCTION(set)(struct VEC_NAME* vec, size_t index, owner VEC_VALUE_TYPE value);
void_errno VEC_FUNCTION(setAndFree)(struct VEC_NAME* vec, size_t index, owner VEC_VALUE_TYPE value);
void_errno VEC_FUNCTION(add)(struct VEC_NAME* vec, owner VEC_VALUE_TYPE value);
void_errno VEC_FUNCTION(insert)(struct VEC_NAME* vec, size_t index, owner VEC_VALUE_TYPE value);
type_errno(owner VEC_VALUE_TYPE) VEC_FUNCTION(remove)(struct VEC_NAME* vec, size_t index);
void_errno VEC_FUNCTION(removeAndFree)(struct VEC_NAME* vec, size_t index);
void VEC_FUNCTION(freeElements)(struct VEC_NAME* vec);
void VEC_FUNCTION(free)(freeowner struct VEC_NAME vec);
void VEC_FUNCTION(delete)(freeowner struct VEC_NAME* vec);

#undef VEC_FUNCTION
