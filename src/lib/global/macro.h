/**
 * @file macro.h
 * @author Akira Yoshiizumi
 * @brief define error-catch macros
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include<custatevec.h>
#include<curand.h>

namespace qu {

// define CUDA error check macro
#define CUDA_SAFE_CALL( func ) \
  do { \
    cudaError_t cuda_err = ( func ); \
    if ( cuda_err != cudaSuccess ) { \
      fprintf( stderr, "  Error : CUDA launch failure ( error code : %d ) is detected.\n  file : %s, function : %s, line %d\n", cuda_err, __FILE__, __func__, __LINE__ ); \
      exit( cuda_err ); \
    } \
  } while ( 0 )

// define CUSTATEVEC error check macro
#define CUSTATEVEC_SAFE_CALL( func ) \
  do { \
    custatevecStatus_t custatevec_status = ( func ); \
    if ( custatevec_status != CUSTATEVEC_STATUS_SUCCESS ) { \
      fprintf( stderr, "  Error : CUSTATEVEC launch failure ( error code : %d ) is detected.\n  file : %s, function : %s, line %d\n", custatevec_status, __FILE__, __func__, __LINE__ ); \
      exit( custatevec_status ); \
    } \
  } while ( 0 )

// define CURAND error check macro
#define CURAND_SAFE_CALL( func ) \
  do { \
    curandStatus_t curand_status = ( func ); \
    if ( curand_status != CURAND_STATUS_SUCCESS ) { \
      fprintf( stderr, "  Error : CURAND launch failure ( error code : %d ) is detected.\n  file : %s, function : %s, line %d\n", curand_status, __FILE__, __func__, __LINE__ ); \
      exit( curand_status ); \
    } \
  } while ( 0 )

} // namespace qu