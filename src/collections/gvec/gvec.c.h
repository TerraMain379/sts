#include "utils.h"
#include "allocator.h"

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
// #include "gvec.c.h"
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


#if VEC_ENABLE_HEAP_ARRAY
  static void_errno checkAndIncreaseCapacity(struct VEC_NAME* vec) {
    if (vec->heapArraySize == vec->heapArrayCapacity) {
      #if VEC_ENABLE_NO_INCREASE_CAPACITY
        errno = 1; return;
      #else
        if (vec->heapArrayCapacity == 0) {
          vec->heapArray = A_xloc(sizeof(VEC_VALUE_TYPE) * VEC_START_HEAP_CAPACITY);
          vec->heapArrayCapacity = VEC_START_HEAP_CAPACITY;
        }
        else {
          #ifdef VEC_NEW_HEAP_CAPACITY_FUNCTION
            VEC_FUNCTION(setCapacity)(vec, VEC_NEW_HEAP_CAPACITY_FUNCTION(vec->heapArrayCapacity));
          #else
            VEC_FUNCTION(setCapacity)(vec, vec->heapArrayCapacity << 1);
          #endif
        }
        errno = 0; return;
      #endif
    }
  }
#endif


#ifdef VEC_ENABLE_HEAP_ARRAY
  type_errno(size_t) VEC_FUNCTION(calculateHeapIndex)(size_t index) {
    if (VEC_INLINE_VALUES > index) {
      errno = 1; return 0;
    }
    errno = 0; return index - VEC_INLINE_VALUES;
  }
#endif

void VEC_FUNCTION(init)(struct VEC_NAME* vec) {
  #if VEC_ENABLE_HEAP_ARRAY
    vec->heapArray = null;
    vec->heapArraySize = 0;
    vec->heapArrayCapacity = 0;
  #endif
  #if VEC_INLINE_VALUES > 0
    vec->inlineArraySize = 0;
  #endif
}
#ifdef VEC_ENABLE_HEAP_ARRAY
  void VEC_FUNCTION(initByCapacity)(struct VEC_NAME* vec, size_t heapCapacity) {
    VEC_FUNCTION(init)(vec);
    vec->heapArray = A_xloc(sizeof(VEC_VALUE_TYPE) * heapCapacity);
    vec->heapArrayCapacity = heapCapacity;
  }
  void VEC_FUNCTION(initByHeapArray)(struct VEC_NAME* vec, owner VEC_VALUE_TYPE* array, size_t size, size_t capacity) {
    VEC_FUNCTION(init)(vec);
    vec->heapArray = array;
    vec->heapArraySize = size;
    vec->heapArrayCapacity = capacity;
  }
  void VEC_FUNCTION(initCapacity)(struct VEC_NAME* vec) {
    vec->heapArray = A_xloc(sizeof(VEC_VALUE_TYPE) * VEC_START_HEAP_CAPACITY);
    vec->heapArrayCapacity = VEC_START_HEAP_CAPACITY;
  }

  #if !VEC_ENABLE_NO_INCREASE_CAPACITY
    void_errno VEC_FUNCTION(setCapacity)(struct VEC_NAME* vec, size_t heapCapacity) {
      A_xreloc(vec->heapArray, sizeof(VEC_VALUE_TYPE) * heapCapacity);
      vec->heapArrayCapacity = heapCapacity;
      if (heapCapacity < vec->heapArraySize) {
        vec->heapArraySize = heapCapacity;
        errno = 1; return;
      }
      errno = 0; return;
    }
  #endif
#endif
type_errno(VEC_VALUE_TYPE*) VEC_FUNCTION(getPtr)(struct VEC_NAME* vec, size_t index) {
  #if VEC_INLINE_VALUES > 0
    if (index < VEC_INLINE_VALUES) {
      if (index < vec->inlineArraySize) {
        errno = 0; return &vec->inlineArray[index];
      }
      errno = 1; return null;
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    #if VEC_INLINE_VALUES > 0
      index -= VEC_INLINE_VALUES;
    #endif
    if (index < vec->heapArraySize) {
      errno = 0; return &vec->heapArray[index];
    }
  #endif
  errno = 1; return null;
}
type_errno(VEC_VALUE_TYPE) VEC_FUNCTION(get)(struct VEC_NAME* vec, size_t index) {
  return *VEC_FUNCTION(getPtr)(vec, index);
}
type_errno(owner VEC_VALUE_TYPE) VEC_FUNCTION(set)(struct VEC_NAME* vec, size_t index, owner VEC_VALUE_TYPE value) {
  #if VEC_INLINE_VALUES > 0
    if (index < VEC_INLINE_VALUES) {
      if (index < vec->inlineArraySize) {
        VEC_VALUE_TYPE oldValue = vec->inlineArray[index];
        vec->inlineArray[index] = value;
        errno = 0; return oldValue;
      }
      errno = 1; return VEC_VALUE_NULLV;
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    #if VEC_INLINE_VALUES > 0
      index -= VEC_INLINE_VALUES;
    #endif
    if (index < vec->heapArraySize) {
      VEC_VALUE_TYPE oldValue = vec->heapArray[index];
      vec->heapArray[index] = value;
      errno = 0; return oldValue;
    }
  #endif
  errno = 1; return VEC_VALUE_NULLV;
}
void_errno VEC_FUNCTION(setAndFree)(struct VEC_NAME* vec, size_t index, owner VEC_VALUE_TYPE value) {
  #if VEC_INLINE_VALUES > 0
    if (index < VEC_INLINE_VALUES) {
      if (index < vec->inlineArraySize) {
        #ifdef VEC_VALUE_FREEFUN
          VEC_VALUE_FREEFUN(&vec->inlineArray[index]);
        #endif
        vec->inlineArray[index] = value;
        errno = 0; return;
      }
      errno = 1; return;
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    #if VEC_INLINE_VALUES > 0
      index -= VEC_INLINE_VALUES;
    #endif
    if (index < vec->heapArraySize) {
      #ifdef VEC_VALUE_FREEFUN
        VEC_VALUE_FREEFUN(&vec->heapArray[index]);
      #endif
      vec->heapArray[index] = value;
      errno = 0; return;
    }
  #endif
  errno = 1; return;
}
void_errno VEC_FUNCTION(add)(struct VEC_NAME* vec, owner VEC_VALUE_TYPE value) {
  #if VEC_INLINE_VALUES > 0
    if (vec->inlineArraySize < VEC_INLINE_VALUES) {
      vec->inlineArray[vec->inlineArraySize] = value;
      vec->inlineArraySize++;
      errno = 0; return;
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    checkAndIncreaseCapacity(vec);
    #if VEC_ENABLE_NO_INCREASE_CAPACITY
      if (errno != 0) return;
    #endif
    if (errno)
    vec->heapArray[vec->heapArraySize] = value;
    vec->heapArraySize++;
    errno = 0; return;
  #else
    errno = 1; return;
  #endif
}
void_errno VEC_FUNCTION(insert)(struct VEC_NAME* vec, size_t index, owner VEC_VALUE_TYPE value) {
  #if VEC_INLINE_VALUES > 0
    if (index < VEC_INLINE_VALUES) {
      if (vec->inlineArraySize == VEC_INLINE_VALUES) {
        #if VEC_ENABLE_HEAP_ARRAY
          checkAndIncreaseCapacity(vec);
          #if VEC_ENABLE_NO_INCREASE_CAPACITY
            if (errno != 0) return;
          #endif
          Utils_insert(vec->heapArray, 0, vec->heapArraySize, vec->inlineArray[VEC_INLINE_VALUES-1]);
          vec->heapArraySize++;
          Utils_insert(vec->inlineArray, index, VEC_INLINE_VALUES-1, value);
          errno = 0; return;
        #else
          errno = 1; return;
        #endif
      }
      else {
        if (index < vec->inlineArraySize) {
          Utils_insert(vec->inlineArray, index, vec->inlineArraySize, value);
          vec->inlineArraySize++;
          errno = 0; return;
        }
        else if (index == vec->inlineArraySize) {
          vec->inlineArray[vec->inlineArraySize] = value;
          vec->inlineArraySize++;
          errno = 0; return;
        }
        errno = 1; return;
      }
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    #if VEC_INLINE_VALUES > 0
      if (vec->inlineArraySize != VEC_INLINE_VALUES && index >= VEC_INLINE_VALUES) {
        errno = 1; return;
      }
      index -= VEC_INLINE_VALUES;
    #endif
    if (index < vec->heapArraySize) {
      checkAndIncreaseCapacity(vec);
      #if VEC_ENABLE_NO_INCREASE_CAPACITY
        if (errno != 0) return;
      #endif
      Utils_insert(vec->heapArray, index, vec->heapArraySize, value);
      vec->heapArraySize++;
      errno = 0; return;
    }
    else if (index == vec->heapArraySize) {
      checkAndIncreaseCapacity(vec);
      #if VEC_ENABLE_NO_INCREASE_CAPACITY
        if (errno != 0) return;
      #endif
      vec->heapArray[vec->heapArraySize] = value;
      vec->heapArraySize++;
      errno = 0; return;
    }
  #endif
  errno = 1; return;
}
type_errno(owner VEC_VALUE_TYPE) VEC_FUNCTION(remove)(struct VEC_NAME* vec, size_t index) {
  #if VEC_INLINE_VALUES > 0
    if (index < VEC_INLINE_VALUES) {
      if (index < vec->inlineArraySize) {
        VEC_VALUE_TYPE oldValue = vec->inlineArray[index];
        Utils_remove(vec->inlineArray, index, vec->inlineArraySize);

        #if VEC_ENABLE_HEAP_ARRAY
          if (vec->inlineArraySize == VEC_INLINE_VALUES && vec->heapArraySize > 0) {
            vec->inlineArray[VEC_INLINE_VALUES-1] = vec->heapArray[0];
            Utils_remove(vec->heapArray, 0, vec->heapArraySize);
            vec->heapArraySize--;
          }
          else vec->inlineArraySize--;
        #else
          vec->inlineArraySize--;
        #endif

        errno = 0; return oldValue;
      }
      errno = 1; return VEC_VALUE_NULLV;
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    #if VEC_INLINE_VALUES > 0
      index -= VEC_INLINE_VALUES;
    #endif
    if (index < vec->heapArraySize) {
      VEC_VALUE_TYPE oldValue = vec->heapArray[index];
      Utils_remove(vec->heapArray, index, vec->heapArraySize);
      vec->heapArraySize--;
      errno = 0; return oldValue;
    }
  #endif
  errno = 1; return VEC_VALUE_NULLV;
}
void_errno VEC_FUNCTION(removeAndFree)(struct VEC_NAME* vec, size_t index) {
  #if VEC_INLINE_VALUES > 0
    if (index < VEC_INLINE_VALUES) {
      if (index < vec->inlineArraySize) {
        #ifdef VEC_VALUE_FREEFUN
          VEC_VALUE_FREEFUN(&vec->inlineArray[index]);
        #endif
        Utils_remove(vec->inlineArray, index, vec->inlineArraySize);

        #if VEC_ENABLE_HEAP_ARRAY
          if (vec->inlineArraySize == VEC_INLINE_VALUES && vec->heapArraySize > 0) {
            vec->inlineArray[VEC_INLINE_VALUES-1] = vec->heapArray[0];
            Utils_remove(vec->heapArray, 0, vec->heapArraySize);
            vec->heapArraySize--;
          }
          else vec->inlineArraySize--;
        #else
          vec->inlineArraySize--;
        #endif

        errno = 0; return;
      }
      errno = 1; return;
    }
  #endif
  #if VEC_ENABLE_HEAP_ARRAY
    #if VEC_INLINE_VALUES > 0
      index -= VEC_INLINE_VALUES;
    #endif
    if (index < vec->heapArraySize) {
      #ifdef VEC_VALUE_FREEFUN
        VEC_VALUE_FREEFUN(&vec->heapArray[index]);
      #endif
      Utils_remove(vec->heapArray, index, vec->heapArraySize);
      vec->heapArraySize--;
      errno = 0; return;
    }
  #endif
  errno = 1; return;
}
void VEC_FUNCTION(freeElements)(struct VEC_NAME* vec) {
  #ifdef VEC_VALUE_FREEFUN
    #if VEC_INLINE_VALUES > 0
      for (size_t i = 0; i < vec->inlineArraySize; i++) {
        VEC_VALUE_FREEFUN(&vec->inlineArray[i]);
      }
    #endif
    #if VEC_ENABLE_HEAP_ARRAY
      for (size_t i = 0; i < vec->heapArraySize; i++) {
        VEC_VALUE_FREEFUN(&vec->heapArray[i]);
      }
    #endif
  #endif
}
void VEC_FUNCTION(free)(freeowner struct VEC_NAME vec) {
  #if VEC_ENABLE_HEAP_ARRAY
    A_free(vec.heapArray);
  #endif
}
void VEC_FUNCTION(delete)(freeowner struct VEC_NAME* vec) {
  #if VEC_ENABLE_HEAP_ARRAY
    A_free(vec->heapArray);
    vec->heapArraySize = 0;
    vec->heapArrayCapacity = 0;
    vec->heapArray = null;
  #endif
  #if VEC_INLINE_VALUES > 0
    vec->inlineArraySize = 0;
  #endif
}
