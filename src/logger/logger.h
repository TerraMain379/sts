#pragma once

#include "sources.h"
#include "prints.h"
#include "conststringmap.h"

#define ERRORLOG_OUTPUT_VERSION 1

typedef enum ErrorLogSeverity {
  ErrorLogSeverity_ERROR,
  ErrorLogSeverity_WARNING,
  ErrorLogSeverity_NOTE,
} ErrorSeverity;
dec_print_json(ErrorSeverity);

typedef struct ErrorLogExcerpt {
  ConstString copy;
  ConstString line;
  long shift;
} ErrorLogExcerpt;
dec_print_json(ErrorLogExcerpt);

ErrorLogExcerpt ErrorLogExcerpt_new(Source source);
void ErrorLogExcerpt_free(ErrorLogExcerpt* excerpt);

typedef struct ErrorLog {
  int v;
  ErrorSeverity severity;
  ConstString code;
  ConstString category;
  ConstString method;
  ConstString message;
  Source source;
  Source source1;
  ErrorLogExcerpt excerpt;
  ErrorLogExcerpt excerpt1;
  ConstString hint;
  ConstStringMap extra;
  int seq;
  struct {
    bool method : 1;
    bool message : 1;
    bool source : 1;
    bool source1 : 1;
    bool excerpt : 1;
    bool excerpt1 : 1;
    bool hint : 1;
    bool extra : 1;
  } exist;
} ErrorLog;
dec_print_json(ErrorLog);

void ErrorLog_init(ErrorLog* errorLog, Source source);
void ErrorLog_free(ErrorLog* errorLog);
void ErrorLog_send(ErrorLog* errorLog);

typedef enum LogType {
  LogType_MESSAGE,
  LogType_ERROR
} LogType;

typedef struct Log {
  LogType type;
  union {
    ConstString message; // valid json value
    ErrorLog errorLog;
  } value;
} Log;

Log Log_byMessage(ConstString message);
Log Log_byErrorLog(owner ErrorLog errorLog);
void Log_send(const Log log);
void Log_free(freeowner Log* log);
void Log_sendMessage(ConstString message);
