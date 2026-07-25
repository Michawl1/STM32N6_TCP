/*
 *******************************************************************************
 * @file application.h
 * @author Michael Thompson 
 * @date 23 July 2026
 *
 * @brief This file contains the application for a simple freertos project used
 *        to test the network functionality of the stm32n6.
 * @details
 *
 *******************************************************************************
 */

#pragma once

#ifdef __cplusplus
extern "C" 
{

/**
 * @brief Initializes the application.
 * @pre
 * @post
 * @returns This function performs an operation and does not return a value.
 * @details
 */
void application_init(
    void);

/**
 * @brief Starts the applcation.
 * @pre
 * @post
 * @returns This function performs an operation and does not return a value.
 * @details
 */
void application_start(
    void);

}
#endif