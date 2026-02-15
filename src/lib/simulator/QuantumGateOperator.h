/**
 * @file QuantumGateOperator.h
 * @author Akira Yoshiizumi
 * @brief define QuantumGateOperator struct
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<initializer_list>
#include<vector>

#include<global/concept.h>
#include<type/ComplexTraits.h>
#include<simulator/GateMatrix.h>

namespace qu {

/**
 * @brief struct to hold infomation of quantum-gate operation
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
struct QuantumGateOperator {

public:
  GateMatrix<T> gate_matrix; //!< applied-gate matrix
  const int32_t adjoint; //!< adjoint flag ( apply inverse-gate to qbits if adjoint is true )
  std::vector<int32_t> targets; //!< target qbits
  std::vector<int32_t> controls; //!< control qbits
  std::vector<int32_t> control_bit_values; //!< control bit-values
  const custatevecComputeType_t compute_type; //!< compute-type

public:
  /**
   * @brief constructor
   * 
   * @param gate_matrix gate matrix
   * @param adjoint adjoint flag
   * @param targets target qbits
   */
  QuantumGateOperator(
    GateMatrix<T>&& gate_matrix,
    const bool adjoint,
    const std::initializer_list<int32_t>& targets ) :
    gate_matrix( std::move( gate_matrix ) ),
    adjoint( adjoint ),
    targets( targets ),
    controls( {} ),
    control_bit_values( {} ),
    compute_type( ComplexTraits<T>::compute_type ) {

  }

  /**
   * @brief constructor
   * 
   * @param gate_matrix gate matrix
   * @param adjoint adjoint flag
   * @param targets target qbits
   */
  QuantumGateOperator(
    GateMatrix<T>&& gate_matrix,
    const bool adjoint,
    const std::vector<int32_t>& targets ) :
    gate_matrix( std::move( gate_matrix ) ),
    adjoint( adjoint ),
    targets( targets ),
    controls( {} ),
    control_bit_values( {} ),
    compute_type( ComplexTraits<T>::compute_type ) {

  }
  

  /**
   * @brief constructor
   * 
   * @param gate_matrix gate matrix
   * @param adjoint adjoint flag
   * @param targets target qbits
   * @param controls control qbits
   * @param control_bit_values control bit-values
   */
  QuantumGateOperator(
    GateMatrix<T>&& gate_matrix,
    const bool adjoint,
    const std::initializer_list<int32_t>& targets,
    const std::initializer_list<int32_t>& controls,
    const std::initializer_list<int32_t>& control_bit_values ) :
    gate_matrix( std::move( gate_matrix ) ),
    adjoint( adjoint ),
    targets( targets ),
    controls( controls ),
    control_bit_values( control_bit_values ),
    compute_type( ComplexTraits<T>::compute_type ) {

  }

  /**
   * @brief constructor
   * 
   * @param gate_matrix gate matrix
   * @param adjoint adjoint flag
   * @param targets target qbits
   * @param controls control qbits
   * @param control_bit_values control bit-values
   */
  QuantumGateOperator(
    GateMatrix<T>&& gate_matrix,
    const bool adjoint,
    const std::vector<int32_t>& targets,
    const std::vector<int32_t>& controls,
    const std::vector<int32_t>& control_bit_values ) :
    gate_matrix( std::move( gate_matrix ) ),
    adjoint( adjoint ),
    targets( targets ),
    controls( controls ),
    control_bit_values( control_bit_values ),
    compute_type( ComplexTraits<T>::compute_type ) {

  }

}; // QuantumGateOperator

} // namespace qu