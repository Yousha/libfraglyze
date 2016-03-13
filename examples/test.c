#include "libfraglyze.h"
#include <stdio.h>
#include <stdlib.h>

const char *error_string(FragError err)
{
   switch (err)
   {
   case FRAG_OK:
      return "Success";
   case FRAG_ERR_INVALID_ARG:
      return "Invalid argument";
   case FRAG_ERR_PATH_TOO_LONG:
      return "Path too long";
   case FRAG_ERR_OPEN:
      return "File open failed";
   case FRAG_ERR_FILE_SIZE:
      return "File size query failed";
   case FRAG_ERR_IOCTL:
      return "Fragmentation query failed";
   case FRAG_ERR_MEMORY:
      return "Out of memory";
   default:
      return "Unknown error";
   }
}

void print_usage(const char *prog)
{
   fprintf(stderr, "Usage: %s <file_path>\n", prog);
   fprintf(stderr, "Example: %s \"C:\\Windows\\explorer.exe\"\n", prog);
}

int main(int argc, char *argv[])
{
   if (argc != 2)
   {
      print_usage(argv[0]);
      return 1;
   }

   const char *path = argv[1];
   FragFileReport report;
   FragError err = frag_analyze_file(path, &report);

   if (err != FRAG_OK)
   {
      fprintf(stderr, "Error: %s", error_string(err));
      if (report.win32_error)
      {
         fprintf(stderr, " (WinError 0x%lX)", (unsigned long)report.win32_error);
      }
      fprintf(stderr, "\n");
      return 1;
   }

   printf("File: %s\n", path);
   printf("Size: %llu bytes\n", (unsigned long long)report.file_size);
   printf("Fragments: %u\n", report.extent_count);
   printf("Status: %s\n",
          report.extent_count <= 1 ? "CONTIGUOUS" : report.extent_count < 10 ? "MILDLY FRAGMENTED"
                                                                             : "HEAVILY FRAGMENTED");

   if (report.is_sparse)
   {
      printf("Note: File is SPARSE\n");
   }

   if (report.is_compressed)
   {
      printf("Note: File is COMPRESSED\n");
   }

   return 0;
}
