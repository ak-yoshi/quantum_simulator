/**
 * @file sampling_test.h
 * @author Akira Yoshiizumi
 * @brief define unit-test for sampling function of QuantumSimulator class
 * @version 0.1
 * @date 2026-02-05
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<iostream>
#include<numeric>
#include<bitset>
#include<gtest/gtest.h>

#include<simulator/QuantumSimulator.h>

namespace qu {

void registerHGates( QuantumSimulator<cuDoubleComplex>& simulator, const std::vector<int32_t>& measure_bits ) {

  // register H-gate
  for ( int32_t measure_bit : measure_bits ) {
    simulator.registerQuantumGate( QuantumGateOperator<cuDoubleComplex>( HGateMatrix<cuDoubleComplex>(), false, { measure_bit } ) );
  }

}

void registerUnitaryGates( QuantumSimulator<cuDoubleComplex>& simulator, const std::vector<int32_t>& target_bits, const std::vector<int32_t>& measure_bits, const double theta ) {

  // register U-gate
  for ( int32_t i = 0; i < measure_bits.size(); i++ ) {
    simulator.registerQuantumGate( QuantumGateOperator<cuDoubleComplex>( TzGateMatrix<cuDoubleComplex>( theta * std::pow( 2.0, i ) ), false, target_bits, { measure_bits[ i ] }, { 1 } ) );
  }

}

void registerIQFTGates( QuantumSimulator<cuDoubleComplex>& simulator, const std::vector<int32_t>& measure_bits ) {

  // register IQFT-gate
  const uint32_t num_target_bits = measure_bits.size();
  for ( int32_t i = num_target_bits - 1; i >= 0; i-- ) {
    simulator.registerQuantumGate( QuantumGateOperator<cuDoubleComplex>( HGateMatrix<cuDoubleComplex>(), false, { measure_bits[ i ] } ) );
    for ( int32_t j = 0; j < i; j++ ) {
      const double theta = 2.0 * M_PI / std::pow( 2.0, i - j + 1 );
      simulator.registerQuantumGate( QuantumGateOperator<cuDoubleComplex>( RzGateMatrix<cuDoubleComplex>( theta ), true, { measure_bits[ j ] }, { measure_bits[ i ] }, { 1 } ) );
    }
  }

}

double convertBitStringToPhase( const custatevecIndex_t bit_string, const uint32_t num_measure_qubits ) {

  double result = 0.0;
  for ( int32_t i = 0; i < num_measure_qubits; i++ ) {
    result += ( ( bit_string >> i ) & 1 ) / std::pow( 2.0, i + 1 );
  }
  return 2.0 * M_PI * result;

}

TEST ( SamplingTest, QPETest ) {

  // define parameters
  const uint32_t num_measure_qubits = 8;
  const uint32_t num_target_qubits = 1;
  const std::vector<int32_t> measure_bits = [] { std::vector<int> tmp( num_measure_qubits ); std::iota( tmp.begin(), tmp.end(), 0 ); return tmp; }();
  const std::vector<int32_t> target_bits = [] { std::vector<int> tmp( num_target_qubits ); std::iota( tmp.begin(), tmp.end(), num_measure_qubits ); return tmp; }();
  const std::vector<int32_t> bit_ordering = [] { std::vector<int> tmp( num_measure_qubits + num_target_qubits ); std::iota( tmp.begin(), tmp.end(), 0 ); return tmp; }();

  // spawn quantum-simulator
  const uint32_t num_qbits = num_measure_qubits + num_target_qubits;
  QuantumSimulator<cuDoubleComplex> simulator = QuantumSimulator<cuDoubleComplex>( num_qbits );

  // register quantum-gates
  const double theta = 2.0 * M_PI * ( 113.0 / 256.0 );
  registerHGates( simulator, measure_bits );
  registerUnitaryGates( simulator, target_bits, measure_bits, theta );
  registerIQFTGates( simulator, measure_bits );

  // simulate quantum-circuit
  std::vector<cuDoubleComplex> h_state_vector( 1 << num_qbits );
  h_state_vector[ 1 << ( num_qbits - 1 ) ] = { 1.0, 0.0 };

  const int32_t num_shots = 1000000;
  std::vector<custatevecIndex_t> h_bit_strings( num_shots );

  simulator.run( h_state_vector );
  simulator.sampling( h_bit_strings, bit_ordering );

  // calculate expected phase from sampled bit-strings
  double expected_result = 0.0;
  for ( int32_t i = 0; i < ( 1 << num_qbits ); i++ ) {
    int32_t count = 0;
    for ( int32_t j = 0; j < num_shots; j++ ) if ( i == h_bit_strings[ j ] ) count++;
    expected_result += ( double( count ) / num_shots ) * convertBitStringToPhase( i, num_measure_qubits );
  }

  // check result
  EXPECT_NEAR( expected_result, theta, 1e-14 );

};

} // namespace qu