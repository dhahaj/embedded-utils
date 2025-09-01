#ifndef EMBUTIL_LOG_H
#define EMBUTIL_LOG_H

// Set EMLOG_PRINTF to your print fn (e.g., DBG_PRINT) before including.
// Set EMLOG_LEVEL: 0=OFF, 1=ERR, 2=WARN, 3=INFO, 4=DEBUG, 5=TRACE.
#ifndef EMLOG_PRINTF
  #include <stdio.h>
  #define EMLOG_PRINTF printf
#endif

#ifndef EMLOG_LEVEL
  #define EMLOG_LEVEL 3
#endif

// Portable macro plumbing
#define _EML_FILE (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/')+1 : __FILE__)

#if EMLOG_LEVEL >= 1
  #define LOGE(...) do { EMLOG_PRINTF("[E] %s:%d: ", _EML_FILE, __LINE__); EMLOG_PRINTF(__VA_ARGS__); } while (0)
#else
  #define LOGE(...) do {} while (0)
#endif
#if EMLOG_LEVEL >= 2
  #define LOGW(...) do { EMLOG_PRINTF("[W] %s:%d: ", _EML_FILE, __LINE__); EMLOG_PRINTF(__VA_ARGS__); } while (0)
#else
  #define LOGW(...) do {} while (0)
#endif
#if EMLOG_LEVEL >= 3
  #define LOGI(...) do { EMLOG_PRINTF("[I] "); EMLOG_PRINTF(__VA_ARGS__); } while (0)
#else
  #define LOGI(...) do {} while (0)
#endif
#if EMLOG_LEVEL >= 4
  #define LOGD(...) do { EMLOG_PRINTF("[D] "); EMLOG_PRINTF(__VA_ARGS__); } while (0)
#else
  #define LOGD(...) do {} while (0)
#endif
#if EMLOG_LEVEL >= 5
  #define LOGT(...) do { EMLOG_PRINTF("[T] "); EMLOG_PRINTF(__VA_ARGS__); } while (0)
#else
  #define LOGT(...) do {} while (0)
#endif

#endif // EMBUTIL_LOG_H
