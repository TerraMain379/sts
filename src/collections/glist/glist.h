#include "utils.h"
#include "strings.h"

// #define NAME ...
// #define TYPE ...
// #define NULLV ...
// #define FREEFUN ...
// #define TYPEDEFS ...
// #include "glist.h"
// #undef NAME
// #undef TYPE
// #undef NULLV
// #undef FREEFUN
// #undef TYPEDEFS

// logic for generate names for structs
#define LIST_FUNCTION(fun) _FUNCTION(NAME, fun)

#ifdef TYPEDEFS
  typedef struct NAME NAME;
#endif

// glist
struct NAME {
  size_t size;
  size_t capacity;
  OWNER(TYPE*) array;
};

void LIST_FUNCTION(doubleCapacity)(struct NAME* list);

void LIST_FUNCTION(init)(struct NAME* list, size_t capacity);
void LIST_FUNCTION(setCapacity)(struct NAME* list, size_t capacity);
MUT_BORROW(TYPE*) LIST_FUNCTION(add)(struct NAME* list, OWNER(TYPE) value);
void_errno LIST_FUNCTION(insert)(struct NAME* list, OWNER(TYPE) value, size_t index);
type_errno(OWNER(TYPE)) LIST_FUNCTION(set)(struct NAME* list, OWNER(TYPE) value, size_t index);
type_errno(OWNER(TYPE)) LIST_FUNCTION(remove)(struct NAME* list, size_t index);
type_errno(MUT_BORROW(TYPE*)) LIST_FUNCTION(get)(BORROW(struct NAME*) list, size_t index);
void LIST_FUNCTION(freeElements)(struct NAME* list);
void LIST_FUNCTION(free)(struct NAME* list);
void LIST_FUNCTION(delete)(struct NAME* list);

#undef FUNCTION
