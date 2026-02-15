/**
 * @file DevicePool.h
 * @author Akira Yoshiizumi
 * @brief define DevicePool class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<memory>

#include<global/macro.h>

namespace qu {

/**
 * @brief class to manage device pool
 * 
 * @tparam T typename
 */
template<typename T>
class DevicePool {

private:
  T *d_ptr_; //!< device pool pointer

public:
  DevicePool() : d_ptr_( nullptr ) {}

  T* get() const { return d_ptr_; }

  void alloc( const int64_t pool_size );

  void release();

  void swap( DevicePool<T> &other );

}; // DevicePool

/**
 * @brief allocate device pool
 * 
 * @tparam T typename
 * @param pool_size pool size
 */
template<typename T>
void DevicePool<T>::alloc( const int64_t pool_size ) {

  // release device pool if already allocated
  release();

  // allocate device pool
  CUDA_SAFE_CALL( cudaMalloc( &d_ptr_, sizeof( T ) * pool_size ) );

}

/**
 * @brief release device pool
 * 
 * @tparam T typename
 */
template<typename T>
void DevicePool<T>::release() {

  if ( d_ptr_ ) {
    // release device pool
    CUDA_SAFE_CALL( cudaFree( d_ptr_ ) );

    // set nullptr
    d_ptr_ = nullptr;
  }

}

/**
 * @brief swap device pool
 * 
 * @tparam T typename
 */
template<typename T>
void DevicePool<T>::swap( DevicePool<T> &other ) {

  // swap
  std::swap( d_ptr_, other.d_ptr_ );

}

} // namespace qu