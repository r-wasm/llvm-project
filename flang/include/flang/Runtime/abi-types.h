//===-- Runtime/abi-types.h -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef FORTRAN_RUNTIME_ABI_TYPES_H_
#define FORTRAN_RUNTIME_ABI_TYPES_H_

#include <cstdint>

namespace Fortran::runtime {

// The host-built compiler must model the wasm32 target ABI, where long is
// 32 bits. Native runtime builds and the Emscripten runtime build use their
// platform's fixed-width types; on wasm32 std::int64_t is already long long.
#if defined(FLANG_WASM32_ABI)
using RuntimeInt64 = long long;
using RuntimeUInt64 = unsigned long long;
#else
using RuntimeInt64 = std::int64_t;
using RuntimeUInt64 = std::uint64_t;
#endif
static_assert(sizeof(RuntimeInt64) == 8 && sizeof(RuntimeUInt64) == 8,
    "Runtime integer ABI types must be 64 bits");

} // namespace Fortran::runtime

#endif // FORTRAN_RUNTIME_ABI_TYPES_H_