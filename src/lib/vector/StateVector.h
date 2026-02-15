/**
 * @file StateVector.h
 * @author Akira Yoshiizumi
 * @brief define StateVector class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<cuda.h>
#include<stdint.h>
#include<cuComplex.h>

#include<global/concept.h>
#include<vector/HostPool.h>
#include<vector/DevicePool.h>

namespace qu {

/**
 * @brief class to manage state vector
 * 
 * @tparam T typename
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class StateVector {

private:
  HostPool<T> h_pool_; //!< host pool
  DevicePool<T> d_pool_; //!< device pool
  uint32_t num_qbits_; //!< size of quantum bit

public:
  T* getHostPtr() const { return h_pool_.get(); }

  T* getDevicePtr() const { return d_pool_.get(); }

  uint32_t getNumQbits() const { return num_qbits_; }

  StateVector( const uint32_t num_qbits );

  void memcpyH2D() const;

  void memcpyH2D( const uint32_t num_qbits ) const;

  void memcpyD2H() const;

  void memcpyD2H( const uint32_t num_qbits ) const;

}; // StateVector

/**
 * @brief constructor
 * 
 * @tparam T typename
 * @param num_qbits size of quantum bit
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
StateVector<T>::StateVector( const uint32_t num_qbits ) {

  // set size of quantum bit
  num_qbits_ = num_qbits;

  // allocate host pool
  h_pool_.alloc( 1 << num_qbits_ );

  // allocate device pool
  d_pool_.alloc( 1 << num_qbits_ );

}

/**
 * @brief memcpy pool from host to device
 * 
 * @tparam T typename
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void StateVector<T>::memcpyH2D() const {

  // memcpy host to device
  CUDA_SAFE_CALL( cudaMemcpy( d_pool_.get(), h_pool_.get(), sizeof( T ) * ( 1 << num_qbits_ ), cudaMemcpyHostToDevice ) );

}

/**
 * @brief memcpy pool from host to device
 * 
 * @tparam T typename
 * @param num_qbits copy size
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void StateVector<T>::memcpyH2D( const uint32_t num_qbits ) const {

  // memcpy host to device
  CUDA_SAFE_CALL( cudaMemcpy( d_pool_.get(), h_pool_.get(), sizeof( T ) * ( 1 << num_qbits ), cudaMemcpyHostToDevice ) );

}

/**
 * @brief memcpy pool from device to host
 * 
 * @tparam T typename
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void StateVector<T>::memcpyD2H() const {

  // memcpy device to host
  CUDA_SAFE_CALL( cudaMemcpy( h_pool_.get(), d_pool_.get(), sizeof( T ) * ( 1 << num_qbits_ ), cudaMemcpyDeviceToHost ) );

}

/**
 * @brief memcpy pool from device to host
 * 
 * @tparam T typename
 * @param num_qbits copy size
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
void StateVector<T>::memcpyD2H( const uint32_t num_qbits ) const {

  // memcpy device to host
  CUDA_SAFE_CALL( cudaMemcpy( h_pool_.get(), d_pool_.get(), sizeof( T ) * ( 1 << num_qbits ), cudaMemcpyDeviceToHost ) );

}

} // namespace qu