/**
 * @file multi_gate_test.h
 * @author Akira Yoshiizumi
 * @brief define unit-test for multi quantum-gates
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<gtest/gtest.h>

#include<simulator/QuantumSimulator.h>

namespace qu {

TEST ( GateTest, CNOTGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 2;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register CNOT-gate
  simulator.registerQuantumGate( QuantumGateOperator( XGateMatrix<cuDoubleComplex>(), false, { 1 }, { 0 }, { 1 } ) );

  // simulate quantum-circuit with (|0>+|1>)/√2 × |0> 
  h_state_vector[ 0 ] = { + 1.0 / std::sqrt( 2.0 ), 0.0 };
  h_state_vector[ 1 ] = { + 1.0 / std::sqrt( 2.0 ), 0.0 };
  h_state_vector[ 2 ] = {   0.0                   , 0.0 };
  h_state_vector[ 3 ] = {   0.0                   , 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].x,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].y,   0.0                   , 1e-6 );

  // simulate quantum-circuit with (|0>-|1>)/√2 × |0> 
  h_state_vector[ 0 ] = { + 1.0 / std::sqrt( 2.0 ), 0.0 };
  h_state_vector[ 1 ] = { - 1.0 / std::sqrt( 2.0 ), 0.0 };
  h_state_vector[ 2 ] = {   0.0                   , 0.0 };
  h_state_vector[ 3 ] = {   0.0                   , 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].x,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].x, - 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].y,   0.0                   , 1e-6 );

};

TEST ( GateTest, ToffoliGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 3;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register CNOT-gate
  simulator.registerQuantumGate( QuantumGateOperator( XGateMatrix<cuDoubleComplex>(), false, { 2 }, { 0, 1 }, { 1, 1 } ) );

  // simulate quantum-circuit with (|00>+|01>+|10>+|11>)/√2 × |0> 
  h_state_vector[ 0 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 1 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 2 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 3 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 4 ] = {   0.0      , 0.0 };
  h_state_vector[ 5 ] = {   0.0      , 0.0 };
  h_state_vector[ 6 ] = {   0.0      , 0.0 };
  h_state_vector[ 7 ] = {   0.0      , 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 4 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 4 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 5 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 5 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 6 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 6 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 7 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 7 ].y,   0.0      , 1e-6 );

  // simulate quantum-circuit with (|00>+|01>+|10>-|11>)/√2 × |0> 
  h_state_vector[ 0 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 1 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 2 ] = { + 1.0 / 2.0, 0.0 };
  h_state_vector[ 3 ] = { - 1.0 / 2.0, 0.0 };
  h_state_vector[ 4 ] = {   0.0      , 0.0 };
  h_state_vector[ 5 ] = {   0.0      , 0.0 };
  h_state_vector[ 6 ] = {   0.0      , 0.0 };
  h_state_vector[ 7 ] = {   0.0      , 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].x, + 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 2 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 3 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 4 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 4 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 5 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 5 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 6 ].x,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 6 ].y,   0.0      , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 7 ].x, - 1.0 / 2.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 7 ].y,   0.0      , 1e-6 );

};

} // namespace qu