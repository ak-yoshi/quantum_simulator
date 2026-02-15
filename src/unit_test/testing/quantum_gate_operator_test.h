/**
 * @file quantum_gate_operator_test.h
 * @author Akira Yoshiizumi
 * @brief define unit-test for QuantumGateOperator struct
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<gtest/gtest.h>

#include<GateMatrix.h>
#include<QuantumGateOperator.h>

namespace qu {

TEST( QuantumGateOperatorTest, BasicOperatorCreationTest ) {

  // create x-gate matrix
  XGateMatrix<cuDoubleComplex> x_gate_matrix;

  // create quantum-gate operator
  QuantumGateOperator<cuDoubleComplex> quantum_gate_operator(
    std::move( x_gate_matrix ),
    false,
    { 0 } );

  // check values
  EXPECT_EQ( quantum_gate_operator.adjoint, 0 );
  EXPECT_EQ( quantum_gate_operator.targets.size(), 1 );
  EXPECT_EQ( quantum_gate_operator.targets[ 0 ], 0 );
  EXPECT_EQ( quantum_gate_operator.controls.size(), 0 );
  EXPECT_EQ( quantum_gate_operator.control_bit_values.size(), 0 );
  EXPECT_EQ( quantum_gate_operator.compute_type, CUSTATEVEC_COMPUTE_64F );

};

TEST( QuantumGateOperatorTest, ControlledOperatorCreationTest ) {

  // create x-gate matrix
  XGateMatrix<cuDoubleComplex> x_gate_matrix;

  // create quantum-gate operator
  QuantumGateOperator<cuDoubleComplex> quantum_gate_operator(
    std::move( x_gate_matrix ),
    false,
    { 0 },
    { 1 },
    { 1 } );

  // check values
  EXPECT_EQ( quantum_gate_operator.adjoint, 0 );
  EXPECT_EQ( quantum_gate_operator.targets.size(), 1 );
  EXPECT_EQ( quantum_gate_operator.targets[ 0 ], 0 );
  EXPECT_EQ( quantum_gate_operator.controls.size(), 1 );
  EXPECT_EQ( quantum_gate_operator.controls[ 0 ], 1 );
  EXPECT_EQ( quantum_gate_operator.control_bit_values.size(), 1 );
  EXPECT_EQ( quantum_gate_operator.control_bit_values[ 0 ], 1 );
  EXPECT_EQ( quantum_gate_operator.compute_type, CUSTATEVEC_COMPUTE_64F );

};

} // namespace qu