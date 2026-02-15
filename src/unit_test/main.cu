/**
 * @file main.cu
 * @author Akira Yoshiizumi
 * @brief define main function for unit-test
 * @version 0.1
 * @date 2026-01-31
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include<stdint.h>
#include<gtest/gtest.h>

#include<testing/state_vector_test.h>
#include<testing/complex_traits_test.h>
#include<testing/quantum_gate_operator_test.h>
#include<testing/single_gate_test.h>
#include<testing/multi_gate_test.h>
#include<testing/sampling_test.h>

int32_t main( int32_t argc, char** argv ) {

  testing::InitGoogleTest( &argc, argv );
  return RUN_ALL_TESTS();

}