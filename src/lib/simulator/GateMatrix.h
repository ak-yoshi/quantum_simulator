/**
 * @file GateMatrix.h
 * @author Akira Yoshiizumi
 * @brief define gate-matrix class
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<cuComplex.h>
#include<cmath>
#include<memory>

#include<global/concept.h>

namespace qu {

/**
 * @brief struct to hold gate-matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class GateMatrix {

private:
  std::shared_ptr<T[]> matrix_; //!< matrix
  uint32_t num_qbits_; //!< number of qbits

protected:
  /**
   * @brief constructor
   * 
   * @param num_qbits number of qbits
   */
  GateMatrix( const uint32_t num_qbits ) :
      num_qbits_( num_qbits ) {

    // allocate matrix
    matrix_ = std::make_shared<T[]>( 1 << num_qbits_ );

  }

  /**
   * @brief value setter
   * 
   * @param val value
   * @param index target index
   */
  void set(
      const T val,
      const uint32_t index ) {

    // set value
    matrix_.get()[ index ] = val;

  }

public:
  /**
   * @brief move constructor
   * 
   * @param gate_matrix other instance
   */
  GateMatrix( GateMatrix&& gate_matrix ) :
      matrix_( std::move( gate_matrix.matrix_ ) ),
      num_qbits_( gate_matrix.num_qbits_ ) {

  }

  const T* get() const { return matrix_.get(); }

  uint32_t getNumQbits() const { return num_qbits_; }

  ~GateMatrix() = default;

}; // GateMatrix

/**
 * @brief hadamard gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class HGateMatrix : public GateMatrix<T> {

public:
  HGateMatrix() :
      GateMatrix<T>( 1 ) {

    this->set( { + 1.0 / std::sqrt( 2.0 ), 0.0 }, 0 );
    this->set( { + 1.0 / std::sqrt( 2.0 ), 0.0 }, 1 );
    this->set( { + 1.0 / std::sqrt( 2.0 ), 0.0 }, 2 );
    this->set( { - 1.0 / std::sqrt( 2.0 ), 0.0 }, 3 );

  }

}; // HGateMatrix

/**
 * @brief x gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class XGateMatrix : public GateMatrix<T> {

public:
  XGateMatrix() :
      GateMatrix<T>( 1 ) {

    this->set( { 0.0, 0.0 }, 0 );
    this->set( { 1.0, 0.0 }, 1 );
    this->set( { 1.0, 0.0 }, 2 );
    this->set( { 0.0, 0.0 }, 3 );

  }

}; // XGateMatrix

/**
 * @brief y gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class YGateMatrix : public GateMatrix<T> {

public:
  YGateMatrix() :
      GateMatrix<T>( 1 ) {

    this->set( { 0.0,   0.0 }, 0 );
    this->set( { 0.0, - 1.0 }, 1 );
    this->set( { 0.0, + 1.0 }, 2 );
    this->set( { 0.0,   0.0 }, 3 );

  }

}; // YGateMatrix

/**
 * @brief z gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class ZGateMatrix : public GateMatrix<T> {

public:
  ZGateMatrix() :
      GateMatrix<T>( 1 ) {

    this->set( { + 1.0, 0.0 }, 0 );
    this->set( {   0.0, 0.0 }, 1 );
    this->set( {   0.0, 0.0 }, 2 );
    this->set( { - 1.0, 0.0 }, 3 );

  }

}; // ZGateMatrix

/**
 * @brief x-rotation gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class RxGateMatrix : public GateMatrix<T> {

public:
  RxGateMatrix( const double theta ) :
      GateMatrix<T>( 1 ) {

    this->set( { + std::cos( theta / 2.0 ),   0.0                     }, 0 );
    this->set( {   0.0                    , - std::sin( theta / 2.0 ) }, 1 );
    this->set( {   0.0                    , - std::sin( theta / 2.0 ) }, 2 );
    this->set( { + std::cos( theta / 2.0 ),   0.0                     }, 3 );

  }

}; // RxGateMatrix

/**
 * @brief y-rotation gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class RyGateMatrix : public GateMatrix<T> {

public:
  RyGateMatrix( const double theta ) :
      GateMatrix<T>( 1 ) {

    this->set( { + std::cos( theta / 2.0 ), 0.0 }, 0 );
    this->set( { - std::sin( theta / 2.0 ), 0.0 }, 1 );
    this->set( { + std::sin( theta / 2.0 ), 0.0 }, 2 );
    this->set( { + std::cos( theta / 2.0 ), 0.0 }, 3 );

  }

}; // RyGateMatrix

/**
 * @brief z-rotation gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class RzGateMatrix : public GateMatrix<T> {

public:
  RzGateMatrix( const double theta ) :
      GateMatrix<T>( 1 ) {

    this->set( { + std::cos( theta / 2.0 ), - std::sin( theta / 2.0 ) }, 0 );
    this->set( {   0.0                    ,   0.0                     }, 1 );
    this->set( {   0.0                    ,   0.0                     }, 2 );
    this->set( { + std::cos( theta / 2.0 ), + std::sin( theta / 2.0 ) }, 3 );

  }

}; // RzGateMatrix

/**
 * @brief tz gate matrix
 * 
 * @tparam T type of matrix
 */
template<typename T> requires is_any<T, cuFloatComplex, cuDoubleComplex>
class TzGateMatrix : public GateMatrix<T> {

public:
  TzGateMatrix( const double theta ) :
      GateMatrix<T>( 1 ) {

    this->set( { 1.0              , 0.0               }, 0 );
    this->set( { 0.0              , 0.0               }, 1 );
    this->set( { 0.0              , 0.0               }, 2 );
    this->set( { std::cos( theta ), std::sin( theta ) }, 3 );

  }

}; // TzGateMatrix

} // namespace qu