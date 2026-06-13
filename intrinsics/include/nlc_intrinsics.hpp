#pragma once

#if defined(NLC_INTRINSICS_USE_REF) && defined(NLC_INTRINSICS_USE_RVV)
#error "Define only one of NLC_INTRINSICS_USE_REF or NLC_INTRINSICS_USE_RVV"
#endif

#if defined(NLC_INTRINSICS_USE_REF)
#include "nlc_intrinsics_ref.hpp"
#elif defined(NLC_INTRINSICS_USE_RVV)
#include "nlc_intrinsics_rvv.hpp"
#elif defined(__riscv) && defined(__riscv_vector)
#include "nlc_intrinsics_rvv.hpp"
#else
#include "nlc_intrinsics_ref.hpp"
#endif
