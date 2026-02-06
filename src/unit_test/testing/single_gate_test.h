/**
 * @file single_gate_test.h
 * @author Akira Yoshiizumi
 * @brief define unit-test for single quantum-gates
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

TEST ( GateTest, HGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register H-gate
  simulator.registerQuantumGate( QuantumGateOperator( HGateMatrix<cuDoubleComplex>(), false, { 0 } ) );

  // simulate quantum-circuit with |0>
  h_state_vector[ 0 ] = { 1.0, 0.0 };
  h_state_vector[ 1 ] = { 0.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                   , 1e-6 );

  // simulate quantum-circuit with |1>
  h_state_vector[ 0 ] = { 0.0, 0.0 };
  h_state_vector[ 1 ] = { 1.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, - 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                   , 1e-6 );

};

TEST ( GateTest, XGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register X-gate
  simulator.registerQuantumGate( QuantumGateOperator( XGateMatrix<cuDoubleComplex>(), false, { 0 } ) );

  // simulate quantum-circuit with (|0>+|1>)/√2
  h_state_vector[ 0 ] = { + 1.0 / std::sqrt( 2.0 ), 0.0 };
  h_state_vector[ 1 ] = { + 1.0 / std::sqrt( 2.0 ), 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                   , 1e-6 );

  // simulate quantum-circuit with (|0>-|1>)/√2
  h_state_vector[ 0 ] = { + 1.0 / std::sqrt( 2.0 ), 0.0 };
  h_state_vector[ 1 ] = { - 1.0 / std::sqrt( 2.0 ), 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, - 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                   , 1e-6 );

};

TEST ( GateTest, YGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register Y-gate
  simulator.registerQuantumGate( QuantumGateOperator( YGateMatrix<cuDoubleComplex>(), false, { 0 } ) );

  // simulate quantum-circuit with (|0>+i|1>)/√2
  h_state_vector[ 0 ] = { + 1.0 / std::sqrt( 2.0 ),   0.0                    };
  h_state_vector[ 1 ] = {   0.0                   , + 1.0 / std::sqrt( 2.0 ) };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, + 1.0 / std::sqrt( 2.0 ), 1e-6 );

  // simulate quantum-circuit with (|0>-i|1>)/√2
  h_state_vector[ 0 ] = { + 1.0 / std::sqrt( 2.0 ),   0.0                    };
  h_state_vector[ 1 ] = {   0.0                   , - 1.0 / std::sqrt( 2.0 ) };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, - 1.0 / std::sqrt( 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x,   0.0                   , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, + 1.0 / std::sqrt( 2.0 ), 1e-6 );

};

TEST ( GateTest, ZGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register Z-gate
  simulator.registerQuantumGate( QuantumGateOperator( ZGateMatrix<cuDoubleComplex>(), false, { 0 } ) );

  // simulate quantum-circuit with |0>
  h_state_vector[ 0 ] = { 1.0, 0.0 };
  h_state_vector[ 1 ] = { 0.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, 1.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y, 0.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, 0.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, 0.0, 1e-6 );

  // simulate quantum-circuit with |1>
  h_state_vector[ 0 ] = { 0.0, 0.0 };
  h_state_vector[ 1 ] = { 1.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x,   0.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, - 1.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0, 1e-6 );

};

TEST ( GateTest, RxGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register Rx-gate with θ=π/3
  const double theta = M_PI / 3.0;
  simulator.registerQuantumGate( QuantumGateOperator( RxGateMatrix<cuDoubleComplex>( theta ), false, { 0 } ) );

  // simulate quantum-circuit with |0>
  h_state_vector[ 0 ] = { 1.0, 0.0 };
  h_state_vector[ 1 ] = { 0.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + std::cos( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, - std::sin( theta / 2.0 ), 1e-6 );

  // simulate quantum-circuit with |1>
  h_state_vector[ 0 ] = { 0.0, 0.0 };
  h_state_vector[ 1 ] = { 1.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y, - std::sin( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + std::cos( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                    , 1e-6 );

};

TEST ( GateTest, RyGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register Ry-gate with θ=π/3
  const double theta = M_PI / 3.0;
  simulator.registerQuantumGate( QuantumGateOperator( RyGateMatrix<cuDoubleComplex>( theta ), false, { 0 } ) );

  // simulate quantum-circuit with |0>
  h_state_vector[ 0 ] = { 1.0, 0.0 };
  h_state_vector[ 1 ] = { 0.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + std::cos( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + std::sin( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                    , 1e-6 );

  // simulate quantum-circuit with |1>
  h_state_vector[ 0 ] = { 0.0, 0.0 };
  h_state_vector[ 1 ] = { 1.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, - std::sin( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + std::cos( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                    , 1e-6 );

};

TEST ( GateTest, RzGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register Rz-gate with θ=π/3
  const double theta = M_PI / 3.0;
  simulator.registerQuantumGate( QuantumGateOperator( RzGateMatrix<cuDoubleComplex>( theta ), false, { 0 } ) );

  // simulate quantum-circuit with |0>
  h_state_vector[ 0 ] = { 1.0, 0.0 };
  h_state_vector[ 1 ] = { 0.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, + std::cos( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y, - std::sin( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y,   0.0                    , 1e-6 );

  // simulate quantum-circuit with |1>
  h_state_vector[ 0 ] = { 0.0, 0.0 };
  h_state_vector[ 1 ] = { 1.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0                    , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + std::cos( theta / 2.0 ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, + std::sin( theta / 2.0 ), 1e-6 );

};

TEST ( GateTest, TzGateTest ) {

  // spawn quantum-simulator
  const uint32_t num_qbits = 1;
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  QuantumSimulator simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register Tz-gate with θ=π/3
  const double theta = M_PI / 3.0;
  simulator.registerQuantumGate( QuantumGateOperator( TzGateMatrix<cuDoubleComplex>( theta ), false, { 0 } ) );

  // simulate quantum-circuit with |0>
  h_state_vector[ 0 ] = { 1.0, 0.0 };
  h_state_vector[ 1 ] = { 0.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x, 1.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y, 0.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, 0.0, 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, 0.0, 1e-6 );

  // simulate quantum-circuit with |1>
  h_state_vector[ 0 ] = { 0.0, 0.0 };
  h_state_vector[ 1 ] = { 1.0, 0.0 };
  simulator.run( h_state_vector );
  EXPECT_NEAR( h_state_vector[ 0 ].x,   0.0              , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 0 ].y,   0.0              , 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].x, + std::cos( theta ), 1e-6 );
  EXPECT_NEAR( h_state_vector[ 1 ].y, + std::sin( theta ), 1e-6 );

};

} // namespace qu