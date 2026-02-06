/**
 * @file complex_traits_test.h
 * @author Akira Yoshiizumi
 * @brief define unit-test for ComplexTraits class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<gtest/gtest.h>

#include<type/ComplexTraits.h>

namespace qu {

TEST( ComplexTraitsTest, TraitsTest ) {

  // check cuFloatComplex traits
  EXPECT_EQ( ComplexTraits<cuFloatComplex>::data_type, CUDA_C_32F );
  EXPECT_EQ( ComplexTraits<cuFloatComplex>::compute_type, CUSTATEVEC_COMPUTE_32F );

  // check cuDoubleComplex traits
  EXPECT_EQ( ComplexTraits<cuDoubleComplex>::data_type, CUDA_C_64F );
  EXPECT_EQ( ComplexTraits<cuDoubleComplex>::compute_type, CUSTATEVEC_COMPUTE_64F );

};

} // namespace qu