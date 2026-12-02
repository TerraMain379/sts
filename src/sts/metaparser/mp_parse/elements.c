#include "mp_parse/elements.h"

#include "mp_parse/declarations.h"
#include "mp_parse/utils.h"
#include "metaparser_errors.h"

void Elements_parseRegexLink(Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec) { // TODO: redesign for namespace system
  Iter startIter = Iter_copy(&ctx->iter);
  Utils_Iter_skipChar(ctx, '/');
  Utils_Iter_skipVoid(ctx, false);
  type_errno(String) name = Utils_Iter_readName(ctx);
  if (errno != 0) goto goto_error_readName;
  Utils_Iter_skipVoid(ctx, false);
  Utils_Iter_skipChar(ctx, '"');
  String regex = Utils_Iter_readString(ctx);
  Utils_Iter_skipChar(ctx, '/');

  if (StringMap_contains(&ctx->decFile->regexes, String_toConst(name))) {
    goto goto_error_redefining;
  }
  StringMap_setByOwnKey(&ctx->decFile->regexes, String_toConst(name), regex);
  return;

  goto_error_readName: {
    if (Iter_currChar(&ctx->iter) == '\0') {
      Errors_metaparser_unexpectedEnd(ctx, Source_byIter(
        ConstString_to(ctx->filename),
        &ctx->iter,
        SPD_new1(SPDMode_BACK_CHAR_SHIFT, 1),
        SPD_new1(SPDMode_BACK_CHAR_SHIFT, 1)
      ));
      non_call_return;
    }
    else {
      Errors_metaparser_anotherTokenExpected(ctx, Source_byIter(
        ConstString_to(ctx->filename),
        &ctx->iter,
        SPD_new1(SPDMode_BACK_CHAR_SHIFT, 1),
        SPD_new2(SPDMode_CURR_CHAR)
      ), ViewString_of("<name>"));
      non_call_return;
    }
    return;
  }
  goto_error_redefining: {
    Warnings_metaparser_redefiningRegex(ctx, Source_byIters(
      ConstString_to(ctx->filename),
      &startIter,
      SPD_new2(SPDMode_CURR_CHAR),
      &ctx->iter,
      SPD_new2(SPDMode_CURR_CHAR)
    ), String_to(name));
    return;
  }
}

void Elements_parseSetMainZone(Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec) {
  Iter startIter = Iter_copy(&ctx->iter);
  Iter_nextChar(&ctx->iter);
  Utils_Iter_skipVoid(ctx, false);
  type_errno(Sts_MetaDeclarationValue) nameValue = Utils_Iter_readPath(ctx);
  if (errno != 0) {
    if (Iter_currChar(&ctx->iter) == '\0') {
      Errors_metaparser_unexpectedEnd(ctx, Source_byIter(
        ConstString_to(ctx->filename),
        &ctx->iter,
        SPD_new1(SPDMode_BACK_CHAR_SHIFT, 2),
        SPD_new1(SPDMode_BACK_CHAR_SHIFT, 1)
      ));
      non_call_return;
    }
    else {
      Errors_metaparser_anotherTokenExpected(ctx, Source_byIter(
        ConstString_to(ctx->filename),
        &ctx->iter,
        SPD_new1(SPDMode_BACK_CHAR_SHIFT, 2),
        SPD_new2(SPDMode_CURR_CHAR)
      ), ViewString_of("<name>"));
      non_call_return;
    }
  }
  Utils_Iter_skipChar(ctx, '-');
  Utils_Iter_skipChar(ctx, '-');
  ctx->decFile->mainZone = nameValue;
}

void Elements_parseZone(Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec) {
  Utils_Iter_skipVoid(ctx, false);
  String name = Utils_Iter_readName(ctx);
  Sts_MetaDeclarationValue nameValue = Sts_MetaDeclarationValue_byName1(name, ctx);
  Sts_MetaDeclarationValue_checkForLink(&nameValue, ctx);

  Sts_MetaElementDeclaration elementDec;
  Sts_MetaElementDeclaration_init(&elementDec, nameValue, Sts_MetaElementDeclarationType_ZONE);
  size_t linkNamesInBufferNumber = Declarations_parseDeclarationHead(&elementDec.head, ctx, '(');

  Declarations_parseDeclarations(&elementDec.lineDeclarations, ctx, ')');
  Sts_MetaParser_Context_popLinkNames(ctx, linkNamesInBufferNumber);

  Sts_MetaDeclaration declaration = Sts_MetaDeclaration_byElement(elementDec);
  Sts_MetaDeclarations_add(&namespaceDec->declarations, declaration);
}

void Elements_parseToken(Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec) {
  String name = Utils_Iter_readName(ctx);
  Sts_MetaDeclarationValue nameValue = Sts_MetaDeclarationValue_byName1(name, ctx);
  Sts_MetaDeclarationValue_checkForLink(&nameValue, ctx);

  Sts_MetaElementDeclaration elementDec;
  Sts_MetaElementDeclaration_init(&elementDec, nameValue, Sts_MetaElementDeclarationType_TOKEN);
  size_t linkNamesInBufferNumber = Declarations_parseDeclarationHead(&elementDec.head, ctx, '{');

  Declarations_parseDeclarations(&elementDec.lineDeclarations, ctx, '}');
  Sts_MetaParser_Context_popLinkNames(ctx, linkNamesInBufferNumber);

  Sts_MetaDeclaration declaration = Sts_MetaDeclaration_byElement(elementDec);
  Sts_MetaDeclarations_add(&namespaceDec->declarations, declaration);
}

void Elements_parseGroup(Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec) {
  Iter_nextChar(&ctx->iter);
  Utils_Iter_skipVoid(ctx, false);
  String name = Utils_Iter_readName(ctx);
  Sts_MetaDeclarationValue nameValue = Sts_MetaDeclarationValue_byName1(name, ctx);
  Sts_MetaDeclarationValue_checkForLink(&nameValue, ctx);

  Sts_MetaElementDeclaration elementDec;
  Sts_MetaElementDeclaration_init(&elementDec, nameValue, Sts_MetaElementDeclarationType_GROUP);
  size_t linkNamesInBufferNumber = Declarations_parseDeclarationHead(&elementDec.head, ctx, '(');

  Declarations_parseDeclarations(&elementDec.lineDeclarations, ctx, ')');
  Sts_MetaParser_Context_popLinkNames(ctx, linkNamesInBufferNumber);

  Sts_MetaDeclaration declaration = Sts_MetaDeclaration_byElement(elementDec);
  Sts_MetaDeclarations_add(&namespaceDec->declarations, declaration);
}
