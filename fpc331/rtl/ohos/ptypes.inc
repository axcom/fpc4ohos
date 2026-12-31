{
    This file is part of the Free Pascal run time library.
    Copyright (c) 2001 by Free Pascal development team

    OpenHarmony (ohos) port - musl libc ptypes.

    This file implements all the base types and limits required
    for a minimal POSIX compliant subset required to port the compiler
    to a new OS.

    See the file COPYING.FPC, included in this distribution,
    for details about the copyright.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

 **********************************************************************}

{***********************************************************************}
{                       POSIX TYPE DEFINITIONS                          }
{***********************************************************************}

{ OpenHarmony uses musl libc. Its pthread types are the same on all
  64-bit architectures:
    pthread_attr_t        = 56 bytes
    pthread_mutex_t       = 40 bytes  (see pmutext.inc)
    pthread_mutexattr_t   = 16 bytes (header 4, runtime needs 16)
    pthread_cond_t        = 48 bytes
    pthread_condattr_t    = 16 bytes (header 4, runtime needs 16)
    pthread_rwlock_t      = 56 bytes
    pthread_rwlockattr_t  =  8 bytes
    pthread_barrier_t     = 32 bytes
    pthread_barrierattr_t =  4 bytes
    sem_t                 = 32 bytes }

const
  __SIZEOF_PTHREAD_ATTR_T = 56;
  __SIZEOF_PTHREAD_MUTEXATTR_T = 16; { musl header says 4, but runtime writes 16 }
  __SIZEOF_PTHREAD_COND_T = 48;
  __SIZEOF_PTHREAD_CONDATTR_T = 16; { musl header says 4, but runtime writes 16 }
  __SIZEOF_PTHREAD_RWLOCK_T = 56;
  __SIZEOF_PTHREAD_RWLOCKATTR_T = 8;
  __SIZEOF_PTHREAD_BARRIER_T = 32;
  __SIZEOF_PTHREAD_BARRIERATTR_T = 4;
  __SIZEOF_SEM_T = 32;

{$I ctypes.inc}
{$packrecords c}

Type

    dev_t    = cuint64;         { used for device numbers      }
    TDev     = dev_t;
    pDev     = ^dev_t;

    ino_t    = cuint64;         { used for file serial numbers }
    TIno     = ino_t;
    pIno     = ^ino_t;

    ino64_t  = cuint64;
    TIno64   = ino64_t;
    pIno64   = ^ino64_t;

    mode_t   = cint;         { used for file attributes     }
    TMode    = mode_t;
    pMode    = ^mode_t;

    nlink_t  = cuint32;         { used for link counts         }
    TnLink   = nlink_t;
    pnLink   = ^nlink_t;

    kDev_t   = cushort;         { kernel device number convention }
    TkDev    = kDev_t;
    pkDev    = ^kdev_t;

    off_t    = cint64;          { used for file sizes          }
    TOff     = off_t;
    pOff     = ^off_t;

    off64_t  = cint64;
    TOff64   = off64_t;
    pOff64   = ^off64_t;

    pid_t    = cint;          { used as process identifier   }
    TPid     = pid_t;
    pPid     = ^pid_t;

    size_t   = cuint64;         { as defined in the C standard}
    ssize_t  = cint64;          { used by function for returning number of bytes }
    clock_t  = culong;
    time_t   = cint64;          { used for returning the time  }
    suseconds_t = cint64;       { musl: _Int64 }
    TSuseconds = suseconds_t;
    wint_t    = cint32;
    TSize     = size_t;
    pSize     = ^size_t;
    psize_t   = pSize;
    TSSize    = ssize_t;
    pSSize    = ^ssize_t;
    TClock    = clock_t;
    pClock    = ^clock_t;

    pTime     = ^time_t;
    ptime_t   = ^time_t;

    wchar_t   = cint32;
    pwchar_t  = ^wchar_t;

    uid_t    = cuint32;         { used for user ID type        }
    gid_t    = cuint32;         { used for group IDs           }
    ipc_pid_t = cint;
    TUid     = uid_t;
    pUid     = ^uid_t;
    TGid     = gid_t;
    pGid     = ^gid_t;

    TIOCtlRequest = culong;

    socklen_t= cuint32;
    TSockLen = socklen_t;
    pSockLen = ^socklen_t;

  { musl: struct timeval { time_t tv_sec; suseconds_t tv_usec; };
    Both time_t and suseconds_t are 8 bytes on all architectures }
  timeval     = record
                 tv_sec:time_t;
                 tv_usec:suseconds_t;
                end;
  ptimeval    = ^timeval;
  TTimeVal    = timeval;

  { musl: struct timespec { time_t tv_sec; long tv_nsec; } }
  timespec    = record
                 tv_sec   : time_t;
                 tv_nsec  : clong;
                end;
  ptimespec   = ^timespec;
  TTimeSpec   = timespec;

  TStatfs = record
    fstype,            { File system type }
    bsize   : clong;    { Optimal block transfer size }
    blocks,            { Data blocks in system }
    bfree,             { free blocks in system }
    bavail,            { Available free blocks to non-root users }
    files,             { File nodes in system }
    ffree   : culong;  { Free file nodes in system }
    fsid    : array[0..1] of cint;          { File system ID }
    namelen : clong;   { Maximum name length in system }
    frsize  : clong;
    flags   : clong;
    spare   : array [0..3] of clong; { For later use }
  end;
  PStatFS=^TStatFS;

  mbstate_value_t = record
    case byte of
      0: (__wch: wint_t);
      1: (__wchb: array[0..3] of AnsiChar);
  end;

  mbstate_t = record
    __count: cint;
    __value: mbstate_value_t;
  end;
  pmbstate_t = ^mbstate_t;

  { musl: pthread_t = struct __pthread * (C) or unsigned long (C++)
    In OHOS (non-C++), pthread_t is a pointer to opaque struct }
  pthread_t = pointer;

  { glibc-compatibility type used by the pthreads package (pthrlinux.inc).
    Not present in musl, but needed to compile the pthreads unit. }
  _pthread_fastlock = record
    __status: clong;
    __spinlock: cint;
  end;

  sched_param = record
    __sched_priority: cint;
  end;

  pthread_attr_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_PTHREAD_ATTR_T-1] of AnsiChar;
          );
      1 : (
             __align : clong;
          );
  end;

{$macro on}
{$define MUTEXTYPENAME := pthread_mutex_t}
{$i pmutext.inc}
{$undef MUTEXTYPENAME}
{$macro off}

  pthread_mutexattr_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_PTHREAD_MUTEXATTR_T-1] of AnsiChar;
          );
      1 : (
             __align : cint;
          );
  end;

  pthread_cond_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_PTHREAD_COND_T-1] of AnsiChar;
          );
      1 : (
             ___align : clonglong;
          );
  end;

  pthread_condattr_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_PTHREAD_CONDATTR_T-1] of AnsiChar;
          );
      1 : (
             __align : cint;
          );
  end;

  pthread_key_t = cuint;

  pthread_rwlock_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_PTHREAD_RWLOCK_T-1] of AnsiChar;
          );
      1 : (
             __align : clong;
         );
  end;

  pthread_rwlockattr_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_PTHREAD_RWLOCKATTR_T-1] of AnsiChar;
          );
      1 : (
             __align : cint;
          );
  end;

  sem_t = record
    case byte of
      0 : (
             __size : array[0..__SIZEOF_SEM_T-1] of AnsiChar;
          );
      1 : (
             __align : clonglong;
          );
  end;



CONST
    { musl mutex type constants (from pthread.h) }
    _PTHREAD_MUTEX_NORMAL     = 0;
    _PTHREAD_MUTEX_RECURSIVE  = 1;
    _PTHREAD_MUTEX_ERRORCHECK = 2;

    _PTHREAD_MUTEX_DEFAULT    = _PTHREAD_MUTEX_NORMAL;

    { glibc-compatibility aliases used by pthreads package (pthrlinux.inc).
      Values match musl POSIX constants where applicable. }
    _PTHREAD_MUTEX_TIMED_NP      = 0;
    _PTHREAD_MUTEX_RECURSIVE_NP  = 1;
    _PTHREAD_MUTEX_ERRORCHECK_NP = 2;
    _PTHREAD_MUTEX_ADAPTIVE_NP   = 3;  { glibc-only, not in musl }
    _PTHREAD_MUTEX_FAST_NP       = 0;  { alias for TIMED_NP }

   { System limits, POSIX value in parentheses, used for buffer and stack allocation }

    ARG_MAX        = 131072;   {4096}  { Maximum number of argument size     }
    NAME_MAX       = 255;      {14}    { Maximum number of bytes in filename }
    PATH_MAX       = 4095;     {255}   { Maximum number of bytes in pathname }
    SYS_NMLN       = 65;
    SIG_MAXSIG     = 128;       // highest signal version


 { For getting/setting priority }
  Prio_Process = 0;
  Prio_PGrp    = 1;
  Prio_User    = 2;

