#include "mp_resolve/extendersresolver.h"

typedef enum DeclarationResolveConditionType {
  DeclarationResolveConditionType_NOT_RESOLVED = 0,
  DeclarationResolveConditionType_IN_RESOLVING,
  DeclarationResolveConditionType_RESOLVED,
} DeclarationResolveConditionType;

typedef struct MetaInfo {
  DeclarationResolveConditionType type;
} MetaInfo;

void ExtendersResolver_all(ExtendersResolver_Context ctx) {
  Sts_MetaDeclarations declarations = ctx.currNamespace->declarations;
  for (size_t i = 0; i < declarations.size; i++) {
    Sts_MetaDeclaration* declaration = Sts_MetaDeclarations_get(&declarations, i);
    if (declaration->type == Sts_MetaDeclarationType_ELEMENT) {
      if (!declaration->value.element.head.isGeneric) {
        ExtendersResolver_element(ctx, &declaration->value.element);
      }
    }
    else if (declaration->type == Sts_MetaDeclarationType_NAMESPACE) {
      if (!declaration->value.namespace->head.isGeneric) {
        ExtendersResolver_namespace(ctx, declaration->value.namespace);
      }
    }
  }
}

void ExtendersResolver_element(ExtendersResolver_Context ctx, Sts_MetaElementDeclaration* elementDec) {


}
void ExtendersResolver_namespace(ExtendersResolver_Context ctx, Sts_MetaNamespaceDeclaration* namespaceDec) {


}
