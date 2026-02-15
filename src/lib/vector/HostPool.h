/**
 * @file HostPool.h
 * @author Akira Yoshiizumi
 * @brief define HostPool class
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
 * @brief class to manage host pool
 * 
 * @tparam T 
 */
template<typename T>
class HostPool {

private:
  T *h_ptr_; //!< host pool pointer

public:
  HostPool() : h_ptr_( nullptr ) {}

  T* get() const { return h_ptr_; }

  void alloc( const int64_t pool_size );

  void release();

  void swap( HostPool<T> &other );

}; // HostPool

/**
 * @brief allocate host pool
 * 
 * @tparam T typename
 * @param pool_size pool size
 */
template<typename T>
void HostPool<T>::alloc( const int64_t pool_size ) {

  // release host pool if already allocated
  release();

  // allocate host pool
  CUDA_SAFE_CALL( cudaMallocHost( &h_ptr_, sizeof( T ) * pool_size ) );

}

/**
 * @brief release host pool
 * 
 * @tparam T typename
 */
template<typename T>
void HostPool<T>::release() {

  if ( h_ptr_ ) {
    // release host pool
    CUDA_SAFE_CALL( cudaFreeHost( h_ptr_ ) );

    // set nullptr
    h_ptr_ = nullptr;
  }

}

/**
 * @brief swap host pool
 * 
 * @tparam T typename
 */
template<typename T>
void HostPool<T>::swap( HostPool<T> &other ) {

  // swap
  std::swap( h_ptr_, other.h_ptr_ );

}

} // namespace qu