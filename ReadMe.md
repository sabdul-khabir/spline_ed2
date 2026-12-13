========================================================================
#       Al's Spline Editor (spline_ed2)
========================================================================

A Win32 / OpenGL MDI editor for 3D B-spline camera paths: 3D, front, top
and left views, path editing, sky dome/box, and .3ds/.obj scenery models.

The original Al's Spline Editor is available at [https://www.alsprogrammingresource.com/apps.html](https://www.alsprogrammingresource.com/apps.html)

My original reworking is available at [https://www.sabdulkhabir.com/project_3.html](https://www.sabdulkhabir.com/project_3.html)
<img width="1024" height="768" alt="spline_ed2" src="https://github.com/user-attachments/assets/cdad0fee-17d6-4be4-a0cc-6429cdb6cdc1" />

This is a robot update of my original reworking.

------------------------------------------------------------------------
Building
------------------------------------------------------------------------
Open spline_ed2.sln in Visual Studio 2022 (workload "Desktop development
with C++": MSVC v143 toolset and a Windows 10/11 SDK). No third-party
libraries are needed and MFC is not required.

Configurations: Debug / Release for x64 and x86 (Win32).
Output:         bin\<Platform>\<Configuration>\spline_ed2.exe
Intermediates:  obj\<Platform>\<Configuration>\

The data files the program loads at run time (assets\*.obj, *.tga,
roman.glf, sky.PNG, plus sky.bmp and the sample geoball4.3ds) are copied
next to the .exe on every build, and the debugger starts the program in
that folder, so F5 works without further setup. The program also looks
for its data files in the folder that holds the .exe, so it can be
started from anywhere.

From a Developer Command Prompt:
    msbuild spline_ed2.sln /p:Configuration=Release /p:Platform=x64

------------------------------------------------------------------------
Upgrade notes (Visual C++ 6.0 -> Visual Studio 2022)
------------------------------------------------------------------------
Project
  * spline_ed2.dsw (whose .dsp was missing) replaced by spline_ed2.sln /
    spline_ed2.vcxproj: v143 toolset, C++17, conformance mode (/permissive-),
    SDL checks, /utf-8, x86 and x64.
  * Script1.rc includes the SDK's winres.h instead of MFC's afxres.h.
  * Unused AppWizard and dead files removed (StdAfx.*, COBJLIST.CPP, which
    duplicated COBJLIST.H and did not compile, qvector.h, tll.h,
    sys_hdr.h). The untouched original sources are the first commit in
    this repository (and in _vc6_original_backup.zip, which is not tracked).

Libraries / APIs
  * DevIL (il.h/ilu.h, not shipped with the project and unmaintained)
    replaced by imageload.cpp: Windows Imaging Component for
    BMP/PNG/JPEG/GIF/TIFF plus a built-in Targa reader. Rows come back in
    the same order DevIL delivered them, so textures map onto models as
    before.
  * Common Controls 6 (current visual styles); InitCommonControlsEx;
    the deprecated CreateStatusWindow replaced by CreateWindowEx.
  * Frame timing uses QueryPerformanceCounter instead of timeGetTime;
    spline animation time is kept relative to program start (absolute
    GetTickCount values lost precision as floats on long-running PCs).
  * Deprecated/unsafe CRT calls (sprintf, strcpy, strcat, strtok, itoa,
    fcvt, fscanf, getenv, _splitpath, _makepath, flushall, ...) replaced
    by their bounded/secure forms.
  * qvector replaced by std::vector; mesh arrays are owned by
    std::unique_ptr, so models no longer leak their geometry.
  * OpenGL 1.1 fixed-function rendering and GLU are unchanged. They are
    legacy but still supported on Windows; moving to modern OpenGL would
    be a rewrite of the renderer.

64-bit fixes
  * Dialog/hook procedures use INT_PTR/UINT_PTR; pointers are no longer
    stored in 'long'.
  * The .glf font header is read field by field (its struct holds a
    pointer, so a whole-struct fread misread the file on x64).
  * The .spo path file format is unchanged and identical on x86 and x64.

Bug fixes found during the upgrade
  * Loops that read one control point past the end of a path (stray
    point in the 2D views, crash in Debug builds).
  * Paths with no control points no longer crash the editor.
  * Edit Path > Delete Path deleted by Id instead of by the selected
    position (could delete the wrong path).
  * Q/W/E light colours used integer division (every channel became 0
    or 1).
  * Arrow keys / Page Up / Page Down / Space: a dangling 'else' meant they
    did nothing in the 3D view outside Airplane mode, and Space did not
    reset the 2D views.
  * Bounded reads in the 3DS loader (no 200 KB stack buffers, no
    overruns from oversized chunks), and the OpenGL context and textures
    are released at exit.
