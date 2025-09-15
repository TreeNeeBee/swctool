#ifndef _ARA_SWC_CODETEMPLATE_H_
#define _ARA_SWC_CODETEMPLATE_H_

#include "Typedef.hpp"
#include "Path.hpp"

namespace ara
{
namespace swctool
{

const static String DEF_TEMPLATE_Swc_H_FileName = R"($Swc$.h)";
const static String DEF_TEMPLATE_Swc_H = R"(
/**
 * @file        $Swc$.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_H_
#define ARA_$SWC$_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "$Swc$Typedef.h"

/**
 * @brief $swc$ fsm init adapter
 * 
 */
extern void         $swc$Init( void );

/**
 * @brief $swc$ fsm routine adapter
 * 
 */
extern void         $swc$Routine( void );

/**
 * @brief $swc$ fsm exit adapter
 * 
 */
extern void         $swc$Exit( void );

/**
 * @brief $swc$ fsm translate adapter
 * 
 * @param [in] state next state for translate
 * @param [in] bForce skip trans check or not
 * @return int32_t 
 *      @retval 0 translate success
 *      @retval else translate failed with error code
 */
extern int32_t      $swc$TransTo( uint16_t state, bool bForce );

/**
 * @brief get current state
 * 
 * @return uint16_t state id
 */
extern uint16_t     $swc$GetCurState( void );

/**
 * @brief get last state
 * 
 * @return uint16_t state id
 */
extern uint16_t     $swc$GetPreState( void );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_SwcExport_H_FileName = R"($Swc$Export.h)";
const static String DEF_TEMPLATE_SwcExport_H = R"(
/**
 * @file        $Swc$Export.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_EXPORT_H_
#define ARA_$SWC$_EXPORT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SWC_Typedef.h"

/**
 * @brief restore signal value when exit debug mode
 * 
 */
extern void         $swc$RestoreSignals( void );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_SwcFsm_H_FileName = R"($Swc$Fsm.h)";
const static String DEF_TEMPLATE_SwcFsm_H = R"(
/**
 * @file        $Swc$Fsm.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_FSM_H_
#define ARA_$SWC$_FSM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "$Swc$Typedef.h"

// >>> swctool generate fsm_state_value_def >>>
#define DEF_STATE_$SWC$_Standby                   ( ( TYPE_ARA_SWC_FSM_STATE )0U )
// <<< swctool generate fsm_signal_value_def <<<

extern bool                 $swc$FsmInit( void );
extern void                 $swc$FsmRoutine( void );
extern void                 $swc$FsmExit( void );
extern int32_t              $swc$FsmTransTo( TYPE_ARA_SWC_FSM_STATE state, bool bForce );

extern TYPE_ARA_SWC_FSM_STATE    $swc$FsmGetCurState( void );
extern TYPE_ARA_SWC_FSM_STATE    $swc$FsmGetPreState( void );

extern void                 $swc$FsmRestoreSignals( void );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_SWC_SwcSignalAdapter_H_FileName = R"($Swc$SignalAdapter.h)";
const static String DEF_TEMPLATE_SWC_SwcSignalAdapter_H = R"(
/**
 * @file        $Swc$SignalAdapter.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_SIGNALADAPTER_H_
#define ARA_$SWC$_SIGNALADAPTER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "$Swc$Typedef.h"
#include "SWC_SignalAdapter.h"

// >>> swctool generate signal_value_def >>>
//#define DEF_Internal_$SWC$_VehState_Parked                            ( 0x00u )
//#define DEF_Signal_$SWC$_VehSpdSts_Valid                              ( 0x00u )
// <<< swctool generate signal_value_def <<<

// >>> swctool generate signal_interface >>>
//DECLARE_FYDS_SIGNAL( $SWC$, VehSpd, uint16_t )
//DECLARE_FYDS_INTERNAL( $SWC$, VehState, uint8_t )
// <<< swctool generate signal_value_def <<<

extern bool $swc$SignalAdapterInitialize( void );

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_SwcSignalExtern_H_FileName = R"($Swc$SignalExtern.h)";
const static String DEF_TEMPLATE_SwcSignalExtern_H = R"(
/**
 * @file        $Swc$SignalExtern.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_SIGNALEXTERN_H
#define ARA_$SWC$_SIGNALEXTERN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "$Swc$Typedef.h"
#include "SWC_SignalExtern.h"

// >>> swctool generate ret_internal_interface >>>
// !! Contents within this block are managed by 'swctool' !!

// <<< swctool generate ret_internal_interface <<<

// >>> swctool generate signal_mock >>>
// !! Contents within this block are managed by 'swctool' !!

// <<< swctool generate signal_mock <<<

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_SwcTypedef_H_FileName = R"($Swc$Typedef.h)";
const static String DEF_TEMPLATE_SwcTypedef_H = R"(
/**
 * @file        $Swc$Typedef.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_TYPEDEF_H_
#define ARA_$SWC$_TYPEDEF_H_

#ifdef __cplusplus
extern "C" {
#endif

//#define ARA_SWC_BUILD_WITH_PLATFORM
//#define ARA_SWC_BUILD_WITH_PLATFORM_COM
//#define ARA_SWC_BUILD_WITH_PLATFORM_RTE
//#define ARA_SWC_BUILD_WITH_SIGNAL_FORMAT
//#define ARA_SWC_BUILD_WITH_MOCK
//#define ARA_SWC_BUILD_WITH_LOG_FPRINTF
// >>> swctool generate build_macro >>>
// <<< swctool generate build_macro <<<

#ifndef ARA_SWC_BUILD_WITH_PLATFORM
#undef ARA_SWC_BUILD_WITH_PLATFORM_COM
#undef ARA_SWC_BUILD_WITH_PLATFORM_RTE
#else
#undef ARA_SWC_BUILD_WITH_MOCK
#undef ARA_SWC_BUILD_WITH_LOG_FPRINTF
#endif

#include "SWC_Typedef.h"
#include "SWC_LogTrace.h"

#ifndef SWC_LOG_FUNC_$SWC$
    #define SWC_LOG_FUNC_$SWC$                       ( ( SWC_LOG_FUNC_ID )0U )       // $rem: replace with your log function id$
#endif

#define ARA_$SWC$_LOG_VERBOSE( _format, ... )        ARA_SWC_LOG_VERBOSE_WITH_FL( SWC_LOG_FUNC_$SWC$, _format, ##__VA_ARGS__ )
#define ARA_$SWC$_LOG_DEBUG( _format, ... )          ARA_SWC_LOG_DEBUG_WITH_FL( SWC_LOG_FUNC_$SWC$, _format, ##__VA_ARGS__ )
#define ARA_$SWC$_LOG_INFO( _format, ... )           ARA_SWC_LOG_INFO_WITH_FL( SWC_LOG_FUNC_$SWC$, _format, ##__VA_ARGS__ )
#define ARA_$SWC$_LOG_WARN( _format, ... )           ARA_SWC_LOG_WARN_WITH_FL( SWC_LOG_FUNC_$SWC$, _format, ##__VA_ARGS__ )
#define ARA_$SWC$_LOG_ERROR( _format, ... )          ARA_SWC_LOG_ERROR_WITH_FL( SWC_LOG_FUNC_$SWC$, _format, ##__VA_ARGS__ )
#define ARA_$SWC$_LOG_FATAL( _format, ... )          ARA_SWC_LOG_FATAL_WITH_FL( SWC_LOG_FUNC_$SWC$, _format, ##__VA_ARGS__ )

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_Swc_C_FileName = R"($Swc$.c)";
const static String DEF_TEMPLATE_Swc_C = R"(
#include "$Swc$.h"
#include "$Swc$Fsm.h"

void $swc$Init( void )
{
    // init
    $swc$FsmInit();
}

void $swc$Routine( void )
{
    // call fsm routine
    $swc$FsmRoutine();
}

void $swc$Exit( void )
{
    $swc$FsmExit();
}

int32_t $swc$TransTo( uint16_t state, bool bForce )
{
    return $swc$FsmTransTo( state, bForce );
}

uint16_t $swc$GetCurState( void )
{
    return $swc$FsmGetCurState();
}

uint16_t $swc$GetPreState( void )
{
    return $swc$FsmGetPreState();
}

)";

const static String DEF_TEMPLATE_SwcExport_C_FileName = R"($Swc$Export.c)";
const static String DEF_TEMPLATE_SwcExport_C = R"(
#include "$Swc$Fsm.h"
#include "$Swc$Export.h"

void $swc$RestoreSignals( void )
{
    $swc$FsmRestoreSignals();
}

)";

const static String DEF_TEMPLATE_SwcFsm_C_FileName = R"($Swc$Fsm.c)";
const static String DEF_TEMPLATE_SwcFsm_C = R"(
#include "SWC_Fsm.h"
#include "$Swc$SignalAdapter.h"
#include "$Swc$Fsm.h"

#ifdef ARA_SWC_BUILD_WITH_PLATFORM_RTE
#include "SWC_SignalExtern.h"
#endif

#define DEF_INNER_$SWC$_ROUTINE_INTERVAL                        ( $interval$U ) // $interval$ms routine

// ======== INNER DEFINE LIST ======== 
// $rem: define your inner value here$
// example:
//  #define DEF_INNER_$SWC$_SIMPLE_VALUE                            ( 0U )
//  #define DEF_INNER_$SWC$_SIMPLE_VALUE2                           ( 1U )

// ======== INNER DEFINE LIST ======== 

#ifndef SWC_FSM_CONTEXT_ID_$SWC$
    #define SWC_FSM_CONTEXT_ID_$SWC$                            ( ( TYPE_ARA_SWC_FSM_CONTEXT_ID )0U )
#endif

// ======== fsm ======== 
static bool         $swc$FsmInnerInit( void *fsm );
static bool         $swc$FsmInnerRoutine( void *fsm );
static bool         $swc$FsmInnerExit( void *fsm );

static void         $swc$FsmInnerLoadLastMode( void );
static void         $swc$FsmInnerRefreshStateEnv( void );
// ======== fsm end ======== 

// ======== INNER FUNCTION LIST ======== 
static void         $swc$FsmInnerStartTimer( void );
static void         $swc$FsmInnerStopTimer( void );
static void         $swc$FsmInnerResetTimer( void );

//$rem: define your inner function here$

// ======== INNER FUNCTION LIST ======== 

// ======== INNER VARIABLE LIST ======== 
static bool         s_InnerRoutineTimerEnable           = false;
static uint32_t     s_InnerRoutineTimerMonoMs           = 0;
static uint32_t     s_InnerRoutineTimerMonoS            = 0;
static uint32_t     s_InnerRoutineTimerMonoMin          = 0;

//$rem: define your inner variable here$

// ======== inner variable end ======== 

// >>> swctool generate fsm_state_interface >>>

// ======== state action ======== 
static int32_t      actionStateAPrepare( void *item );
static int32_t      actionStateARoutine( void *item );
static int32_t      actionStateAExit( void *item );
static int32_t      actionStateBPrepare( void *item );
static int32_t      actionStateBRoutine( void *item );
static int32_t      actionStateBExit( void *item );
// ======== state action end ======== 

// ======== transfer check ======== 
static bool         checkTransEnvironment( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );

static bool         checkTransStateA2StateB( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );
static bool         checkTransStateB2StateA( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );
// ======== transfer check end ======== 

// <<< swctool generate fsm_state_interface <<<

// >>> swctool generate fsm_context >>>
DECLARE_SWC_FSM_CONTEXT( $SWc$, SWC_FSM_CONTEXT_ID_$SWC$,
            DECLARE_SWC_FSM_STATES(
                DECLARE_SWC_FSM_STATE( DEF_STATE_$SWC$_Standby, NULL, NULL, NULL, DEF_INNER_$SWC$_ROUTINE_INTERVAL ),
                DECLARE_SWC_FSM_STATE( DEF_STATE_$SWC$_TempA, actionTempAPrepare, actionTempARoutine, actionTempAExit, DEF_INNER_$SWC$_ROUTINE_INTERVAL ),
                DECLARE_SWC_FSM_STATE( DEF_STATE_$SWC$_TempB, actionTempBPrepare, actionTempBRoutine, actionTempBExit, DEF_INNER_$SWC$_ROUTINE_INTERVAL )
            ),
            DECLARE_SWC_FSM_TRANSITIONS(
                DECLARE_SWC_FSM_TRANSITION( DEF_STATE_$SWC$_Standby, DEF_STATE_$SWC$_TempA, NULL ),
                DECLARE_SWC_FSM_TRANSITION( DEF_STATE_$SWC$_TempA, DEF_STATE_$SWC$_TempB, checkTransTempA2TempB ),
                DECLARE_SWC_FSM_TRANSITION( DEF_STATE_$SWC$_TempB, DEF_STATE_$SWC$_TempA, checkTransTempB2TempA ),
            ),
            checkTransEnvironment, DEF_STATE_$SWC$_Standby, DEF_INNER_$SWC$_ROUTINE_INTERVAL, $swc$FsmInnerInit, $swc$FsmInnerRoutine, $swc$FsmInnerExit )
// <<< swctool generate fsm_context <<<

bool $swc$FsmInnerInit( void *fsm )
{
    if ( !fsm )     return false;
    // initialize

    $swc$FsmInnerLoadLastMode();

    $swc$FsmInnerRefreshStateEnv();

    // $swc$FsmTransTo();
    return ( 0 == $swc$FsmTransTo( $default_state$, true ) );
}

bool $swc$FsmInnerRoutine( void *fsm )
{
    if ( !fsm )     return false;

    // update env
    $swc$FsmInnerRefreshStateEnv();

    // update inner timer
    if ( s_InnerRoutineTimerEnable ) {
        s_InnerRoutineTimerMonoMs += ( ( SWCFsmContext* )( fsm ) )->fsmRoutineInterval;

        if ( s_InnerRoutineTimerMonoMs >= 1000 ) {
            s_InnerRoutineTimerMonoMs = 0;
            ++s_InnerRoutineTimerMonoS;
        }

        if ( s_InnerRoutineTimerMonoS >= 60 ) {
            s_InnerRoutineTimerMonoS = 0;
            ++s_InnerRoutineTimerMonoMin;
        }
    }

    return true;
}

bool $swc$FsmInnerExit( void *fsm )
{
    UNUSED( fsm );

    return true;
}

void $swc$FsmInnerStartTimer( void )
{
    s_InnerRoutineTimerEnable   = true;
}

void $swc$FsmInnerStopTimer( void )
{
    s_InnerRoutineTimerEnable   = false;
}

void $swc$FsmInnerResetTimer( void )
{
    s_InnerRoutineTimerMonoMs    = 0;
    s_InnerRoutineTimerMonoS     = 0;
    s_InnerRoutineTimerMonoMin   = 0;
}

void $swc$FsmInnerLoadLastMode( void )
{
    ;
}

void $swc$FsmInnerRefreshStateEnv( void )
{
    ;
}

bool $swc$FsmInit( void )
{
    ARA_$SWC$_LOG_INFO( "$swc$FsmInit\n" );

    return swcFsmInit( DECLARE_SWC_FSM_CONTEXT_REF( $SWc$ ) );
}

void $swc$FsmRoutine( void )
{
    //ARA_$SWC$_LOG_INFO( "$swc$FsmRoutine\n" );
    swcFsmRoutine( DECLARE_SWC_FSM_CONTEXT_REF( $SWc$ ) );
}

void $swc$FsmExit( void )
{
    ARA_$SWC$_LOG_INFO( "$swc$FsmExit\n" );
    swcFsmExit( DECLARE_SWC_FSM_CONTEXT_REF( $SWc$ ) );
}

int32_t $swc$FsmTransTo( TYPE_ARA_SWC_FSM_STATE state, bool bForce )
{
    ARA_$SWC$_LOG_INFO( "$swc$FsmTransTo from %d to %d, %d\n", $swc$FsmGetCurState(), state, bForce ? 1 : 0 );
    return swcFsmTransTo( state, bForce, DECLARE_SWC_FSM_CONTEXT_REF( $SWc$ ) );
}

TYPE_ARA_SWC_FSM_STATE $swc$FsmGetCurState( void )
{
    return swcFsmGetCurState( DECLARE_SWC_FSM_CONTEXT_REF( $SWc$ ) );
}

TYPE_ARA_SWC_FSM_STATE $swc$FsmGetPreState( void )
{
    return swcFsmGetPreState( DECLARE_SWC_FSM_CONTEXT_REF( $SWc$ ) );
}

void $swc$FsmRestoreSignals( void )
{
    ;
}

// >>> swctool generate fsm_state_interface_imp >>>
// <<< swctool generate fsm_state_interface_imp <<<

)";

const static String DEF_TEMPLATE_SwcSignalAdapter_C_FileName = R"($Swc$SignalAdapter.c)";
const static String DEF_TEMPLATE_SwcSignalAdapter_C = R"(
#include "$Swc$SignalAdapter.h"
#include "$Swc$SignalExtern.h"

#ifndef __cplusplus
#undef bool
typedef _Bool bool;
#endif

// >>> swctool generate signal_interface_imp >>>
// <<< swctool generate signal_interface_imp <<<

bool $swc$SignalAdapterInitialize( void )
{
#ifdef ARA_SWC_BUILD_WITH_PLATFORM
    #ifdef ARA_SWC_BUILD_WITH_PLATFORM_RTE
        // $rem: write with your signal initialize for rte$
    #else
        // $rem: write with your signal initialize for com$
    #endif
#endif
    return true;
}

)";

const static String DEF_TEMPLATE_SwcSignalExtern_C_FileName = R"($Swc$SignalExtern.c)";
const static String DEF_TEMPLATE_SwcSignalExtern_C = R"(
#include "$Swc$SignalExtern.h"

// >>> swctool generate signal_mock_imp >>>
// !! Contents within this block are managed by 'swctool' !!

// <<< swctool generate signal_mock_imp <<<

)";

const static String DEF_TEMPLATE_SwcInterface_H_FileName = R"($Swc$Interface.h)";
const static String DEF_TEMPLATE_SwcInterface_H = R"(
/**
 * @file        $Swc$Interface.h
 * @author      $author$ ( $email$ )
 * @brief       $rem: replace with your brief$
 * @date        $date$
 * @details
 * @copyright   $rem: replace with your copyright$
 * @note
 * platform:    $platform$ \n
 * hardware:    $hardware$ \n
 * project:     $project$
 * @version
 * <table>
 * <tr><th>Date        <th>Version  <th>Author          <th>Description
 * <tr><td>$date$  <td>1.0      <td>$author$   <td>init version
 * </table>
 */
#ifndef ARA_$SWC$_INTERFACE_H_
#define ARA_$SWC$_INTERFACE_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 
 * 
 */
extern void     $swc$_Init(void);

/**
 * @brief 
 * 
 */
extern void     $swc$_Routine_$interval$ms(void);

#ifdef __cplusplus
}
#endif
#endif

)";

const static String DEF_TEMPLATE_SwcInterface_C_FileName = R"($Swc$Interface.c)";
const static String DEF_TEMPLATE_SwcInterface_C = R"(
#include "$Swc$.h"
#include "$Swc$SignalAdapter.h"
#include "$Swc$Interface.h"

void $swc$_Init( void )
{
    $swc$SignalAdapterInitialize();

    $swc$Init();
}

void $swc$_Routine_$interval$ms( void )
{
    $swc$Routine();
}

)";

const static String DEF_TEMPLATE_MainMock_C_FileName = R"(Main.c)";
const static String DEF_TEMPLATE_MainMock_C = R"(
#include "$Swc$Typedef.h"
#ifdef ARA_SWC_BUILD_WITH_MOCK
#include <pthread.h>
#include <unistd.h>
#include "$Swc$Interface.h"

static pthread_t    s_tidTestCase = 0;
static bool         s_bTestCaseRoutineRunnable = false;
void* testCaseRoutine( void* data )
{
    UNUSED( data );
    while( s_bTestCaseRoutineRunnable ) {
        $swc$_Routine_$interval$ms();

        usleep( $interval$ * 1000 );
    }

    return NULL;
}

void initTestCase(void)
{
    $swc$_Init();

    // create thread for routine
    s_bTestCaseRoutineRunnable = true;
    s_tidTestCase = pthread_create( &s_tidTestCase, NULL, testCaseRoutine, NULL );
}

int main(int argc, char *argv[])
{
    UNUSED( argc );
    UNUSED( argv );
    initTestCase();
    while ( s_bTestCaseRoutineRunnable );
    return 0;
}
#endif

)";

const static UnorderedMap< String, Pair< String, String > > \
DEF_TEMPLATE_SWC_FILE_LIST = { \
    { DEF_TEMPLATE_Swc_H_FileName,                      { R"(inc)", DEF_TEMPLATE_Swc_H } },
    { DEF_TEMPLATE_SwcExport_H_FileName,                { R"(inc)", DEF_TEMPLATE_SwcExport_H } },
    { DEF_TEMPLATE_SwcFsm_H_FileName,                   { R"(inc)", DEF_TEMPLATE_SwcFsm_H } },
    { DEF_TEMPLATE_SWC_SwcSignalAdapter_H_FileName,     { R"(inc)", DEF_TEMPLATE_SWC_SwcSignalAdapter_H } },
    { DEF_TEMPLATE_SwcSignalExtern_H_FileName,          { R"(inc)", DEF_TEMPLATE_SwcSignalExtern_H } },
    { DEF_TEMPLATE_SwcTypedef_H_FileName,               { R"(inc)", DEF_TEMPLATE_SwcTypedef_H } },
    { DEF_TEMPLATE_SwcInterface_H_FileName,             { R"(inc)", DEF_TEMPLATE_SwcInterface_H } },
    { DEF_TEMPLATE_Swc_C_FileName,                      { R"(src)", DEF_TEMPLATE_Swc_C } },
    { DEF_TEMPLATE_SwcExport_C_FileName,                { R"(src)", DEF_TEMPLATE_SwcExport_C } },
    { DEF_TEMPLATE_SwcFsm_C_FileName,                   { R"(src)", DEF_TEMPLATE_SwcFsm_C } },
    { DEF_TEMPLATE_SwcSignalAdapter_C_FileName,         { R"(src)", DEF_TEMPLATE_SwcSignalAdapter_C } },
    { DEF_TEMPLATE_SwcSignalExtern_C_FileName,          { R"(src)", DEF_TEMPLATE_SwcSignalExtern_C } },
    { DEF_TEMPLATE_SwcInterface_C_FileName,             { R"(src)", DEF_TEMPLATE_SwcInterface_C } },
    { DEF_TEMPLATE_MainMock_C_FileName,                 { "",       DEF_TEMPLATE_MainMock_C } }
};

} // namespace swctool
} // namespace ara
#endif
