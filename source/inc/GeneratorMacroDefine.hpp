#ifndef ARA_SWC_CODEGENERATORMACRODEFINE_H_
#define ARA_SWC_CODEGENERATORMACRODEFINE_H_

#include "Typedef.hpp"

namespace ara 
{
namespace swctool 
{
    // ================== code generator point ==================
    #define DEF_CODEGENERATOR_SIGNAL_VALUE_DEF_START        R"(// >>> swctool generate signal_value_def >>>)"
    #define DEF_CODEGENERATOR_SIGNAL_VALUE_DEF_END          R"(// <<< swctool generate signal_value_def <<<)"

    #define DEF_CODEGENERATOR_SIGNAL_INTERFACE_START        R"(// >>> swctool generate signal_interface >>>)"
    #define DEF_CODEGENERATOR_SIGNAL_INTERFACE_END          R"(// <<< swctool generate signal_value_def <<<)"

    #define DEF_CODEGENERATOR_SIGNAL_INTERFACE_IMP_START    R"(// >>> swctool generate signal_interface_imp >>>)"
    #define DEF_CODEGENERATOR_SIGNAL_INTERFACE_IMP_END      R"(// <<< swctool generate signal_interface_imp <<<)"

    #define DEF_CODEGENERATOR_SIGNAL_MOCK_START             R"(// >>> swctool generate signal_mock >>>)"
    #define DEF_CODEGENERATOR_SIGNAL_MOCK_END               R"(// <<< swctool generate signal_mock <<<)"
    
    #define DEF_CODEGENERATOR_SIGNAL_MOCK_IMP_START         R"(// >>> swctool generate signal_mock_imp >>>)"
    #define DEF_CODEGENERATOR_SIGNAL_MOCK_IMP_END           R"(// <<< swctool generate signal_mock_imp <<<)"

    #define DEF_CODEGENERATOR_FSM_STATE_VALUE_DEF_START     R"(// >>> swctool generate fsm_state_value_def >>>)"
    #define DEF_CODEGENERATOR_FSM_STATE_VALUE_DEF_END       R"(// <<< swctool generate fsm_signal_value_def <<<)"

    #define DEF_CODEGENERATOR_FSM_STATE_INTERFACE_START     R"(// >>> swctool generate fsm_state_interface >>>)"
    #define DEF_CODEGENERATOR_FSM_STATE_INTERFACE_END       R"(// <<< swctool generate fsm_state_interface <<<)"

    #define DEF_CODEGENERATOR_FSM_STATE_INTERFACE_IMP_START R"(// >>> swctool generate fsm_state_interface_imp >>>)"
    #define DEF_CODEGENERATOR_FSM_STATE_INTERFACE_IMP_END   R"(// <<< swctool generate fsm_state_interface_imp <<<)"

    #define DEF_CODEGENERATOR_FSM_CONTEXT_START             R"(// >>> swctool generate fsm_context >>>)"
    #define DEF_CODEGENERATOR_FSM_CONTEXT_END               R"(// <<< swctool generate fsm_context <<<)"

    #define DEF_CODEGENERATOR_BUILD_MACRO_START             R"(// >>> swctool generate build_macro >>>)"
    #define DEF_CODEGENERATOR_BUILD_MACRO_END               R"(// <<< swctool generate build_macro <<<)"

    #define DEF_CODEGENERATOR_COMMON_NOTICE                 R"(// !! Contents within this block are managed by 'swctool' !!)"
    // ================== code generator point end ==================

    // ================== replace ==================
    #define DEF_REPLACE_FSM_STATE                           R"(DEF_STATE_$SWC$_$state$)"
    #define DEF_REPLACE_FSM_STATE_ACTION_PREPARE            R"(action$state$Prepare)"
    #define DEF_REPLACE_FSM_STATE_ACTION_ROUTINE            R"(action$state$Routine)"
    #define DEF_REPLACE_FSM_STATE_ACTION_EXIT               R"(action$state$Exit)"
    #define DEF_REPLACE_FSM_TRANS                           R"($swc$FsmTransTo)"
    #define DEF_REPLACE_FSM_TRANS_CHECK                     R"(checkTrans$state1$2$state2$)"

    #define DEF_REPLACE_FSM_INNERINIT                       R"($swc$FsmInnerInit)"
    #define DEF_REPLACE_FSM_INNERROUTINE                    R"($swc$FsmInnerRoutine)"
    #define DEF_REPLACE_FSM_INNEREXIT                       R"($swc$FsmInnerExit)"

    #define DEF_REPLACE_SWC_MODULE_NAME_SWC                 R"($SWC$)"
    #define DEF_REPLACE_SWC_MODULE_NAME_swc                 R"($swc$)"
    #define DEF_REPLACE_SWC_MODULE_NAME_Swc                 R"($Swc$)"
    #define DEF_REPLACE_SWC_MODULE_NAME_SWc                 R"($SWc$)"
    // ================== replace end ==================

#ifndef DEF_REPLACE_COMMENT
    #define DEF_REPLACE_COMMENT( X )                        "$" #X "$"
#endif

} // namespace swctool
} // namespace ara

#endif
