/**
 * @file state_vector_test.h
 * @author Akira Yoshiizumi
 * @brief define unit-test for StateVector class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<gtest/gtest.h>

#include<vector/StateVector.h>

namespace qu {

TEST( StateVectorTest, AllocationTest ) {

  // spawn state-vector
  const uint32_t num_qbits = 3;
  StateVector<cuDoubleComplex> state_vector( num_qbits );

  // check number of qbits
  EXPECT_EQ( state_vector.getNumQbits(), num_qbits );


  // check host & device memory allocation
  CUdeviceptr h_tmp, d_tmp;
  size_t h_size, d_size;
  cuMemGetAddressRange( &h_tmp, &h_size, ( CUdeviceptr )state_vector.getHostPtr()   );
  cuMemGetAddressRange( &d_tmp, &d_size, ( CUdeviceptr )state_vector.getDevicePtr() );
  EXPECT_EQ( h_size, sizeof( cuDoubleComplex ) * ( 1 << num_qbits ) );
  EXPECT_EQ( d_size, sizeof( cuDoubleComplex ) * ( 1 << num_qbits ) );

};

} // namespace qu