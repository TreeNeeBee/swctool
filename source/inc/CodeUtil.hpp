#ifndef _ARA_SWC_CODEUTIL_H_
#define _ARA_SWC_CODEUTIL_H_

#include "Typedef.hpp"
#include "Path.hpp"

namespace ara 
{
namespace swctool 
{

const static String DEF_UTIL_SWC_Fsm_H_FileName = R"(SWC_Fsm.h)";
const static String DEF_UTIL_SWC_Fsm_H = R"(
/**
 * @file        SWC_Fsm.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_FSM_H_
#define ARA_SWC_FSM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_FsmMacroDefine.h"

typedef bool        ( *ptrSWCFunFSMAction )( void *fsm );
typedef bool        ( *ptrSWCFunTransferCheck )( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );
typedef int32_t     ( *ptrSWCFunTransferAction )( void *fsm );

typedef struct
{
    TYPE_ARA_SWC_FSM_STATE          state;
    ptrSWCFunTransferAction         entry;
    ptrSWCFunTransferAction         routine;
    ptrSWCFunTransferAction         exit;
    uint32_t                        routineInterval;
} SWCFsmStateItem;

typedef struct
{
    TYPE_ARA_SWC_FSM_STATE          curState;
    TYPE_ARA_SWC_FSM_STATE          nextState;
    ptrSWCFunTransferCheck          transCheck;
} SWCFsmTransItem;

typedef struct 
{
    TYPE_ARA_SWC_FSM_STATE          curState;
    TYPE_ARA_SWC_FSM_STATE          preState;
    SWCFsmStateItem*                fsmStateList;
    SWCFsmTransItem*                fsmTransTable;
    ptrSWCFunTransferCheck          fsmCommonCheck;
    uint16_t                        fsmStateSize;
    uint16_t                        fsmTransitionSize;
    uint32_t                        fsmRoutineInterval;
    TYPE_ARA_SWC_FSM_CONTEXT_ID     fsmContextID;
    ptrSWCFunFSMAction              fsmInit;
    ptrSWCFunFSMAction              fsmRoutine;
    ptrSWCFunFSMAction              fsmExit;
} SWCFsmContext;

extern bool                         swcFsmInit( SWCFsmContext* fsm );
extern void                         swcFsmRoutine( SWCFsmContext* fsm );
extern void                         swcFsmExit( SWCFsmContext* fsm );
extern int32_t                      swcFsmTransTo( TYPE_ARA_SWC_FSM_STATE state, bool bForce, SWCFsmContext* fsm );
extern int32_t                      swcFsmGoBack( bool bForce, SWCFsmContext* fsm );

extern TYPE_ARA_SWC_FSM_STATE       swcFsmGetCurState( SWCFsmContext* fsm );
extern TYPE_ARA_SWC_FSM_STATE       swcFsmGetPreState( SWCFsmContext* fsm );
extern void                         swcFsmSetPreState( TYPE_ARA_SWC_FSM_STATE state, SWCFsmContext* fsm );

extern SWCFsmStateItem*             swcFsmGetStateItem( TYPE_ARA_SWC_FSM_STATE state, SWCFsmContext* context );
extern SWCFsmStateItem*             swcFsmGetCurStateItem( SWCFsmContext* context );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_Fsm_C_FileName = R"(SWC_Fsm.c)";
const static String DEF_UTIL_SWC_Fsm_C = R"(
#include "SWC_Fsm.h"

SWCFsmStateItem* swcFsmGetStateItem( TYPE_ARA_SWC_FSM_STATE state, SWCFsmContext* context )
{
    uint8_t index = 0;

    UNUSED( index );

    if ( !context )     return NULL;

    for ( index = 0; index < context->fsmStateSize; ++index ) {
        if ( context->fsmStateList[ index ].state == state ) {
            return &( context->fsmStateList[index] );
        }
    }

    return NULL;
}

SWCFsmStateItem* swcFsmGetCurStateItem( SWCFsmContext* context )
{
    if ( !context )     return NULL;

    return swcFsmGetStateItem( context->curState, context );
}

bool swcFsmInit( SWCFsmContext* context )
{
    if ( context && context->fsmInit )  return ( *( context->fsmInit ) )( context );

    return true;
}

void swcFsmRoutine( SWCFsmContext* context )
{
    SWCFsmStateItem* state = NULL;

    UNUSED( state );

    if ( !context ) return;

    if ( context->fsmRoutine )  ( *( context->fsmRoutine ) )( context );

    state = swcFsmGetCurStateItem( context );

    if ( state && state->routine )  ( *( state->routine ) )( state );
}

void swcFsmExit( SWCFsmContext* context )
{
    SWCFsmStateItem* state = NULL;

    UNUSED( state );

    if ( !context ) return;

    state = swcFsmGetCurStateItem( context );

    if ( state && state->exit )  ( *( state->exit ) )( state );

    if ( context->fsmExit )  ( *( context->fsmExit ) )( context );
}

int32_t swcFsmTransTo( TYPE_ARA_SWC_FSM_STATE state, bool bForce, SWCFsmContext* context )
{
    uint8_t index = 0;
    int32_t ret = -1;   // not match
    bool bTransition = false;
    SWCFsmTransItem *curfsmTransItem = NULL;
    SWCFsmStateItem *curStateItem = NULL;
    SWCFsmStateItem *nextStateItem = NULL;

    UNUSED( bForce );
    UNUSED( index );
    UNUSED( ret );
    UNUSED( bTransition );
    UNUSED( curfsmTransItem );
    UNUSED( curStateItem );
    UNUSED( nextStateItem );

    if ( !context ) return -1;

    if ( ( !bForce ) && ( context->curState == state ) ) return 0;

    //ARA_SWC_LOG_DEBUG( SWC_LOG_FUNC_LOG, " %d swcFsmTransTo from %d -> %d\n", context->fsmContextID, context->curState, state );

    for ( index = 0; index < context->fsmTransitionSize; ++index ) {
        if ( context->fsmTransTable[index].nextState == state ) {
            if ( bForce ) {
                bTransition = true;
                break;
            } else {
                curfsmTransItem = &( context->fsmTransTable[index] );
                if ( ( context->fsmTransTable[index].curState == context->curState ) && 
                            ( !( context->fsmCommonCheck ) || ( ( *( context->fsmCommonCheck  ) ) ( context->curState, state, context ) ) ) && 
                            ( !( curfsmTransItem->transCheck ) || ( ( *( curfsmTransItem->transCheck ) ) ( context->curState, state, context ) ) ) ) {
                    bTransition = true;
                    break;
                }
            }
        }
    }

    if ( bTransition ) {
        curStateItem    = swcFsmGetStateItem( context->curState, context );
        nextStateItem   = swcFsmGetStateItem( state, context );

        if ( curStateItem && curStateItem->exit ) {
            // call exit action for cur state
            ( *( curStateItem->exit ) ) ( curStateItem );
        }

        if ( nextStateItem && nextStateItem->entry ) {
            // call entry action for next state
            ret = ( *( nextStateItem->entry ) ) ( nextStateItem );
        }

        // update state
        if ( context->curState != state ) {
            context->preState = context->curState;
        }
        context->curState = state;
    }

    return ret;
}

int32_t swcFsmGoBack( bool bForce, SWCFsmContext* context )
{
    if ( !context )     return -1;

    return swcFsmTransTo( context->preState, bForce, context );
}

TYPE_ARA_SWC_FSM_STATE swcFsmGetCurState( SWCFsmContext* context )
{
    if ( !context )     return DEF_ARA_SWC_FSM_STATE_INVALID;

    return context->curState;
}

TYPE_ARA_SWC_FSM_STATE swcFsmGetPreState( SWCFsmContext* context )
{
    if ( !context )     return DEF_ARA_SWC_FSM_STATE_INVALID;

    return context->preState;
}

void swcFsmSetPreState( TYPE_ARA_SWC_FSM_STATE state, SWCFsmContext* context )
{
    if ( !context )     return;

    context->preState = state;
}

)";

const static String DEF_UTIL_SWC_FsmMacroDefine_H_FileName = R"(SWC_FsmMacroDefine.h)";
const static String DEF_UTIL_SWC_FsmMacroDefine_H = R"(
/**
 * @file        SWC_FsmMacroDefine.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_FSMMACRODEFINE_H_
#define ARA_SWC_FSMMACRODEFINE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_Typedef.h"

typedef uint32_t                                DEF_SWC_FSM_CONTEXT_ID;

#define DEF_SWC_FSM_CONTEXT_ID_RESERVE          ( ( DEF_SWC_FSM_CONTEXT_ID )0U )

#define DECLARE_SWC_FSM_CONTEXT( _name, _fsmID, _fsmStateList, _fsmTransTable, _fsmCommonCheck, _fsmInitState, _fsmRoutineInterval, _fsmInit, _fsmRoutine, _fsmExit ) \
    static SWCFsmStateItem s_fsmState##_name[] = {_fsmStateList}; \
    static SWCFsmTransItem s_fsmTransTable##_name[] = {_fsmTransTable}; \
    static SWCFsmContext s_fsmContext##_name = { \
        .curState               = _fsmInitState, \
        .preState               = _fsmInitState, \
        .fsmStateList           = ( s_fsmState##_name ), \
        .fsmTransTable          = ( s_fsmTransTable##_name ), \
        .fsmCommonCheck         = _fsmCommonCheck, \
        .fsmStateSize           = sizeof( s_fsmState##_name ) / sizeof( SWCFsmStateItem ), \
        .fsmTransitionSize      = sizeof( s_fsmTransTable##_name ) / sizeof( SWCFsmTransItem ), \
        .fsmRoutineInterval     = _fsmRoutineInterval, \
        .fsmContextID           = _fsmID, \
        .fsmInit                = _fsmInit, \
        .fsmRoutine             = _fsmRoutine, \
        .fsmExit                = _fsmExit \
    };

#define DECLARE_SWC_FSM_CONTEXT_REF( _name ) ( &( s_fsmContext##_name ) )

#define DECLARE_SWC_FSM_STATE( _state, _entry, _routine, _exit, _routineInterval ) \
    { \
        .state                  = _state, \
        .entry                  = _entry, \
        .routine                = _routine, \
        .exit                   = _exit, \
        .routineInterval        = _routineInterval \
    }

#define DECLARE_SWC_FSM_TRANSITION( _curState, _nextState, _transCheck ) \
    { \
        .curState               = _curState, \
        .nextState              = _nextState, \
        .transCheck             = _transCheck \
    }

#define DECLARE_SWC_FSM_STATES(...)        __VA_ARGS__
#define DECLARE_SWC_FSM_TRANSITIONS(...)   __VA_ARGS__

#define DEF_ARA_SWC_FSM_STATE_INVALID      0xFF

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_LogHelper_H_FileName = R"(SWC_LogHelper.h)";
const static String DEF_UTIL_SWC_LogHelper_H = R"(
/**
 * @file        SWC_LogHelper.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_LOGHELPER_H_
#define ARA_SWC_LOGHELPER_H_

#ifdef __cplusplus
extern "C" {
#endif
#include "SWC_LogMacroDefine.h"

#ifndef SWC_LOG_MAX_SIZE
#define SWC_LOG_MAX_SIZE 128
#endif

extern const char*  swcBaseName( const char *filename );
extern void         swcHex2String( char* desBuf, const uint8_t* hexArray, uint8_t size );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_LogHelper_C_FileName = R"(SWC_LogHelper.c)";
const static String DEF_UTIL_SWC_LogHelper_C = R"(
#include "SWC_LogHelper.h"
#include <stdarg.h>
#ifdef ARA_SWC_BUILD_WITH_PLATFORM
// $rem: provide with function snprintf$
#else
#include <stdio.h>
#endif

const char* swcBaseName( const char *filename )
{
    char *p = NULL;
#ifdef _WIN32 // Windows
    p = strrchr( filename, '\\' );
#else
    p = strrchr( filename, '/' );
#endif
    return p ? p + 1 : filename;
}

void swcHex2String( char* desBuf, const uint8_t* hexArray, uint8_t size )
{
    uint8_t index   = 0;
    uint8_t desSize = 0;

    desSize = DECLARE_SWC_MIN( size * 3, SWC_LOG_MAX_SIZE );
    char* endOfBuf = desBuf + desSize;
    memset( desBuf, 0, 128 );
    for ( index = 0; index < size; ++index ) {
        if ( ( desBuf + 5 ) < endOfBuf )  {
            desBuf += sprintf( desBuf, ":" );
            desBuf += sprintf( desBuf, "%02x", hexArray[index] );
        }
    }
}

)";

const static String DEF_UTIL_SWC_LogMacroDefine_H_FileName = R"(SWC_LogMacroDefine.h)";
const static String DEF_UTIL_SWC_LogMacroDefine_H = R"(
/**
 * @file        SWC_LogMacroDefine.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_LOGMACRODEFINE_H_
#define ARA_SWC_LOGMACRODEFINE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_Typedef.h"

typedef uint8_t                         SWC_LOG_LEVEL;
typedef uint32_t                        SWC_LOG_FUNC_ID;

#define SWC_LOG_LEVEL_0FF               (0u)
#define SWC_LOG_LEVEL_FATAL             (1u)
#define SWC_LOG_LEVEL_ERROR             (2u)
#define SWC_LOG_LEVEL_WARN              (3u)
#define SWC_LOG_LEVEL_INFO              (4u)
#define SWC_LOG_LEVEL_DEBUG             (5u)
#define SWC_LOG_LEVEL_VERBOSE           (6u)

#define SWC_LOG_FUNC_ALL                ( ( SWC_LOG_FUNC_ID )0xFFFFFFFFU )
#define SWC_LOG_FUNC_DEFAULT            ( ( SWC_LOG_FUNC_ID )1U << 0U )
#define SWC_LOG_FUNC_RESERVE1           ( ( SWC_LOG_FUNC_ID )1U << 1U )
#define SWC_LOG_FUNC_RESERVE2           ( ( SWC_LOG_FUNC_ID )1U << 2U )
#define SWC_LOG_FUNC_RESERVE3           ( ( SWC_LOG_FUNC_ID )1U << 3U )
#define SWC_LOG_FUNC_RESERVE4           ( ( SWC_LOG_FUNC_ID )1U << 4U )
#define SWC_LOG_FUNC_RESERVE5           ( ( SWC_LOG_FUNC_ID )1U << 5U )
#define SWC_LOG_FUNC_RESERVE6           ( ( SWC_LOG_FUNC_ID )1U << 6U )
#define SWC_LOG_FUNC_RESERVE7           ( ( SWC_LOG_FUNC_ID )1U << 7U )
#define SWC_LOG_FUNC_RESERVE8           ( ( SWC_LOG_FUNC_ID )1U << 8U )
#define SWC_LOG_FUNC_RESERVE9           ( ( SWC_LOG_FUNC_ID )1U << 9U )
#define SWC_LOG_FUNC_RESERVE10          ( ( SWC_LOG_FUNC_ID )1U << 10U )
#define SWC_LOG_FUNC_RESERVE11          ( ( SWC_LOG_FUNC_ID )1U << 11U )
#define SWC_LOG_FUNC_RESERVE12          ( ( SWC_LOG_FUNC_ID )1U << 12U )
#define SWC_LOG_FUNC_RESERVE13          ( ( SWC_LOG_FUNC_ID )1U << 13U )
#define SWC_LOG_FUNC_RESERVE14          ( ( SWC_LOG_FUNC_ID )1U << 14U )
#define SWC_LOG_FUNC_RESERVE15          ( ( SWC_LOG_FUNC_ID )1U << 15U )
#define SWC_LOG_FUNC_RESERVE16          ( ( SWC_LOG_FUNC_ID )1U << 16U )
#define SWC_LOG_FUNC_RESERVE17          ( ( SWC_LOG_FUNC_ID )1U << 17U )
#define SWC_LOG_FUNC_RESERVE18          ( ( SWC_LOG_FUNC_ID )1U << 18U )
#define SWC_LOG_FUNC_RESERVE19          ( ( SWC_LOG_FUNC_ID )1U << 19U )
#define SWC_LOG_FUNC_RESERVE20          ( ( SWC_LOG_FUNC_ID )1U << 20U )
#define SWC_LOG_FUNC_RESERVE21          ( ( SWC_LOG_FUNC_ID )1U << 21U )
#define SWC_LOG_FUNC_RESERVE22          ( ( SWC_LOG_FUNC_ID )1U << 22U )
#define SWC_LOG_FUNC_RESERVE23          ( ( SWC_LOG_FUNC_ID )1U << 23U )
#define SWC_LOG_FUNC_RESERVE24          ( ( SWC_LOG_FUNC_ID )1U << 24U )
#define SWC_LOG_FUNC_RESERVE25          ( ( SWC_LOG_FUNC_ID )1U << 25U )
#define SWC_LOG_FUNC_RESERVE26          ( ( SWC_LOG_FUNC_ID )1U << 26U )
#define SWC_LOG_FUNC_RESERVE27          ( ( SWC_LOG_FUNC_ID )1U << 27U )
#define SWC_LOG_FUNC_RESERVE28          ( ( SWC_LOG_FUNC_ID )1U << 28U )
#define SWC_LOG_FUNC_RESERVE29          ( ( SWC_LOG_FUNC_ID )1U << 29U )
#define SWC_LOG_FUNC_RESERVE30          ( ( SWC_LOG_FUNC_ID )1U << 30U )
#define SWC_LOG_FUNC_RESERVE31          ( ( SWC_LOG_FUNC_ID )1U << 31U )

// === add for new implement ===
#define SWC_LOG_FUNC_MODULE_A           ( ( SWC_LOG_FUNC_ID )1U << 25U )
#define SWC_LOG_FUNC_MODULE_B           ( ( SWC_LOG_FUNC_ID )1U << 26U )

#define SWC_LOG_ENABLE                  true
#define SWC_LOG_DISABLE                 false

#if defined( ARA_SWC_BUILD_WITH_LOG_FPRINTF )
#include <stdio.h>
#define ARA_SWC_LOG_BASE( _logLevel, _functionID, fmt, ... ) \
        do { fprintf( stderr, "[%s: %d]"fmt, __FILE__, __LINE__, ##__VA_ARGS__ ); } while (0)
#else
#define ARA_SWC_LOG_BASE( _logLevel, _functionID, _format, ... ) \
        do { ( void )swcLogTrace( _logLevel, _functionID, _format, ##__VA_ARGS__ ); } while (0)
#endif

#define ARA_SWC_LOG_VERBOSE( _functionID, _format, ... )                ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_VERBOSE, _functionID, "[Verbose]"_format, ##__VA_ARGS__ )
#define ARA_SWC_LOG_DEBUG( _functionID, _format, ...)                   ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_DEBUG, _functionID, "[Debug]"_format, ##__VA_ARGS__ )
#define ARA_SWC_LOG_INFO( _functionID, _format, ... )                   ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_INFO, _functionID, "[Info]"_format, ##__VA_ARGS__ )
#define ARA_SWC_LOG_WARN( _functionID, _format, ... )                   ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_WARN, _functionID, "[Warn]"_format, ##__VA_ARGS__ )
#define ARA_SWC_LOG_ERROR( _functionID, _format, ... )                  ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_ERROR, _functionID, "[Error]"_format, ##__VA_ARGS__ )
#define ARA_SWC_LOG_FATAL( _functionID, _format, ... )                  ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_FATAL, _functionID, "[Fatal]"_format, ##__VA_ARGS__ )

#define ARA_SWC_LOG_VERBOSE_WITH_FL( _functionID, _format, ... )        ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_VERBOSE, _functionID, "[Verbose][%s:%d]"_format, swcBaseName( __FILE__ ), __LINE__, ##__VA_ARGS__ )
#define ARA_SWC_LOG_DEBUG_WITH_FL( _functionID, _format, ...)           ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_DEBUG, _functionID, "[Debug][%s:%d]"_format, swcBaseName( __FILE__ ), __LINE__, ##__VA_ARGS__ )
#define ARA_SWC_LOG_INFO_WITH_FL( _functionID, _format, ... )           ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_INFO, _functionID, "[Info][%s:%d]"_format, swcBaseName( __FILE__ ), __LINE__, ##__VA_ARGS__ )
#define ARA_SWC_LOG_WARN_WITH_FL( _functionID, _format, ... )           ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_WARN, _functionID, "[Warn][%s:%d]"_format, swcBaseName( __FILE__ ), __LINE__, ##__VA_ARGS__ )
#define ARA_SWC_LOG_ERROR_WITH_FL( _functionID, _format, ... )          ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_ERROR, _functionID, "[Error][%s:%d]"_format, swcBaseName( __FILE__ ), __LINE__, ##__VA_ARGS__ )
#define ARA_SWC_LOG_FATAL_WITH_FL( _functionID, _format, ... )          ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_FATAL, _functionID, "[Fatal][%s:%d]"_format, swcBaseName( __FILE__ ), __LINE__, ##__VA_ARGS__ )

extern uint32_t ui32_Task_1ms_core0;
#define ARA_SWC_LOG_VERBOSE_WITH_FLT( _functionID, _format, ... )       ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_VERBOSE, _functionID, "[Verbose][%s:%d]%d:"_format, swcBaseName( __FILE__ ), __LINE__, ui32_Task_1ms_core0, ##__VA_ARGS__ )
#define ARA_SWC_LOG_DEBUG_WITH_FLT( _functionID, _format, ...)          ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_DEBUG, _functionID, "[Debug][%s:%d]%d:"_format, swcBaseName( __FILE__ ), __LINE__, ui32_Task_1ms_core0, ##__VA_ARGS__ )
#define ARA_SWC_LOG_INFO_WITH_FLT( _functionID, _format, ... )          ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_INFO, _functionID, "[Info][%s:%d]%d:"_format, swcBaseName( __FILE__ ), __LINE__, ui32_Task_1ms_core0, ##__VA_ARGS__ )
#define ARA_SWC_LOG_WARN_WITH_FLT( _functionID, _format, ... )          ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_WARN, _functionID, "[Warn][%s:%d]%d:"_format, swcBaseName( __FILE__ ), __LINE__, ui32_Task_1ms_core0, ##__VA_ARGS__ )
#define ARA_SWC_LOG_ERROR_WITH_FLT( _functionID, _format, ... )         ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_ERROR, _functionID, "[Error][%s:%d]%d:"_format, swcBaseName( __FILE__ ), __LINE__, ui32_Task_1ms_core0, ##__VA_ARGS__ )
#define ARA_SWC_LOG_FATAL_WITH_FLT( _functionID, _format, ... )         ARA_SWC_LOG_BASE( SWC_LOG_LEVEL_FATAL, _functionID, "[Fatal][%s:%d]%d:"_format, swcBaseName( __FILE__ ), __LINE__, ui32_Task_1ms_core0, ##__VA_ARGS__ )

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_LogTrace_H_FileName = R"(SWC_LogTrace.h)";
const static String DEF_UTIL_SWC_LogTrace_H = R"(
/**
 * @file        SWC_LogTrace.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_LOGTRACE_H_
#define ARA_SWC_LOGTRACE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_LogMacroDefine.h"
#include "SWC_LogHelper.h"

extern int8_t           swcSetLogLevel( SWC_LOG_LEVEL logLevel );
extern SWC_LOG_LEVEL    swcGetLogLevel( void );

extern int8_t           swcSetFunctionFilter( SWC_LOG_FUNC_ID functionFilter );
extern SWC_LOG_FUNC_ID  swcGetFunctionFilter( void );

extern int8_t           swcEnableFunction( SWC_LOG_FUNC_ID functionID );
extern int8_t           swcDisableFunction( SWC_LOG_FUNC_ID functionID );
extern bool             swcIsFunctionEnabled( SWC_LOG_FUNC_ID functionID );

extern int8_t           swcLogInit( void );
extern int8_t           swcLogTrace( SWC_LOG_LEVEL logLevel, SWC_LOG_FUNC_ID functionID, const char *format, ... );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_Platform_H_FileName = R"(SWC_Platform.h)";
const static String DEF_UTIL_SWC_Platform_H = R"(
/**
 * @file        SWC_Platform.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_PLATFORM_H_
#define ARA_SWC_PLATFORM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

//#define ARA_SWC_BUILD_WITH_PLATFORM
//#define ARA_SWC_BUILD_WITH_PLATFORM_COM
//#define ARA_SWC_BUILD_WITH_PLATFORM_RTE
//#define ARA_SWC_BUILD_WITH_SIGNAL_FORMAT
//#define ARA_SWC_BUILD_WITH_MOCK

// #ifndef __cplusplus
// #undef bool
// typedef _Bool bool;
// #endif

// DEF_SWC_INNER_LIBRARY_VERSION_MAGIC % 100 is the sub-minor version
// DEF_SWC_INNER_LIBRARY_VERSION_MAGIC / 100 % 1000 is the minor version
// DEF_SWC_INNER_LIBRARY_VERSION_MAGIC / 100000 is the major version
#define DEF_SWC_LIBRARY_VERSION_MAGIC    100        // 0.1.0

#ifndef SWC_PLATFORM_VERSION_MAX_SIZE
#define SWC_PLATFORM_VERSION_MAX_SIZE 128
#endif

extern const uint8_t*   swcGetModuleVersion( void );
extern const char*      swcGetModuleVersionString( void );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_Platform_C_FileName = R"(SWC_Platform.c)";
const static String DEF_UTIL_SWC_Platform_C = R"(
#include "SWC_Platform.h"

static uint8_t  s_innerLibraryVersion[4]        = { 0, 0, 0, 0 };
static char     s_innerLibraryVersionString[16] = { "0.0.0" };

const uint8_t* swcGetModuleVersion( void )
{
    s_innerLibraryVersion[0] = DEF_SWC_LIBRARY_VERSION_MAGIC / 100000;
    s_innerLibraryVersion[1] = DEF_SWC_LIBRARY_VERSION_MAGIC / 100 % 1000;
    s_innerLibraryVersion[2] = DEF_SWC_LIBRARY_VERSION_MAGIC % 100;

    return s_innerLibraryVersion;
}

const char* swcGetModuleVersionString( void )
{
    #define DEF_INNER_VERSION_PRE   "maj.min.ch"
    memset( s_innerLibraryVersionString, 0, sizeof( DEF_INNER_VERSION_PRE ) + 1 );
    s_innerLibraryVersionString[ 0 ]    = ( char )( ( ( DEF_SWC_LIBRARY_VERSION_MAGIC / 100000 ) / 100 % 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 1 ]    = ( char )( ( ( DEF_SWC_LIBRARY_VERSION_MAGIC / 100000 ) % 100 / 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 2 ]    = ( char )( ( ( DEF_SWC_LIBRARY_VERSION_MAGIC / 100000 ) % 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 3 ]    = '.';

    s_innerLibraryVersionString[ 4 ]    = ( char )( ( (  DEF_SWC_LIBRARY_VERSION_MAGIC / 100 % 1000 ) / 100 % 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 5 ]    = ( char )( ( (  DEF_SWC_LIBRARY_VERSION_MAGIC / 100 % 1000 ) % 100 / 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 6 ]    = ( char )( ( (  DEF_SWC_LIBRARY_VERSION_MAGIC / 100 % 1000 ) % 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 7 ]    = '.';

    s_innerLibraryVersionString[ 8 ]    = ( char )( ( (  DEF_SWC_LIBRARY_VERSION_MAGIC % 100 ) / 10 ) + 48 /*'0'*/ );
    s_innerLibraryVersionString[ 9 ]    = ( char )( ( (  DEF_SWC_LIBRARY_VERSION_MAGIC % 100 ) % 10 ) + 48 /*'0'*/ );

    return s_innerLibraryVersionString;
}

)";

const static String DEF_UTIL_SWC_SignalAdapter_H_FileName = R"(SWC_SignalAdapter.h)";
const static String DEF_UTIL_SWC_SignalAdapter_H = R"(
/**
 * @file        SWC_SignalAdapter.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_SIGNALADAPTER_H_
#define ARA_SWC_SIGNALADAPTER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_Typedef.h"

#define DEF_SWC_LEFTBRACKET                             (
#define DECLARE_SWC_REMOVE_BRACKET( ... )               __VA_ARGS__

#define DEF_SWC_UPPERCASE_Signal                        SIGNAL
#define DEF_SWC_UPPERCASE_Internal                      INTERNAL
#define DEF_SWC_UPPERCASE( X )                          DEF_SWC_UPPERCASE_##X

#define DEF_SWC_SIGNAL_INVALID_ID                       ( 0xFFFFU )
#define DEF_SWC_SIGNAL_CHANEL_MAX_SIZE                  ( 32U )

#define DEF_SWC_SIGNAL_CHECK_NONE                       ( 0U )
#define DEF_SWC_SIGNAL_CHECK_CLEAN                      ( ( uint8_t )1U << 0U )
#define DEF_SWC_SIGNAL_CHECK_RESET                      ( ( uint8_t )1U << 1U )

// ========= signal start ========= 
#define DECLARE_SWC_SIGNAL_LIST( ... )                  ( __VA_ARGS__ )
#define DECLARE_SWC_SIGNAL_CHECK( X )                   ( X )
#define DECLARE_SWC_SIGNAL_VALUE_TYPE( type )           ( type )

// Physical value = signal value * factor + offset
#define DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL( _physicalValue, _factor, _offset, _valueType )        DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL_##_valueType( _physicalValue, _factor, _offset )
#define DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL( _signalValue, _factor, _offset, _valueType )          DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL_##_valueType( _signalValue, _factor, _offset )

#define DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL_bool( _physicalValue, _factor, _offset )               DECLARE_SWC_FLOAT_TO_INT( ( float )( ( _physicalValue ) - ( _offset ) ) / ( _factor ), bool )
#define DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL_uint8_t( _physicalValue, _factor, _offset )            DECLARE_SWC_FLOAT_TO_INT( ( float )( ( _physicalValue ) - ( _offset ) ) / ( _factor ), uint8_t )
#define DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL_uint16_t( _physicalValue, _factor, _offset )           DECLARE_SWC_FLOAT_TO_INT( ( float )( ( _physicalValue ) - ( _offset ) ) / ( _factor ), uint16_t )
#define DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL_uint32_t( _physicalValue, _factor, _offset )           DECLARE_SWC_FLOAT_TO_INT( ( float )( ( _physicalValue ) - ( _offset ) ) / ( _factor ), uint32_t )

#define DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL_bool( _signalValue, _factor, _offset )                 DECLARE_SWC_FLOAT_TO_INT( ( ( float )( _signalValue ) ) * ( _factor ) + ( _offset ), bool )
#define DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL_uint8_t( _signalValue, _factor, _offset )              DECLARE_SWC_FLOAT_TO_TYPE( ( ( float )( _signalValue ) ) * ( _factor ) + ( _offset ), uint8_t )
#define DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL_uint16_t( _signalValue, _factor, _offset )             DECLARE_SWC_FLOAT_TO_TYPE( ( ( float )( _signalValue ) ) * ( _factor ) + ( _offset ), uint16_t )
#define DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL_uint32_t( _signalValue, _factor, _offset )             DECLARE_SWC_FLOAT_TO_TYPE( ( ( float )( _signalValue ) ) * ( _factor ) + ( _offset ), uint32_t )
#define DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL_float( _signalValue, _factor, _offset )                ( ( ( float )( _signalValue ) ) * ( _factor ) + ( _offset ) )

#define DECLARE_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value )                       DEF_##_type##_##_moduleName##_##_signalName##_##_value

#define DECLARE_SWC_SIGNAL_DEF_VALUE( _moduleName, _signalName, _value )                            DECLARE_SWC_BASE_DEF_VALUE( Signal, _moduleName, _signalName, _value )
#define DECLARE_SWC_INTERNAL_DEF_VALUE( _moduleName, _signalName, _value )                          DECLARE_SWC_BASE_DEF_VALUE( Internal, _moduleName, _signalName, _value )
#define DECLARE_SWC_RTE_DEF_VALUE( _moduleName, _signalName, _value )                               DECLARE_SWC_BASE_DEF_VALUE( Rte, _moduleName, _signalName, _value )
#define DECLARE_SWC_COM_DEF_VALUE( _moduleName, _signalName, _value )                               DECLARE_SWC_BASE_DEF_VALUE( Com, _moduleName, _signalName, _value )
#define DECLARE_SWC_SIM_DEF_VALUE( _moduleName, _signalName, _value )                               DECLARE_SWC_BASE_DEF_VALUE( Sim, _moduleName, _signalName, _value )

#define SET_SWC_BASE_VALUE( _type, _moduleName, _signalName, _value )  \
            set##_type##_moduleName##_signalName( _value )

#define SET_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value )  \
            set##_type##_moduleName##_signalName( DECLARE_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value ) )

#define GET_SWC_BASE_VALUE( _type, _moduleName, _signalName )  \
            get##_type##_moduleName##_signalName()

#define GET_SWC_BASE_PRE_VALUE( _type, _moduleName, _signalName )  \
            get##_type##_moduleName##Pre##_signalName()

#define CHECK_SWC_BASE_VALUE( _type, _moduleName, _signalName, _value )  \
            ( get##_type##_moduleName##_signalName() == _value )

#define CHECK_SWC_BASE_NOT_VALUE( _type, _moduleName, _signalName, _value )  \
            ( get##_type##_moduleName##_signalName() != _value )

#define CHECK_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value )  \
            ( get##_type##_moduleName##_signalName() == DECLARE_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value ) )

#define CHECK_SWC_BASE_NOT_DEF_VALUE( _type, _moduleName, _signalName, _value )  \
            ( get##_type##_moduleName##_signalName() != DECLARE_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value ) )

#define CHECK_SWC_BASE_DEF_PRE_VALUE( _type, _moduleName, _signalName, _value )  \
            ( get##_type##_moduleName##Pre##_signalName() == DECLARE_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value ) )

#define CHECK_SWC_BASE_NOT_DEF_PRE_VALUE( _type, _moduleName, _signalName, _value )  \
            ( get##_type##_moduleName##Pre##_signalName() != DECLARE_SWC_BASE_DEF_VALUE( _type, _moduleName, _signalName, _value ) )

#define CHECK_SWC_BASE_UPDATE( _type, _moduleName, _signalName )  \
            check##_type##_moduleName##Update##_signalName( DEF_SWC_SIGNAL_CHECK_NONE )

#define CHECK_SWC_BASE_UPDATE_AND_CLEAN( _type, _moduleName, _signalName )  \
            check##_type##_moduleName##Update##_signalName( DEF_SWC_SIGNAL_CHECK_CLEAN )

#define CHECK_SWC_BASE_UPDATE_AND_RESET( _type, _moduleName, _signalName )  \
            check##_type##_moduleName##Update##_signalName( DEF_SWC_SIGNAL_CHECK_RESET )

#define CHECK_SWC_BASE_UPDATE_CLEAN_AND_RESET( _type, _moduleName, _signalName )  \
            check##_type##_moduleName##Update##_signalName( DEF_SWC_SIGNAL_CHECK_CLEAN | DEF_SWC_SIGNAL_CHECK_RESET )

#if defined( ARA_SWC_BUILD_WITH_PLATFORM_RTE )
    #define DECLARE_SWC_FORMAT_RECEIVE_FUNC( _portName, _deName, _value )           Rte_Read_##_portName##_##_deName( _value )
    #define DECLARE_SWC_FORMAT_SEND_FUNC( _portName, _deName, _value )              Rte_Write_##_portName##_##_deName( _value )
#else
    #define DECLARE_SWC_FORMAT_RECEIVE_FUNC( _portName, _deName, _value )           ( ( Std_ReturnType )0u )        // RTE_E_OK
    #define DECLARE_SWC_FORMAT_SEND_FUNC( _portName, _deName, _value )              ( ( Std_ReturnType )0u )        // RTE_E_OK
#endif

// typedef  Std_ReturnType ( *ptrRteReadFunc_uint8_t )( uint8_t* data );
// typedef  Std_ReturnType ( *ptrRteReadFunc_uint16_t )( uint16_t* data );
// typedef  Std_ReturnType ( *ptrRteReadFunc_uint32_t )( uint32_t* data );
// typedef  Std_ReturnType ( *ptrRteReadFunc_bool )( bool* data );
// typedef  Std_ReturnType ( *ptrRteWriteFunc_uint8_t )( const uint8_t* data );
// typedef  Std_ReturnType ( *ptrRteWriteFunc_uint16_t )( const uint16_t* data );
// typedef  Std_ReturnType ( *ptrRteWriteFunc_uint32_t )( const uint32_t* data );
// typedef  Std_ReturnType ( *ptrRteWriteFunc_bool )( const bool* data );

#define DECLARE_SWC_EXPORT( _moduleName, _signalName, _valueType ) \
    extern _valueType   get##_moduleName##_signalName( void ); \
    extern _valueType   get##_moduleName##Pre##_signalName( void ); \
    extern bool         check##_moduleName##Update##_signalName();

#define DECLARE_SWC_EXPORT_IMP( _type, _moduleName, _signalName, _valueType ) \
    _valueType get##_moduleName##_signalName( void ) \
    { \
        return get##_type##_moduleName##_signalName(); \
    } \
    _valueType get##_moduleName##Pre##_signalName( void ) \
    { \
        return get##_type##_moduleName##Pre##_signalName(); \
    } \
    bool check##_moduleName##Update##_signalName() \
    { \
        return check##_type##_moduleName##Update##_signalName( DEF_SWC_SIGNAL_CHECK_NONE ); \
    }

#define DECLARE_SWC_BASE( _type, _moduleName, _signalName, _valueType, _signalType ) \
    extern _valueType   get##_type##_moduleName##_signalName( void ); \
    extern _valueType   get##_type##_moduleName##Pre##_signalName( void ); \
    extern void         set##_type##_moduleName##_signalName( _valueType value ); \
    extern bool         check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag );

#define DECLARE_SWC_SIGNAL( _moduleName, _signalName, _valueType, _signalType )     DECLARE_SWC_BASE( Signal, _moduleName, _signalName, _valueType, _signalType )
#define DECLARE_SWC_INTERNAL( _moduleName, _signalName, _valueType, _signalType )   DECLARE_SWC_BASE( Internal, _moduleName, _signalName, _valueType, _signalType )

#define DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue = 0; \
        innerValue = value; \
        if ( innerValue != s_##_type##_moduleName##_signalName ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }

#define DECLARE_SWC_IMP_BASE_SIM_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#define DECLARE_SWC_IMP_BASE_SIM_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#ifdef ARA_SWC_BUILD_WITH_SIGNAL_FORMAT
#define DECLARE_SWC_IMP_BASE_INTERNAL_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType  innerValue          = value; \
        _signalType innerSignalValue    = DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL( innerValue, _factor, _offset, _signalType ); \
        if ( _check ) { \
            if ( ( innerValue != s_##_type##_moduleName##_signalName ) ) { \
                s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
                s_##_type##_moduleName##_signalName         = innerValue; \
                s_##_type##_moduleName##Update##_signalName = true; \
            } \
            ( void )_sendFunc( ( _signalType )innerSignalValue ); \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#else
#define DECLARE_SWC_IMP_BASE_INTERNAL_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue = value; \
        if ( _check ) { \
            if ( ( innerValue != s_##_type##_moduleName##_signalName ) ) { \
                s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
                s_##_type##_moduleName##_signalName         = innerValue; \
                s_##_type##_moduleName##Update##_signalName = true; \
            } \
            ( void )_sendFunc( innerValue ); \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#endif

#ifdef ARA_SWC_BUILD_WITH_SIGNAL_FORMAT
#define DECLARE_SWC_IMP_BASE_INTERNAL_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        _valueType innerValue = s_##_type##_moduleName##_signalName; \
        _signalType innerSignalValue = ( _signalType )( _receiveFunc() ); \
        innerValue = DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL( innerSignalValue, _factor, _offset, _valueType ); \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue = 0; \
        innerValue = value; \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check )  ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#else
#define DECLARE_SWC_IMP_BASE_INTERNAL_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        _valueType innerValue = s_##_type##_moduleName##_signalName; \
        innerValue = ( _valueType )( _receiveFunc() ); \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue = 0; \
        innerValue = value; \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check )  ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#endif

#ifdef ARA_SWC_BUILD_WITH_PLATFORM_COM
#ifdef ARA_SWC_BUILD_WITH_SIGNAL_FORMAT
#define DECLARE_SWC_IMP_BASE_COM_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue           = 0; \
        _signalType innerSignalValue    = 0; \
        TYPE_ARA_SWC_CanSignalID innerSignalTxList[DEF_SWC_SIGNAL_CHANEL_MAX_SIZE] = { _signalTxList }; \
        uint8_t innerIndex = 0; \
        UNUSED( innerSignalTxList ); \
        UNUSED( innerIndex ); \
        innerValue = value; \
        innerSignalValue = DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL( innerValue, _factor, _offset, _signalType ); \
        if ( _check ) { \
            if ( innerValue != s_##_type##_moduleName##_signalName ) { \
                s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
                s_##_type##_moduleName##_signalName         = innerValue; \
                s_##_type##_moduleName##Update##_signalName = true; \
            } \
            for ( innerIndex = _signalTxCount; innerIndex > 0 ; --innerIndex ) { \
                Com_SendSignal( innerSignalTxList[innerIndex], &innerSignalValue ); \
            } \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }

#define DECLARE_SWC_IMP_BASE_COM_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName = _defaultValue;   \
    static _valueType s_##_type##_moduleName##_signalName = _defaultValue;   \
    static bool s_##_type##_moduleName##Update##_signalName = false;   \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        _valueType innerValue                           = s_##_type##_moduleName##_signalName; \
        _signalType innerSignalValue                    = 0; \
        TYPE_ARA_SWC_CanSignalID innerSignalRx          = _signalRx; \
        StatusType comstatus                            = E_NOT_OK; \
        UNUSED( innerSignalRx ); \
        UNUSED( innerSignalValue ); \
        UNUSED( comstatus ); \
        if ( _signalRx == DEF_SWC_SIGNAL_INVALID_ID ) { \
            return innerValue;\
        } \
        comstatus = Com_ReceiveSignal( ( Com_SignalIdType )_signalRx, &innerSignalValue ); \
        if ( ( ( VAR( StatusType, AUTOMATIC ) )E_OK ) != comstatus ) { \
            return innerValue; \
        } \
        innerValue = DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL( innerSignalValue, scaling, offset, _valueType ); \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue           = 0; \
        _signalType innerSignalValue    = 0; \
        innerValue = value; \
        innerSignalValue = DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL( innerValue, _factor, _offset, _signalType ); \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        void get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#else
#define DECLARE_SWC_IMP_BASE_COM_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue           = 0; \
        TYPE_ARA_SWC_CanSignalID innerSignalTxList[DEF_SWC_SIGNAL_CHANEL_MAX_SIZE] = { _signalTxList }; \
        uint8_t innerIndex = 0; \
        UNUSED( innerSignalTxList ); \
        UNUSED( innerIndex ); \
        innerValue = value; \
        if ( _check ) { \
            if ( innerValue != s_##_type##_moduleName##_signalName ) { \
                s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
                s_##_type##_moduleName##_signalName         = innerValue; \
                s_##_type##_moduleName##Update##_signalName = true; \
            } \
            for ( innerIndex = _signalTxCount; innerIndex > 0 ; --innerIndex ) { \
                Com_SendSignal( innerSignalTxList[innerIndex], &innerValue ); \
            } \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }

#define DECLARE_SWC_IMP_BASE_COM_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName = _defaultValue;   \
    static _valueType s_##_type##_moduleName##_signalName = _defaultValue;   \
    static bool s_##_type##_moduleName##Update##_signalName = false;   \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        _valueType innerValue                           = s_##_type##_moduleName##_signalName; \
        TYPE_ARA_SWC_CanSignalID innerSignalRx          = _signalRx; \
        StatusType comstatus                            = E_NOT_OK; \
        UNUSED( innerSignalRx ); \
        UNUSED( comstatus ); \
        if ( _signalRx == DEF_SWC_SIGNAL_INVALID_ID ) { \
            return innerValue;\
        } \
        comstatus = Com_ReceiveSignal( ( Com_SignalIdType )_signalRx, &innerValue ); \
        if ( ( ( VAR( StatusType, AUTOMATIC ) )E_OK ) != comstatus ) { \
            return innerValue; \
        } \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue           = 0; \
        innerValue = value; \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        void get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#endif
# else
    #define DECLARE_SWC_IMP_BASE_COM_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount ) \
                DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

    #define DECLARE_SWC_IMP_BASE_COM_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx ) \
                DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue )
#endif

#ifdef ARA_SWC_BUILD_WITH_PLATFORM_RTE
#ifdef ARA_SWC_BUILD_WITH_SIGNAL_FORMAT
#define DECLARE_SWC_IMP_BASE_RTE_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue;   \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue;   \
    static bool s_##_type##_moduleName##Update##_signalName     = false;   \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        Std_ReturnType rtestatus; \
        _valueType  innerValue       = s_##_type##_moduleName##_signalName; \
        _signalType innerSignalValue = 0; \
        UNUSED( innerValue ); \
        rtestatus = DECLARE_SWC_FORMAT_RECEIVE_FUNC( _portName, _deName, &innerSignalValue ); \
        if ( ( ( VAR(Std_ReturnType, AUTOMATIC ) )RTE_E_OK ) != rtestatus ) { \
            return s_##_type##_moduleName##_signalName; \
        } \
        innerValue = DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL( innerSignalValue, _factor, _offset, _valueType ); \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName            = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName                 = innerValue; \
            s_##_type##_moduleName##Update##_signalName         = true; \
        } \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType  innerValue          = 0; \
        _signalType innerSignalValue    = 0; \
        innerValue = value; \
        innerSignalValue = DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL( innerValue, _factor, _offset, _signalType ); \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check )  ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }

#define DECLARE_SWC_IMP_BASE_RTE_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue = 0; \
        _signalType innerSignalValue = 0; \
        innerValue = value; \
        innerSignalValue = DECLARE_SWC_FORMAT_PHYSICAL_2_SIGNAL( innerValue, _factor, _offset, _signalType ); \
        if ( _check ) { \
            if ( ( innerValue != s_##_type##_moduleName##_signalName ) ) { \
                s_##_type##_moduleName##Pre##_signalName = s_##_type##_moduleName##_signalName; \
                s_##_type##_moduleName##_signalName = innerValue; \
                s_##_type##_moduleName##Update##_signalName = true; \
            } \
            DECLARE_SWC_FORMAT_SEND_FUNC( _portName, _deName, innerSignalValue );\
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#else
#define DECLARE_SWC_IMP_BASE_RTE_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue;   \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue;   \
    static bool s_##_type##_moduleName##Update##_signalName     = false;   \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        Std_ReturnType rtestatus; \
        _valueType  innerValue = s_##_type##_moduleName##_signalName; \
        UNUSED( innerValue ); \
        rtestatus = DECLARE_SWC_FORMAT_RECEIVE_FUNC( _portName, _deName, &innerValue ); \
        if ( ( ( VAR(Std_ReturnType, AUTOMATIC ) )RTE_E_OK ) != rtestatus ) { \
            return s_##_type##_moduleName##_signalName; \
        } \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check ) ) { \
            s_##_type##_moduleName##Pre##_signalName            = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName                 = innerValue; \
            s_##_type##_moduleName##Update##_signalName         = true; \
        } \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType  innerValue = value; \
        if ( ( innerValue != s_##_type##_moduleName##_signalName ) && ( _check )  ) { \
            s_##_type##_moduleName##Pre##_signalName    = s_##_type##_moduleName##_signalName; \
            s_##_type##_moduleName##_signalName         = innerValue; \
            s_##_type##_moduleName##Update##_signalName = true; \
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }

#define DECLARE_SWC_IMP_BASE_RTE_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
    static _valueType s_##_type##_moduleName##Pre##_signalName  = _defaultValue; \
    static _valueType s_##_type##_moduleName##_signalName       = _defaultValue; \
    static bool s_##_type##_moduleName##Update##_signalName     = false; \
    _valueType get##_type##_moduleName##_signalName( void ) \
    { \
        return s_##_type##_moduleName##_signalName; \
    } \
    _valueType get##_type##_moduleName##Pre##_signalName( void ) \
    { \
        return s_##_type##_moduleName##Pre##_signalName; \
    } \
    void set##_type##_moduleName##_signalName( _valueType value ) \
    { \
        _valueType innerValue = value; \
        if ( _check ) { \
            if ( ( innerValue != s_##_type##_moduleName##_signalName ) ) { \
                s_##_type##_moduleName##Pre##_signalName = s_##_type##_moduleName##_signalName; \
                s_##_type##_moduleName##_signalName = innerValue; \
                s_##_type##_moduleName##Update##_signalName = true; \
            } \
            DECLARE_SWC_FORMAT_SEND_FUNC( _portName, _deName, innerValue );\
        } \
    } \
    bool check##_type##_moduleName##Update##_signalName( uint8_t bCheckFlag ) \
    { \
        bool bUpdate = false; \
        ( void )get##_type##_moduleName##_signalName(); \
        bUpdate = s_##_type##_moduleName##Update##_signalName; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_CLEAN ) s_##_type##_moduleName##Update##_signalName = false; \
        if ( bCheckFlag & DEF_SWC_SIGNAL_CHECK_RESET ) s_##_type##_moduleName##_signalName = _defaultValue; \
        return bUpdate; \
    }
#endif
#else
    #define DECLARE_SWC_IMP_BASE_RTE_RECEIVE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
                DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue )
    
    #define DECLARE_SWC_IMP_BASE_RTE_SEND( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
                DECLARE_SWC_IMP_BASE( _type, _moduleName, _signalName, _valueType, _signalType, _defaultValue )
#endif

#define SET_SWC_SIGNAL_VALUE( _moduleName, _signalName, _value )                    SET_SWC_BASE_VALUE( Signal, _moduleName, _signalName, _value )
#define SET_SWC_SIGNAL_DEF_VALUE( _moduleName, _signalName, _value )                SET_SWC_BASE_DEF_VALUE( Signal, _moduleName, _signalName, _value )
#define GET_SWC_SIGNAL_VALUE( _moduleName, _signalName )                            GET_SWC_BASE_VALUE( Signal, _moduleName, _signalName )
#define GET_SWC_SIGNAL_PRE_VALUE( _moduleName, _signalName )                        GET_SWC_BASE_PRE_VALUE( Signal, _moduleName, _signalName )
#define CHECK_SWC_SIGNAL_VALUE( _moduleName, _signalName, _value )                  CHECK_SWC_BASE_VALUE( Signal, _moduleName, _signalName, _value )
#define CHECK_SWC_SIGNAL_NOT_VALUE( _moduleName, _signalName, _value )              CHECK_SWC_BASE_NOT_VALUE( Signal, _moduleName, _signalName, _value )
#define CHECK_SWC_SIGNAL_DEF_VALUE( _moduleName, _signalName, _value )              CHECK_SWC_BASE_DEF_VALUE( Signal, _moduleName, _signalName, _value )
#define CHECK_SWC_SIGNAL_NOT_DEF_VALUE( _moduleName, _signalName, _value )          CHECK_SWC_BASE_NOT_DEF_VALUE( Signal, _moduleName, _signalName, _value )
#define CHECK_SWC_SIGNAL_DEF_PRE_VALUE( _moduleName, _signalName, _value )          CHECK_SWC_BASE_DEF_PRE_VALUE( Signal, _moduleName, _signalName, _value )
#define CHECK_SWC_SIGNAL_NOT_DEF_PRE_VALUE( _moduleName, _signalName, _value )      CHECK_SWC_BASE_NOT_DEF_PRE_VALUE( Signal, _moduleName, _signalName, _value )
#define CHECK_SWC_SIGNAL_UPDATE( _moduleName, _signalName )                         CHECK_SWC_BASE_UPDATE( Signal, _moduleName, _signalName )
#define CHECK_SWC_SIGNAL_UPDATE_AND_CLEAN( _moduleName, _signalName )               CHECK_SWC_BASE_UPDATE_AND_CLEAN( Signal, _moduleName, _signalName )
#define CHECK_SWC_SIGNAL_UPDATE_AND_RESET( _moduleName, _signalName )               CHECK_SWC_BASE_UPDATE_AND_RESET( Signal, _moduleName, _signalName )
#define CHECK_SWC_SIGNAL_UPDATE_CLEAN_AND_RESET( _moduleName, _signalName )         CHECK_SWC_BASE_UPDATE_CLEAN_AND_RESET( Signal, _moduleName, _signalName )

#define SET_SWC_INTERNAL_VALUE( _moduleName, _signalName, _value )                  SET_SWC_BASE_VALUE( Internal, _moduleName, _signalName, _value )
#define SET_SWC_INTERNAL_DEF_VALUE( _moduleName, _signalName, _value )              SET_SWC_BASE_DEF_VALUE( Internal, _moduleName, _signalName, _value )
#define GET_SWC_INTERNAL_VALUE( _moduleName, _signalName )                          GET_SWC_BASE_VALUE( Internal, _moduleName, _signalName )
#define GET_SWC_INTERNAL_PRE_VALUE( _moduleName, _signalName )                      GET_SWC_BASE_PRE_VALUE( Internal, _moduleName, _signalName )
#define CHECK_SWC_INTERNAL_VALUE( _moduleName, _signalName, _value )                CHECK_SWC_BASE_VALUE( Internal, _moduleName, _signalName, _value )
#define CHECK_SWC_INTERNAL_NOT_VALUE( _moduleName, _signalName, _value )            CHECK_SWC_BASE_NOT_VALUE( Internal, _moduleName, _signalName, _value )
#define CHECK_SWC_INTERNAL_DEF_VALUE( _moduleName, _signalName, _value )            CHECK_SWC_BASE_DEF_VALUE( Internal, _moduleName, _signalName, _value )
#define CHECK_SWC_INTERNAL_NOT_DEF_VALUE( _moduleName, _signalName, _value )        CHECK_SWC_BASE_NOT_DEF_VALUE( Internal, _moduleName, _signalName, _value )
#define CHECK_SWC_INTERNAL_DEF_PRE_VALUE( _moduleName, _signalName, _value )        CHECK_SWC_BASE_DEF_PRE_VALUE( Internal, _moduleName, _signalName, _value )
#define CHECK_SWC_INTERNAL_NOT_DEF_PRE_VALUE( _moduleName, _signalName, _value )    CHECK_SWC_BASE_NOT_DEF_PRE_VALUE( Internal, _moduleName, _signalName, _value )
#define CHECK_SWC_INTERNAL_UPDATE( _moduleName, _signalName )                       CHECK_SWC_BASE_UPDATE( Internal, _moduleName, _signalName )
#define CHECK_SWC_INTERNAL_UPDATE_AND_CLEAN( _moduleName, _signalName )             CHECK_SWC_BASE_UPDATE_AND_CLEAN( Internal, _moduleName, _signalName )
#define CHECK_SWC_INTERNAL_UPDATE_AND_RESET( _moduleName, _signalName )             CHECK_SWC_BASE_UPDATE_AND_RESET( Internal, _moduleName, _signalName )
#define CHECK_SWC_INTERNAL_UPDATE_CLEAN_AND_RESET( _moduleName, _signalName )       CHECK_SWC_BASE_UPDATE_CLEAN_AND_RESET( Internal, _moduleName, _signalName )

#define DECLARE_SWC_IMP_INTERNAL_SEND( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc ) \
            DECLARE_SWC_IMP_BASE_INTERNAL_SEND( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc )

#define DECLARE_SWC_IMP_INTERNAL_RECEIVE( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc ) \
            DECLARE_SWC_IMP_BASE_INTERNAL_RECEIVE( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc )

#define DECLARE_SWC_IMP_RTE_SEND( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
            DECLARE_SWC_IMP_BASE_RTE_SEND( Rte, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )

#define DECLARE_SWC_IMP_RTE_RECEIVE( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
            DECLARE_SWC_IMP_BASE_RTE_RECEIVE( Rte, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )

#define DECLARE_SWC_IMP_COM_SEND( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount ) \
            DECLARE_SWC_IMP_BASE_COM_SEND( Com, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, DECLARE_SWC_REMOVE_BRACKET _signalTxList, _signalTxCount )

#define DECLARE_SWC_IMP_COM_RECEIVE( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx ) \
            DECLARE_SWC_IMP_BASE_COM_RECEIVE( Com, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx )

#define DECLARE_SWC_IMP_SIM_SEND( _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE_SIM_SEND( Sim, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#define DECLARE_SWC_IMP_SIM_RECEIVE( _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE_SIM_RECEIVE( Sim, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#define DECLARE_SWC_IMP_INTERNAL_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc ) \
            DECLARE_SWC_IMP_BASE_INTERNAL_SEND( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc )

#define DECLARE_SWC_IMP_INTERNAL_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc ) \
            DECLARE_SWC_IMP_BASE_INTERNAL_RECEIVE( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc )

#define DECLARE_SWC_IMP_RTE_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
            DECLARE_SWC_IMP_BASE_RTE_SEND( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )

#define DECLARE_SWC_IMP_RTE_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
            DECLARE_SWC_IMP_BASE_RTE_RECEIVE( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )

#define DECLARE_SWC_IMP_COM_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount ) \
            DECLARE_SWC_IMP_BASE_COM_SEND( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, DECLARE_SWC_REMOVE_BRACKET _signalTxList, _signalTxCount )

#define DECLARE_SWC_IMP_COM_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx ) \
            DECLARE_SWC_IMP_BASE_COM_RECEIVE( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx )

#define DECLARE_SWC_IMP_SIM_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE_SIM_SEND( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#define DECLARE_SWC_IMP_SIM_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE_SIM_RECEIVE( Signal, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#define DECLARE_SWC_IMP_RTE_SEND_INTERNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
            DECLARE_SWC_IMP_BASE_RTE_SEND( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )

#define DECLARE_SWC_IMP_RTE_RECEIVE_INTERNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName ) \
            DECLARE_SWC_IMP_BASE_RTE_RECEIVE( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )

#define DECLARE_SWC_IMP_COM_SEND_INTERNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount ) \
            DECLARE_SWC_IMP_BASE_COM_SEND( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, DECLARE_SWC_REMOVE_BRACKET _signalTxList, _signalTxCount )

#define DECLARE_SWC_IMP_COM_RECEIVE_INTERNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx ) \
            DECLARE_SWC_IMP_BASE_COM_RECEIVE( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx )

#define DECLARE_SWC_IMP_SIM_SEND_INTERNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE_SIM_SEND( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#define DECLARE_SWC_IMP_SIM_RECEIVE_INTERNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue ) \
            DECLARE_SWC_IMP_BASE_SIM_RECEIVE( Internal, _moduleName, _signalName, _valueType, _signalType, _defaultValue )

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_SignalExtern_H_FileName = R"(SWC_SignalExtern.h)";
const static String DEF_UTIL_SWC_SignalExtern_H = R"(
/**
 * @file        SWC_SignalExtern.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_SIGNALEXTERN_H_
#define ARA_SWC_SIGNALEXTERN_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_Typedef.h"

#ifndef DECLARE_SWC_FORMAT_READ_SYMBOL
#define DECLARE_SWC_FORMAT_READ_SYMBOL( _portName, _deName )    Rte_Read_##_portName##_##_deName
#endif

#ifndef DECLARE_SWC_FORMAT_WRITE_SYMBOL
#define DECLARE_SWC_FORMAT_WRITE_SYMBOL( _portName, _deName )   Rte_Write_##_portName##_##_deName
#endif

#ifndef DECLARE_SWC_RTE_READ
#define DECLARE_SWC_RTE_READ( _portName, _deName, _valueType ) \
    extern Std_ReturnType Rte_Read_##_portName##_##_deName( _valueType * data );
#endif

#ifndef DECLARE_SWC_RTE_WRITE
#define DECLARE_SWC_RTE_WRITE( _portName, _deName, _valueType ) \
    extern Std_ReturnType Rte_Write_##_portName##_##_deName( _valueType data );
#endif

#ifndef DECLARE_SWC_RTE_READ_IMP
#define DECLARE_SWC_RTE_READ_IMP( _portName, _deName, _valueType, _rte ) \
Std_ReturnType Rte_Read_##_portName##_##_deName( _valueType * data ) \
{ \
    _rte( data ); \
    return ( VAR(Std_ReturnType, AUTOMATIC ) )RTE_E_OK; \
}
#endif

#ifndef DECLARE_SWC_RTE_WRITE_IMP
#define DECLARE_SWC_RTE_WRITE_IMP( _portName, _deName, _valueType, _rte ) \
Std_ReturnType Rte_Write_##_portName##_##_deName( _valueType data ) \
{ \
    _rte( data ); \
    return ( VAR(Std_ReturnType, AUTOMATIC ) )RTE_E_OK; \
}
#endif

#ifndef DECLARE_SWC_RTE_READ_IMP_MOCK
#define DECLARE_SWC_RTE_READ_IMP_MOCK( _portName, _deName, _valueType, _defValue ) \
Std_ReturnType Rte_Read_##_portName##_##_deName( _valueType * data ) \
{ \
    *data = _defValue; \
    return 0; \
}
#endif

#ifndef DECLARE_SWC_RTE_WRITE_IMP_MOCK
#define DECLARE_SWC_RTE_WRITE_IMP_MOCK( _portName, _deName, _valueType, _defValue ) \
Std_ReturnType Rte_Write_##_portName##_##_deName( _valueType data ) \
{ \
    UNUSED( data ); \
    return 0; \
}
#endif

#ifndef DECLARE_SWC_COM_READ_MOCK
#define DECLARE_SWC_COM_READ_MOCK \
extern uint8_t Com_ReceiveSignal( TYPE_ARA_SWC_CanSignalID idSignal_u16, void * signalDataPtr_pv );
#endif

#ifndef DECLARE_SWC_COM_WRITE_MOCK
#define DECLARE_SWC_COM_WRITE_MOCK \
extern uint8_t Com_SendSignal( TYPE_ARA_SWC_CanSignalID idSignal_u16, const void * signalDataPtr_pcv );
#endif

#ifndef DECLARE_SWC_COM_READ_IMP_MOCK
#define DECLARE_SWC_COM_READ_IMP_MOCK \
uint8_t Com_ReceiveSignal( TYPE_ARA_SWC_CanSignalID idSignal_u16, void * signalDataPtr_pv ) \
{ \
    UNUSED( idSignal_u16 ); \
    UNUSED( signalDataPtr_pv ); \
    return 0; \
}
#endif

#ifndef DECLARE_SWC_COM_WRITE_IMP_MOCK
#define DECLARE_SWC_COM_WRITE_IMP_MOCK \
uint8_t Com_SendSignal( TYPE_ARA_SWC_CanSignalID idSignal_u16, const void * signalDataPtr_pcv ) \
{ \
    UNUSED( idSignal_u16 ); \
    UNUSED( signalDataPtr_pcv ); \
    return 0; \
}
#endif

# ifdef ARA_SWC_BUILD_WITH_VCAN

# endif /* end of ARA_SWC_BUILD_WITH_VCAN */

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_UTIL_SWC_Typedef_H_FileName = R"(SWC_Typedef.h)";
const static String DEF_UTIL_SWC_Typedef_H = R"(
/**
 * @file        SWC_Typedef.h
 * @author       ()
 * @brief 
 * @date        2024-03-04
 * @details     
 * @copyright   Copyright (c) 2024
 * @note
 * sdk:         Autosar 4.x \n
 * platform:     \n
 * project:     swctool
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>2024/03/04  <td>1.0      <td>                <td>init version
 * </table>
 */
#ifndef ARA_SWC_TYPEDEF_H_
#define ARA_SWC_TYPEDEF_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include "SWC_Platform.h"

#ifndef UNUSED
#define UNUSED(X)                                   ( void )( X )
#endif

#if GCC_VERSION > 40000
#define DEF_SWC_DEBUG_FUNCTION                      __attribute__((used, cold))
#define DEF_SWC_DEBUG_VARIABLE                      __attribute__((used, cold))
#else 
#define DEF_SWC_DEBUG_FUNCTION
#define DEF_SWC_DEBUG_VARIABLE
#endif

#ifndef DEF_SWC_NONE
#define DEF_SWC_NONE                                UNUSED(0u)
#endif

#define DECLARE_SWC_IF_LIKELY( x )                  __builtin_expect( !!( x ), 1 )
#define DECLARE_SWC_IF_UNLIKELY( x )                __builtin_expect( !!( x ), 0 )

#define DECLARE_SWC_SAFE_FREE(ptr)                  do { if ( ptr ) { free( ptr ); ptr = NULL; } } while( 0 )

#define DECLARE_SWC_MAX(x, y) ( { \
    typeof( x ) _x = ( x ); \
    typeof( y ) _y = ( y ); \
    _x > _y ? _x : _y; \
} )

#define DECLARE_SWC_MIN(x, y) ( { \
    typeof( x ) _x = ( x ); \
    typeof( y ) _y = ( y ); \
    _x < _y ? _x : _y; \
} )

#define DECLARE_SWC_ABS( x ) ( { \
    typedef typeof( x ) _typeof_x; \
    _typeof_x _x = ( x ); \
    _x < 0 ? -( _x ) : _x; \
} )

#define DECLARE_SWC_FLOAT_TO_INT( _x, _type )           ( _type )( ( int32_t )( ( _x ) > 0 ? ( ( _x ) + 0.5 ) : ( ( _x ) - 0.5 ) ) )
#define DECLARE_SWC_FLOAT_TO_TYPE( _x, _type )          ( _type )( ( _x ) > 0 ? ( ( _x ) + 0.5 ) : ( ( _x ) - 0.5 ) )

#ifndef ARA_SWC_STATIC_ASSERT
    #define ARA_SWC_STATIC_ASSERT( expr, msg )          static_assert( ( expr ), msg )
#endif

#define DEF_SWC_DATATYPE_UINT8                 0u
#define DEF_SWC_DATATYPE_INT8                  1u
#define DEF_SWC_DATATYPE_UINT16                2u
#define DEF_SWC_DATATYPE_INT16                 3u
#define DEF_SWC_DATATYPE_UINT32                4u
#define DEF_SWC_DATATYPE_INT32                 5u
#define DEF_SWC_DATATYPE_UINT64                6u
#define DEF_SWC_DATATYPE_INT64                 7u
#define DEF_SWC_DATATYPE_UINT8_PTR             8u

#define DEF_SWC_BASE_ROUTINE_INTERVAL          10u     // ms

#ifndef BOOL
#define BOOL                                    uint8_t
#endif

#ifndef TRUE
#define TRUE                                    ( 1U )
#endif

#ifndef FALSE
#define FALSE                                   ( 0U )
#endif

typedef uint16_t                TYPE_ARA_SWC_FSM_STATE;
typedef uint16_t                TYPE_ARA_SWC_FSM_CONTEXT_ID;

typedef uint16_t                TYPE_ARA_SWC_CanSignalID;
typedef uint32_t                TYPE_ARA_SWC_CanSignalValue;

#ifndef Std_ReturnType
    typedef uint8_t             Std_ReturnType;
#endif

#ifndef StatusType
    typedef uint8_t             StatusType;
#endif

#ifdef __cplusplus
}
#endif
#endif

)";

// TODO: make source to header file only
const static String DEF_UTIL_SWC_LogTrace_C_FileName = R"(SWC_LogTrace.c)";
const static String DEF_UTIL_SWC_LogTrace_C = R"(
#include "SWC_LogTrace.h"
#include <stdarg.h>
#ifdef ARA_SWC_BUILD_WITH_PLATFORM
// $rem: provide with function snprintf$
#else
#include <stdio.h>
#endif

#define DEF_INNER_LOG_BLOCK_HEAD_SIZE_U8            ( 6u )
#define DEF_INNER_LOG_PRINT_MAX_SIZE                ( 122u )

static SWC_LOG_LEVEL   s_innerLoglevelFilter    = SWC_LOG_LEVEL_VERBOSE;
static SWC_LOG_FUNC_ID s_innerFunctionFilter    = SWC_LOG_FUNC_ALL;   // enable all as default

static void         innerCBKLogLevelConfig( uint8_t logLevel );
static uint8_t      innerCBKLogLevelRequest();
static void         innerCBKLogFunctionConfig( uint32_t functionFilter );
static uint32_t     innerCBKLogFunctionRequest();
static bool         innerCBKCheckLogLevelAndFunction( uint8_t logLevel, uint32_t functionID );

int8_t swcSetLogLevel( SWC_LOG_LEVEL logLevel )
{
    s_innerLoglevelFilter = logLevel;

    return 0;
}

SWC_LOG_LEVEL swcGetLogLevel( void )
{
    return s_innerLoglevelFilter;
}

int8_t swcSetFunctionFilter( SWC_LOG_FUNC_ID functionFilter )
{
    s_innerFunctionFilter = functionFilter;

    return 0;
}

SWC_LOG_FUNC_ID swcGetFunctionFilter( void )
{
    return s_innerFunctionFilter;
}

int8_t swcEnableFunction( SWC_LOG_FUNC_ID functionID )
{
    s_innerFunctionFilter |= functionID;

    return 0;
}

int8_t swcDisableFunction( SWC_LOG_FUNC_ID functionID )
{
    s_innerFunctionFilter &= ( ~functionID );

    return 0;
}

bool swcIsFunctionEnabled( SWC_LOG_FUNC_ID functionID )
{
    return ( s_innerFunctionFilter & functionID );
}

int8_t swcLogInit( void )
{
#ifdef ARA_SWC_BUILD_WITH_PLATFORM
    // registe your platform log config cbk
#endif
    return 0;
}

int8_t swcLogTrace( SWC_LOG_LEVEL logLevel, SWC_LOG_FUNC_ID functionID, const char *format, ... )
{
    int32_t retval = -1;
    char    logBuff[128];

    if ( ( logLevel <= s_innerLoglevelFilter ) && ( functionID & s_innerFunctionFilter ) ) {
        memset( logBuff, 0, 128 );
        va_list varArg;
        va_start( varArg, format );
        retval = vsnprintf( logBuff, DEF_INNER_LOG_PRINT_MAX_SIZE, format, varArg );
        va_end( varArg );

        if ( retval <= 0 ) return ( int8_t )retval;
    }

#ifdef ARA_SWC_BUILD_WITH_PLATFORM
    // call your platform log trace with( logLevel, functionID, logBuff );

    return 0;
#else
    fprintf( stderr, "%s", logBuff );
    return 0;
#endif
}

void innerCBKLogLevelConfig( uint8_t logLevel )
{
    swcSetLogLevel( logLevel );
}

uint8_t innerCBKLogLevelRequest()
{
    return s_innerLoglevelFilter;
}

void innerCBKLogFunctionConfig( uint32_t functionFilter )
{
    s_innerFunctionFilter = functionFilter;
}

uint32_t innerCBKLogFunctionRequest()
{
    return s_innerFunctionFilter;
}

bool innerCBKCheckLogLevelAndFunction( uint8_t logLevel, uint32_t functionID )
{
    return ( ( logLevel <= s_innerLoglevelFilter ) && ( functionID & s_innerFunctionFilter ) );
}

)";

const static UnorderedMap< String, Pair< String, String > > \
DEF_UTIL_SWC_FILE_LIST = { \
    { DEF_UTIL_SWC_Fsm_H_FileName,              { R"(inc)", DEF_UTIL_SWC_Fsm_H } },
    { DEF_UTIL_SWC_FsmMacroDefine_H_FileName,   { R"(inc)", DEF_UTIL_SWC_FsmMacroDefine_H } },
    { DEF_UTIL_SWC_LogHelper_H_FileName,        { R"(inc)", DEF_UTIL_SWC_LogHelper_H } },
    { DEF_UTIL_SWC_LogMacroDefine_H_FileName,   { R"(inc)", DEF_UTIL_SWC_LogMacroDefine_H } },
    { DEF_UTIL_SWC_LogTrace_H_FileName,         { R"(inc)", DEF_UTIL_SWC_LogTrace_H } },
    { DEF_UTIL_SWC_Platform_H_FileName,         { R"(inc)", DEF_UTIL_SWC_Platform_H } },
    { DEF_UTIL_SWC_SignalAdapter_H_FileName,    { R"(inc)", DEF_UTIL_SWC_SignalAdapter_H } },
    { DEF_UTIL_SWC_SignalExtern_H_FileName,     { R"(inc)", DEF_UTIL_SWC_SignalExtern_H } },
    { DEF_UTIL_SWC_Typedef_H_FileName,          { R"(inc)", DEF_UTIL_SWC_Typedef_H } },
    { DEF_UTIL_SWC_Fsm_C_FileName,              { R"(src)", DEF_UTIL_SWC_Fsm_C } },
    { DEF_UTIL_SWC_LogHelper_C_FileName,        { R"(src)", DEF_UTIL_SWC_LogHelper_C } },
    { DEF_UTIL_SWC_LogTrace_C_FileName,         { R"(src)", DEF_UTIL_SWC_LogTrace_C } },
    { DEF_UTIL_SWC_Platform_C_FileName,         { R"(src)", DEF_UTIL_SWC_Platform_C } } 
};

} // namespace swctool
} // namespace ara
#endif
