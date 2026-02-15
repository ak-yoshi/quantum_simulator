/**
 * @file QuantumSimulator.h
 * @author Akira Yoshiizumi
 * @brief define QuantumSimulator class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<stdint.h>
#include<cuComplex.h>
#include<custatevec.h>
#include<vector>

#include<global/concept.h>
#include<type/ComplexTraits.h>
#include<vector/StateVector.h>
#include<simulator/QuantumGateOperator.h>

namespace qu {

/**
 * @brief class to simulate quantum computing
 * 
 * @tparam T type of qbits
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class QuantumSimulator {

private:
  custatevecHandle_t handle_; //!< handle to store infomation for state vector calculations
  StateVector<T> state_vector_; //!< state vector
  cudaDataType data_type_; //!< data type of state vector
  std::vector<QuantumGateOperator<T>> quantum_gate_operators_; //!< vector of quantum gate operation
  size_t extra_workspace_size_; //!< size of external workspace
  void* extra_workspace_ptr_; //!< pointer to external workspace

private:
  void extendExtraWorkspace( const size_t extra_workspace_size );

public:
  explicit QuantumSimulator( const uint32_t num_qbits );

  void registerQuantumGate( QuantumGateOperator<T>&& quantum_gate_operator );

  void run( std::vector<T>& h_state_vector );

  void sampling(
      std::vector<custatevecIndex_t>& bit_strings,
      const std::vector<int32_t>& bit_ordering );

  ~QuantumSimulator();

}; // QuantumSimulator

/**
 * @brief extend workspace for matrix computation
 * 
 * @tparam T type of qbits
 * @param extra_workspace_size size of extra workspace
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void QuantumSimulator<T>::extendExtraWorkspace( const size_t extra_workspace_size ) {

  // allocate external workspace if necessary
  if ( extra_workspace_size_ < extra_workspace_size ) {
    if ( !extra_workspace_ptr_ ) CUDA_SAFE_CALL( cudaFree( extra_workspace_ptr_ ) );
    CUDA_SAFE_CALL( cudaMalloc( &extra_workspace_ptr_, extra_workspace_size ) );
    extra_workspace_size_ = extra_workspace_size;
  }

}

/**
 * @brief constructor
 * 
 * @tparam T type of qbits
 * @param num_qbits number of qbits
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
QuantumSimulator<T>::QuantumSimulator( const uint32_t num_qbits ) :
    state_vector_( num_qbits ),
    data_type_( ComplexTraits<T>::data_type ),
    extra_workspace_size_( 0 ),
    extra_workspace_ptr_( nullptr ) {

  // create handle
  CUSTATEVEC_SAFE_CALL( custatevecCreate( &handle_ ) );

}

/**
 * @brief register quantum-gate
 * 
 * @tparam T type of qbits
 * @param quantum_gate_operator quantum-gate operation
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void QuantumSimulator<T>::registerQuantumGate( QuantumGateOperator<T>&& quantum_gate_operator ) {

  // check size of workspace
  size_t extra_workspace_size;
  const uint32_t num_qbits = state_vector_.getNumQbits();
  CUSTATEVEC_SAFE_CALL( custatevecApplyMatrixGetWorkspaceSize(
                          handle_,
                          data_type_,
                          num_qbits,
                          quantum_gate_operator.gate_matrix.get(),
                          data_type_,
                          CUSTATEVEC_MATRIX_LAYOUT_ROW,
                          quantum_gate_operator.adjoint,
                          quantum_gate_operator.targets.size(),
                          quantum_gate_operator.controls.size(),
                          quantum_gate_operator.compute_type,
                          &extra_workspace_size ) );

  // extend workspace
  extendExtraWorkspace( extra_workspace_size );

  // register quantum gate operation
  quantum_gate_operators_.push_back( std::move( quantum_gate_operator ) );

}

/**
 * @brief run quantum-circuit with provided-state vector
 * 
 * @tparam T type of qbits
 * @param h_state_vector provided-state vector
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void QuantumSimulator<T>::run( std::vector<T>& h_state_vector ) {

  // copy
  std::copy( h_state_vector.begin(), h_state_vector.end(), state_vector_.getHostPtr() );

  // memcpy data from host to device
  state_vector_.memcpyH2D();

  // apply matrix
  T* d_state_vector = state_vector_.getDevicePtr();
  for ( const auto& quantum_gate_operator : quantum_gate_operators_ ) {
    const uint32_t num_qbits = state_vector_.getNumQbits();
    CUSTATEVEC_SAFE_CALL( custatevecApplyMatrix(
                            handle_,
                            d_state_vector,
                            data_type_,
                            num_qbits,
                            quantum_gate_operator.gate_matrix.get(),
                            data_type_,
                            CUSTATEVEC_MATRIX_LAYOUT_ROW,
                            quantum_gate_operator.adjoint,
                            quantum_gate_operator.targets.data(),
                            quantum_gate_operator.targets.size(),
                            quantum_gate_operator.controls.data(),
                            quantum_gate_operator.control_bit_values.data(),
                            quantum_gate_operator.controls.size(),
                            quantum_gate_operator.compute_type,
                            extra_workspace_ptr_,
                            extra_workspace_size_ ) );
  }

  // memcpy data from device to host
  state_vector_.memcpyD2H();

  // copy
  std::copy( state_vector_.getHostPtr(), state_vector_.getHostPtr() + ( 1 << state_vector_.getNumQbits() ), h_state_vector.begin() );

}

/**
 * @brief sample bit strings from state vector
 * 
 * @tparam T type of qbits
 * @param bit_strings bit strings to be sampled
 * @param bit_ordering bit ordering of bit strings
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void QuantumSimulator<T>::sampling(
    std::vector<custatevecIndex_t>& bit_strings,
    const std::vector<int32_t>& bit_ordering ) {

  // get ptr & number of qbit
  T *d_sv = state_vector_.getDevicePtr();
  const uint32_t num_qbits = state_vector_.getNumQbits();

  // define random creator
  const int32_t num_shots = bit_strings.size();
  std::unique_ptr<double[]> rand_nums = std::make_unique<double[]>( num_shots );

  // create sampler check the size of external workspace
  size_t extra_workspace_size;
  custatevecSamplerDescriptor_t sampler;
  CUSTATEVEC_SAFE_CALL( custatevecSamplerCreate(
                          handle_,
                          d_sv,
                          CUDA_C_64F,
                          num_qbits,
                          &sampler,
                          num_shots,
                          &extra_workspace_size ) );
    
  // allocate external workspace if necessary
  extendExtraWorkspace( extra_workspace_size );
    
  // sample preprocess
  CUSTATEVEC_SAFE_CALL( custatevecSamplerPreprocess(
                          handle_,
                          sampler,
                          extra_workspace_ptr_,
                          extra_workspace_size ) );
    
  // // create rand nums
  curandGenerator_t gen;
  CURAND_SAFE_CALL( curandCreateGeneratorHost( &gen, CURAND_RNG_PSEUDO_DEFAULT ) );
  CURAND_SAFE_CALL( curandGenerateUniformDouble( gen, rand_nums.get(), num_shots ) );
  CURAND_SAFE_CALL( curandDestroyGenerator( gen ) );

  // sample bit strings
  CUSTATEVEC_SAFE_CALL( custatevecSamplerSample(
                          handle_,
                          sampler,
                          bit_strings.data(),
                          bit_ordering.data(),
                          num_qbits,
                          rand_nums.get(),
                          num_shots, 
                          CUSTATEVEC_SAMPLER_OUTPUT_ASCENDING_ORDER ) );

}

/**
 * @brief destructor
 * 
 * @tparam T type of qbits
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
QuantumSimulator<T>::~QuantumSimulator() {

  // destroy handle
  CUSTATEVEC_SAFE_CALL( custatevecDestroy( handle_ ) );

  // free external workspace
  if ( extra_workspace_ptr_ ) CUDA_SAFE_CALL( cudaFree( extra_workspace_ptr_ ) );

}

} // namespace qu