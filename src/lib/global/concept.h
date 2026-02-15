/**
 * @file concept.h
 * @author Akira Yoshiizumi
 * @brief define concepts
 * @version 0.1
 * @date 2026-02-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

namespace qu {

/**
 * @brief concept to add restriction for class type ( judge if same class )
 * 
 * @tparam T typename
 * @tparam U typename
 */
template<typename T, typename U>
concept is_same = std::is_same<T, U>::value == true;

/**
 * @brief concept to add restriction for class type ( judge if any class )
 * 
 * @tparam T typename
 * @tparam U enumerate of typename
 */
template <typename T, typename... U>
concept is_any = std::disjunction<std::is_same<T, U>...>::value == true;

/**
 * @brief concept to add restriction for class type ( judge if same class )
 * 
 * @tparam T typename
 * @tparam U enumerate of typename
 */
template <typename T, typename... U>
concept are_same = std::conjunction<std::is_same<T, U>...>::value == true;

/**
 * @brief concept to add restriction for class type ( judge if base class )
 * 
 * @tparam T typename
 * @tparam U typename
 */
template<typename T, typename U>
concept is_base_of = std::is_base_of<T, U>::value == true;

} // namesapce qu