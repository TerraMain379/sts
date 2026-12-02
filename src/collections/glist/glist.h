#include "utils.h"
#include "strings.h"

// #define LIST_NAME ...
// #define LIST_TYPE ...
// #define LIST_NULLV ...
// #define LIST_FREEFUN ...
// #define LIST_LIST_TYPEDEFS ...
// #include "glist.h"
// #undef LIST_NAME
// #undef LIST_TYPE
// #undef LIST_NULLV
// #undef LIST_FREEFUN
// #undef LIST_LIST_TYPEDEFS

// logic for generate names for structs
#define LIST_FUNCTION(fun) _FUNCTION(LIST_NAME, fun)

#ifdef LIST_TYPEDEFS
  typedef struct LIST_NAME LIST_NAME;
#endif

// glist
struct LIST_NAME {
  size_t size;
  size_t capacity;
  LIST_TYPE* array;
};

void LIST_FUNCTION(doubleCapacity)(struct LIST_NAME* list);

void LIST_FUNCTION(init)(struct LIST_NAME* list, size_t capacity);
void LIST_FUNCTION(setCapacity)(struct LIST_NAME* list, size_t capacity);
type_errno(LIST_TYPE*) LIST_FUNCTION(get)(const struct LIST_NAME* list, size_t index);
type_errno(owner LIST_TYPE) LIST_FUNCTION(set)(struct LIST_NAME* list, owner LIST_TYPE value, size_t index);
void LIST_FUNCTION(add)(struct LIST_NAME* list, owner LIST_TYPE value);
void_errno LIST_FUNCTION(insert)(struct LIST_NAME* list, owner LIST_TYPE value, size_t index);
type_errno(owner LIST_TYPE) LIST_FUNCTION(remove)(struct LIST_NAME* list, size_t index);
void_errno LIST_FUNCTION(removeAndFree)(struct LIST_NAME* list, size_t index);
void LIST_FUNCTION(freeElements)(struct LIST_NAME* list);
void LIST_FUNCTION(free)(freeowner struct LIST_NAME* list);
void LIST_FUNCTION(delete)(freeowner struct LIST_NAME* list);

#undef LIST_FUNCTION
