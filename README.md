# libfraglyze

A Windows-based NTFS file fragmentation analysis C library.

Built with **C** and **MinGW-w64 GCC**. Safe and non-destructive. No kernel drivers! (tried to build a power-user defragmenter app, but the project abandoned)

_Uses only standard C 11 library functions but based on Windows-specific APIs & NTFS-specific structures._

## Features

- Reports fragment count, file size, sparse/compressed status
- Read-only! **zero risk of data corruption**
- Works on any NTFS file you own
- Exports as a **DLL** with clean C API

## Limitations

- **NTFS only** (FAT32/FAT64 not supported yet)
- Paths must be **< 260 characters**
- Cannot analyze protected system files (by Windows design)

## Explanation

1. What it use: FSCTL_GET_RETRIEVAL_POINTERS, that gets list of physical disk clusters where the target file's data is stored.
2. What it returns: RETRIEVAL_POINTERS_BUFFER, that has structure containing an array of extents.
3. What is extent: a contiguous run of clusters on disk.

For example:

```
File size is:
100 MB
Stored as:
Extent 1: clusters 1000–2000
Extent 2: clusters 5000–6000
Extent 3: clusters 9000–10000
So 3 fragments (heavily fragmented)

Why:
0 extent = empty file.
1 extent = file is contiguous (optimal for HDDs).
> 1 extent = file is fragmented (slower sequential reads on HDDs).
```

## Build

Requires GCC tool. (TDM-GCC, WinLibs-GCC, MSYS2, MingW)

```cmd
mingw32-make
```

Artifacts:

- `libfraglyze.dll`
- `libfraglyze.a` (import library)
- `test.exe` (example in C)

## Usage

For C language:

```c
#include "libfraglyze.h"

FragFileReport report;
FragError err = frag_analyze_file("C:\\myfile.zip", &report);

if (err == FRAG_OK) {
    printf("Fragments: %u\n", report.extent_count);
}
```

For C# language: (64bit)

```cs
using System;
using System.Runtime.InteropServices;

class Program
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
    public static extern int frag_analyze_file(string path, out FragFileReport report);

    public static void Main(string[] args)
    {
        if (args.Length == 0) return;

        int result = frag_analyze_file(args[0], out FragFileReport r);

        if (result == 0)
            Console.WriteLine($"Fragments: {r.extent_count}");
        else
            Console.WriteLine($"Error {result} (WinError 0x{r.win32_error:X})");
    }
}
```

## License

MIT
