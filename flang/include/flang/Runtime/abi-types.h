//===-- Runtime/abi-types.h -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef FORTRAN_RUNTIME_ABI_TYPES_H_
#define FORTRAN_RUNTIME_ABI_TYPES_H_

namespace Fortran::runtime {

// Flang's compiler may be built on a 64-bit host while targeting wasm32. In
// that configuration std::int64_t can alias host long, which the wasm32
// runtime-call model intentionally treats as 32 bits. Use fixed-width types
// with an unambiguous 64-bit model in runtime entry-point declarations.
using RuntimeInt64 = long long;
using RuntimeUInt64 = unsigned long long;
static_assert(sizeof(RuntimeInt64) == 8 && sizeof(RuntimeUInt64) == 8,
    "Runtime integer ABI types must be 64 bits");

} // namespace Fortran::runtime

#endif // FORTRAN_RUNTIME_ABI_TYPES_H_