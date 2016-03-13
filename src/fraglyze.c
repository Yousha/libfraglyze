/*
 * Name: libfraglyze
 * Description: A Windows-based NTFS file fragmentation analysis C library.
 * Version: 1.2.5
 * Locale: en_International
 * Last update: 2015
 * Architecture: 64bit
 * API: C11
 * Builder: Make
 * License: MIT
 * Copyright: Copyright (c) 2015 Yousha Aleayoub.
 * Producer: Yousha Aleayoub
 * Maintainer: Yousha Aleayoub
 * Contact: yousha.a@hotmail.com
 * Link: http://yousha.blog.ir
 */

#include "libfraglyze.h"
#include <windows.h>
#include <winioctl.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>

#define MAX_PATH_LOCAL 260

static void set_win32_error(FragFileReport *report, DWORD err)
{
   if (report)
   {
      report->win32_error = err;
   }
}

API FragError frag_analyze_file(const char *utf8_path, FragFileReport *out_report)
{
   // Input validation.
   if (!utf8_path || !out_report)
   {
      return FRAG_ERR_INVALID_ARG;
   }

   if (utf8_path[0] == '\0')
   {
      return FRAG_ERR_INVALID_ARG;
   }

   if (strlen(utf8_path) >= MAX_PATH_LOCAL)
   {
      return FRAG_ERR_PATH_TOO_LONG;
   }

   // Convert UTF-8 path to wide char.
   wchar_t wide_path[MAX_PATH_LOCAL];
   int len = MultiByteToWideChar(CP_UTF8, 0, utf8_path, -1, wide_path, MAX_PATH_LOCAL);

   if (len == 0)
   {
      DWORD err = GetLastError();
      set_win32_error(out_report, err);
      return FRAG_ERR_OPEN;
   }

   // Check file attributes for sparse/compressed.
   DWORD attrs = GetFileAttributesW(wide_path);

   if (attrs == INVALID_FILE_ATTRIBUTES)
   {
      DWORD err = GetLastError();
      set_win32_error(out_report, err);
      return FRAG_ERR_OPEN;
   }

   // Open file.
   HANDLE hFile = CreateFileW(
       wide_path,
       GENERIC_READ,
       FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
       NULL,
       OPEN_EXISTING,
       FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT,
       NULL);

   if (hFile == INVALID_HANDLE_VALUE)
   {
      DWORD err = GetLastError();
      set_win32_error(out_report, err);
      return FRAG_ERR_OPEN;
   }

   // Get file size.
   LARGE_INTEGER size;

   if (!GetFileSizeEx(hFile, &size))
   {
      DWORD err = GetLastError();
      CloseHandle(hFile);
      set_win32_error(out_report, err);
      return FRAG_ERR_FILE_SIZE;
   }

   // Initialize report.
   memset(out_report, 0, sizeof(FragFileReport));
   out_report->is_sparse = (attrs & FILE_ATTRIBUTE_SPARSE_FILE) ? 1 : 0;
   out_report->is_compressed = (attrs & FILE_ATTRIBUTE_COMPRESSED) ? 1 : 0;
   out_report->file_size = size.QuadPart;

   // Handle empty file.
   if (size.QuadPart == 0)
   {
      out_report->extent_count = 0;
      CloseHandle(hFile);
      return FRAG_OK;
   }

   // Query fragmentation with 64KB buffer.
   char buffer[65536];
   STARTING_VCN_INPUT_BUFFER vcn = {0};
   DWORD bytes = 0;
   BOOL ok = DeviceIoControl(
       hFile,
       FSCTL_GET_RETRIEVAL_POINTERS,
       &vcn, sizeof(vcn),
       buffer, sizeof(buffer),
       &bytes,
       NULL);
   DWORD err = GetLastError();
   CloseHandle(hFile);

   if (!ok)
   {
      set_win32_error(out_report, err);
      return FRAG_ERR_IOCTL;
   }

   RETRIEVAL_POINTERS_BUFFER *rpb = (RETRIEVAL_POINTERS_BUFFER *)buffer;
   out_report->extent_count = rpb->ExtentCount;
   return FRAG_OK;
}
