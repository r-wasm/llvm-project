//===-- include/flang/Runtime/extensions.h ----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// These C-coded entry points with Fortran-mangled names implement legacy
// extensions that will eventually be implemented in Fortran.

#ifndef FORTRAN_RUNTIME_EXTENSIONS_H_
#define FORTRAN_RUNTIME_EXTENSIONS_H_

#include "flang/Runtime/abi-types.h"
#include "flang/Runtime/entry-names.h"
#include <cstddef>
#include <cstdint>

#define FORTRAN_PROCEDURE_NAME(name) name##_

#if defined(_WIN32) || !__has_include("sys/types.h")
// UID and GID don't exist on all targets, these exist to avoid errors.
typedef std::uint32_t uid_t;
typedef std::uint32_t gid_t;
#else
#include "sys/types.h" //pid_t
#endif
namespace Fortran {
namespace runtime {
class Descriptor;
}
} // namespace Fortran

extern "C" {

// PGI extension function DSECNDS(refTime)
double FORTRAN_PROCEDURE_NAME(dsecnds)(double *refTime);
double RTNAME(Dsecnds)(double *refTime, const char *sourceFile, int line);

// CALL FLUSH(n) antedates the Fortran 2003 FLUSH statement.
void FORTRAN_PROCEDURE_NAME(flush)(const int &unit);
void RTNAME(Flush)(int unit);

// GNU extension subroutine FDATE
void FORTRAN_PROCEDURE_NAME(fdate)(
    char *string, Fortran::runtime::RuntimeInt64 length);

void RTNAME(Free)(std::intptr_t ptr);

// Common extensions FSEEK & FTELL, variously named
std::int32_t RTNAME(Fseek)(int unit,
    Fortran::runtime::RuntimeInt64 zeroBasedPos,
    int whence,
    const char *sourceFileName, int lineNumber);
Fortran::runtime::RuntimeInt64 RTNAME(Ftell)(int unit);

// FNUM maps a Fortran unit number to its UNIX file descriptor
std::int32_t FORTRAN_PROCEDURE_NAME(fnum)(const int &unitNumber);

// GNU Fortran 77 compatibility function IARGC.
std::int32_t FORTRAN_PROCEDURE_NAME(iargc)();

// GNU Fortran 77 compatibility subroutine GETARG(N, ARG).
void FORTRAN_PROCEDURE_NAME(getarg)(
    std::int32_t &n, char *arg, Fortran::runtime::RuntimeInt64 length);

// Calls getgid()
gid_t RTNAME(GetGID)();

// Calls getuid()
uid_t RTNAME(GetUID)();

// GNU extension subroutine GETLOG(C).
void FORTRAN_PROCEDURE_NAME(getlog)(
    char *name, Fortran::runtime::RuntimeInt64 length);

// GNU extension subroutine HOSTNM(C)
int FORTRAN_PROCEDURE_NAME(hostnm)(char *hn, int length);

std::intptr_t RTNAME(Malloc)(std::size_t size);

// GNU extension function STATUS = SIGNAL(number, handler)
Fortran::runtime::RuntimeInt64 RTNAME(Signal)(
    Fortran::runtime::RuntimeInt64 number, void (*handler)(int));

// GNU extension subroutine SLEEP(SECONDS)
void RTNAME(Sleep)(Fortran::runtime::RuntimeInt64 seconds);

// GNU extension function TIME()
Fortran::runtime::RuntimeInt64 RTNAME(time)();

// GNU extension function ACCESS(NAME, MODE)
// TODO: not supported on Windows
#ifndef _WIN32
Fortran::runtime::RuntimeInt64 FORTRAN_PROCEDURE_NAME(access)(
    const char *name,
    Fortran::runtime::RuntimeInt64 nameLength, const char *mode,
    Fortran::runtime::RuntimeInt64 modeLength);
#endif

// GNU extension subroutine CHDIR(NAME, [STATUS])
int RTNAME(Chdir)(const char *name);

// GNU extension function IERRNO()
int FORTRAN_PROCEDURE_NAME(ierrno)();

// GNU extension subroutine PERROR(STRING)
void RTNAME(Perror)(const char *str);

// MCLOCK -- returns accumulated time in ticks
int FORTRAN_PROCEDURE_NAME(mclock)();

// GNU extension subroutine SECNDS(refTime)
float FORTRAN_PROCEDURE_NAME(secnds)(float *refTime);
float RTNAME(Secnds)(float *refTime, const char *sourceFile, int line);

// GNU extension function IRAND(I)
int RTNAME(Irand)(int *i);

// GNU extension function RAND(I)
float RTNAME(Rand)(int *i, const char *sourceFile, int line);

// GNU extension subroutine SRAND(SEED)
void FORTRAN_PROCEDURE_NAME(srand)(int *seed);

// flang extension subroutine SHOW_DESCRIPTOR(D)
void RTNAME(ShowDescriptor)(const Fortran::runtime::Descriptor *descr);

} // extern "C"
#endif // FORTRAN_RUNTIME_EXTENSIONS_H_
