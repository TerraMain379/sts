#include "metablocks.h"
#include "metadeclarationblocks.h"


// #define PNAME Sts_MetaNamespaceDeclarationList
// #define PTYPE MUT_WEAK(Sts_MetaNamespaceDeclaration)
// #undef PFREEFUN
// #define BASE_LIST List
// #include "plist.h"
// #undef PNAME
// #undef PTYPE
// #undef BASE_LIST

typedef struct ExtendersResolver_Context {
  Sts_MetaFile* metaFile;
  Sts_MetaNamespaceDeclaration* currNamespace;
  // Sts_MetaNamespaceDeclarationList namespacesBuffer;
} ExtendersResolver_Context;


void ExtendersResolver_all(ExtendersResolver_Context ctx);
void ExtendersResolver_element(ExtendersResolver_Context ctx, Sts_MetaElementDeclaration* elementDec);
void ExtendersResolver_namespace(ExtendersResolver_Context ctx, Sts_MetaNamespaceDeclaration* namespaceDec);
