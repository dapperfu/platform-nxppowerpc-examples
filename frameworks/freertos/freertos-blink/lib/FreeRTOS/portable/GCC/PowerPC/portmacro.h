#ifndef PORTMACRO_H
#define PORTMACRO_H

#ifdef __cplusplus
extern "C" {
#endif

/* PowerPC VLE port settings */
#include <stdint.h>

/* Type definitions */
#define portCHAR        char
#define portFLOAT       float
#define portDOUBLE      double
#define portLONG        long
#define portSHORT       short
#define portSTACK_TYPE  uint32_t
#define portBASE_TYPE   long

typedef portSTACK_TYPE StackType_t;
typedef long BaseType_t;
typedef unsigned long UBaseType_t;

#if( configTICK_USE_TC == 1 )
    typedef uint64_t TickType_t;
    #define portMAX_DELAY ( TickType_t ) 0xffffffffffffffff
#else
    typedef uint32_t TickType_t;
    #define portMAX_DELAY ( TickType_t ) 0xffffffffUL
#endif

/* Critical section macros */
#define portDISABLE_INTERRUPTS()    __asm__ volatile( "wrteei 0" ::: "memory" )
#define portENABLE_INTERRUPTS()     __asm__ volatile( "wrteei 1" ::: "memory" )

#define portENTER_CRITICAL()        vPortEnterCritical()
#define portEXIT_CRITICAL()         vPortExitCritical()

/* Task yield */
#define portYIELD()                 __asm__ volatile( "sc" )

/* Stack growth direction */
#define portSTACK_GROWTH            ( -1 )

/* Task function macros */
#define portTASK_FUNCTION( vFunction, pvParameters ) void vFunction( void *pvParameters )

/* Byte alignment for PowerPC (32-bit aligned) */
#define portBYTE_ALIGNMENT 4
#define portBYTE_ALIGNMENT_MASK (0x0003)

/* TICK_COUNT_TYPE */
#if( configUSE_16_BIT_TICKS == 1 )
    typedef uint16_t TickType_t;
    #define portMAX_DELAY ( TickType_t ) 0xffff
#else
    typedef uint32_t TickType_t;
    #define portMAX_DELAY ( TickType_t ) 0xffffffffUL
#endif

/* Functions provided by port.c */
void vPortEnterCritical( void );
void vPortExitCritical( void );
void vPortYield( void );

#ifdef __cplusplus
}
#endif

#endif /* PORTMACRO_H */
