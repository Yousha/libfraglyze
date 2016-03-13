#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef LIBFRAGLYZE_EXPORTS
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif

  /**
   * Error codes returned by libfraglyze functions.
   * All functions return 0 on success, non-zero on error.
   */
  typedef enum
  {
    FRAG_OK = 0,
    FRAG_ERR_INVALID_ARG,   // NULL path or output pointer.
    FRAG_ERR_PATH_TOO_LONG, // Path exceeds MAX_PATH (260 chars).
    FRAG_ERR_OPEN,          // Failed to open file (Win32 error available).
    FRAG_ERR_FILE_SIZE,     // Failed to query file size.
    FRAG_ERR_IOCTL,         // FSCTL_GET_RETRIEVAL_POINTERS failed.
    FRAG_ERR_MEMORY         // Out of memory.
  } FragError;

  /**
   * Fragmentation analysis report for a single file.
   *
   * Note:
   * - Requires NTFS filesystem.
   */
  typedef struct
  {
    uint64_t file_size;     // File size in bytes.
    uint32_t extent_count;  // Number of fragments.
    uint32_t is_sparse;     // 1 if file has sparse regions.
    uint32_t is_compressed; // 1 if file is NTFS-compressed.
    uint32_t win32_error;   // Last Win32 error code (0 if none).
  } FragFileReport;

  /**
   * Analyze fragmentation of a file.
   *
   * Restrictions:
   * - Path must be < MAX_PATH.
   * - Only works on NTFS volumes.
   */
  API FragError frag_analyze_file(const char *utf8_path, FragFileReport *out_report);

#ifdef __cplusplus
}
#endif
