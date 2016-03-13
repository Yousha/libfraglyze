// 64bit project.

using System;
using System.Runtime.InteropServices;

sealed class Program
{
   [StructLayout(LayoutKind.Sequential)]
   public struct FragFileReport
   {
      public ulong file_size;
      public uint extent_count;
      public uint is_sparse;
      public uint is_compressed;
      public uint win32_error;
   }

   [DllImport("libfraglyze.dll", CallingConvention = CallingConvention.Cdecl)]
   public static extern int frag_analyze_file(
       [MarshalAs(UnmanagedType.LPStr)] string utf8Path,
       out FragFileReport report
   );

   public static void Main(string[] args)
   {
      if (args.Length != 1)
      {
         Console.WriteLine("Usage: FraglyzeCSharp <file_path>");
         return;
      }

      string path = args[0];
      int result = frag_analyze_file(path, out FragFileReport report);

      if (result != 0)
      {
         Console.WriteLine($"Error: {GetErrorMessage(result)}");
         if (report.win32_error != 0)
            Console.WriteLine($"Win32 Error: 0x{report.win32_error:X}");
         return;
      }

      Console.WriteLine($"File: {path}");
      Console.WriteLine($"Size: {report.file_size} bytes");
      Console.WriteLine($"Fragments: {report.extent_count}");
      Console.WriteLine($"Status: {GetStatus(report.extent_count)}");

      if (report.is_sparse != 0)
         Console.WriteLine("Note: File is SPARSE");

      if (report.is_compressed != 0)
         Console.WriteLine("Note: File is COMPRESSED");
   }

   public static string GetErrorMessage(int errorCode)
   {
      switch (errorCode)
      {
         case 1: return "Invalid argument";
         case 2: return "Path too long";
         case 3: return "File open failed";
         case 4: return "File size query failed";
         case 5: return "Fragmentation query failed";
         case 6: return "Out of memory";
         default: return "Unknown error";
      }
   }

   public static string GetStatus(uint fragments)
   {
      if (fragments <= 1) return "CONTIGUOUS";

      if (fragments < 10) return "MILDLY FRAGMENTED";

      return "HEAVILY FRAGMENTED";
   }
}
