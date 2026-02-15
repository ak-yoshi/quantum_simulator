/**
 * @file ComplexTraits.h
 * @author Akira Yoshiizumi
 * @brief define ComplexTraits class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<cuComplex.h>
#include<custatevec.h>

#include<global/concept.h>

namespace qu {

/**
 * @brief class to hold complex traits
 * 
 * @tparam T type of complex
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
struct ComplexTraits;

template<>
struct ComplexTraits<cuFloatComplex> {

  static constexpr cudaDataType data_type = CUDA_C_32F;
  static constexpr custatevecComputeType_t compute_type = CUSTATEVEC_COMPUTE_32F;

}; // ComplexTraits

template<>
struct ComplexTraits<cuDoubleComplex> {

  static constexpr cudaDataType data_type = CUDA_C_64F;
  static constexpr custatevecComputeType_t compute_type = CUSTATEVEC_COMPUTE_64F;

}; // ComplexTraits

} // namespace qu