#include "metaparser_errors.h"

#include "logger.h"
#include "stringbuilder.h"

#define Context Sts_MetaParser_Context

#define end_err _end_err(ctx)
static void_stop _end_err(Context* ctx) {
  longjmp(ctx->errjmp, 1);
}

void_stop Errors_metaparser_unknownToken(Context* ctx, Source src) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("unknownToken"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = ConstString_ofStack("unknown token"),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_tokenNotAvailableHere(CONTEXT* ctx, Source src, ViewString reason) {
  StringBuilder messageBuilder;
  StringBuilder_init(&messageBuilder);
  StringBuilder_addCharBuffer(&messageBuilder, "token not available here: ");
  StringBuilder_addString(&messageBuilder, reason);

  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("tokenNotAvailableHere"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = String_toConst(StringBuilder_take(&messageBuilder)),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_anotherTokenExpected(Context* ctx, Source src, ViewString expectedToken) {
  StringBuilder message;
  StringBuilder_init(&message);
  StringBuilder_addCharBuffer(&message, "expected token `");
  StringBuilder_addString(&message, expectedToken);
  StringBuilder_addChar(&message, '`');

  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("anotherTokenExpected"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = String_toConst(StringBuilder_take(&message)),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_invalidName(Context* ctx, Source src, ViewString invalidName, ViewString expectedName) {
  StringBuilder message;
  StringBuilder_init(&message);
  StringBuilder_addCharBuffer(&message, "invalid name `");
  StringBuilder_addString(&message, invalidName);
  StringBuilder_addChar(&message, '`');
  if (expectedName.buffer != null) {
    StringBuilder_addCharBuffer(&message, ", expected `");
    StringBuilder_addString(&message, expectedName);
    StringBuilder_addChar(&message, '`');
  }

  ConstStringMap extra;
  ConstStringMap_init(&extra, 1);
  ConstStringMap_set(&extra, ConstString_ofStack("expectedName"), ConstString_copy(expectedName));

  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("invalidName"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = String_toConst(StringBuilder_take(&message)),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = extra,
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = true,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_unexpectedEnd(Context* ctx, Source src) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("unexpectedEnd"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = (ConstString) {0},
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = false,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_cyclicExpanding(Context* ctx, Source src, ViewString zoneName, ViewString expandingZoneName) {
  StringBuilder message;
  StringBuilder_init(&message);
  StringBuilder_addCharBuffer(&message, "cyclic expanding: `");
  StringBuilder_addString(&message, zoneName);
  StringBuilder_addCharBuffer(&message, "` <- `");
  StringBuilder_addString(&message, expandingZoneName);
  StringBuilder_addChar(&message, '`');

  ConstStringMap extra;
  ConstStringMap_init(&extra, 1);
  ConstStringMap_set(&extra, ConstString_ofStack("zoneName"), ConstString_copy(zoneName));
  ConstStringMap_set(&extra, ConstString_ofStack("expandingZoneName"), ConstString_copy(expandingZoneName));

  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("cyclicExpanding"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = String_toConst(StringBuilder_take(&message)),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = extra,
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = true,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_expressionWasAwaitingOperator(Context* ctx, Source srcExpression, Source srcLexem) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("expressionWasAwaitingOperator"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = (ConstString) {0},
    .source = srcLexem,
    .source1 = srcExpression,
    .excerpt = ErrorLogExcerpt_new(srcLexem),
    .excerpt1 = ErrorLogExcerpt_new(srcExpression),
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = false,
      .source = true,
      .source1 = true,
      .excerpt = true,
      .excerpt1 = true,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_expressionWasAwaitingOperand(Context* ctx, Source srcExpression, Source srcLexem) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("expressionWasAwaitingOperand"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = (ConstString) {0},
    .source = srcLexem,
    .source1 = srcExpression,
    .excerpt = ErrorLogExcerpt_new(srcLexem),
    .excerpt1 = ErrorLogExcerpt_new(srcExpression),
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = false,
      .source = true,
      .source1 = true,
      .excerpt = true,
      .excerpt1 = true,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_expressionWasAwaitingSubexpression(CONTEXT* ctx, Source srcExpression, Source srcPrevLexem) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("expressionWasAwaitingSubexpression"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = (ConstString) {0},
    .source = srcPrevLexem,
    .source1 = srcExpression,
    .excerpt = ErrorLogExcerpt_new(srcPrevLexem),
    .excerpt1 = ErrorLogExcerpt_new(srcExpression),
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = false,
      .source = true,
      .source1 = true,
      .excerpt = true,
      .excerpt1 = true,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void_stop Errors_metaparser_emptyExpression(CONTEXT* ctx, Source src) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_ERROR,
    .code = ConstString_ofStack("emptyExpression"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = (ConstString) {0},
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = false,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}

void Warnings_metaparser_unknownToken(CONTEXT* ctx, Source src) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_WARNING,
    .code = ConstString_ofStack("unknownToken"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = ConstString_ofStack("unknown token"),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void Warnings_metaparser_redefiningRegex(CONTEXT* ctx, Source src, ViewString regexName) {
  StringBuilder message;
  StringBuilder_init(&message);
  StringBuilder_addCharBuffer(&message, "redefiningRegex `");
  StringBuilder_addString(&message, regexName);
  StringBuilder_addChar(&message, '`');

  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_WARNING,
    .code = ConstString_ofStack("redefiningRegex"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = String_toConst(StringBuilder_take(&message)),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = false,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
void Warnings_metaparser_redefiningMainZone(CONTEXT* ctx, Source src, ViewString zoneName) {
  ErrorLog elog = (ErrorLog) {
    .severity = ErrorLogSeverity_WARNING,
    .code = ConstString_ofStack("redefiningRegex"),
    .category = ConstString_ofStack("metaparser"),
    .method = (ConstString) {0},
    .message = ConstString_ofStack("unknown token"),
    .source = src,
    .source1 = (Source) {0},
    .excerpt = ErrorLogExcerpt_new(src),
    .excerpt1 = (ErrorLogExcerpt) {0},
    .hint = (ConstString) {0},
    .extra = (ConstStringMap) {0},
    .exist = {
      .method = false,
      .message = true,
      .source = true,
      .source1 = false,
      .excerpt = true,
      .excerpt1 = true,
      .hint = false,
      .extra = false,
    }
  };
  ErrorLog_send(&elog);
  ErrorLog_free(&elog);
  end_err;
}
