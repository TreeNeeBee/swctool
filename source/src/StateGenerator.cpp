#include <iostream>
#include "Path.hpp"
#include "System.hpp"
#include "Util.hpp"

#include "SwcConfig.hpp"
#include "CodeUtil.hpp"
#include "CodeTemplate.hpp"
#include "CodeGenerator.hpp"
#include "GeneratorMacroDefine.hpp"

namespace ara 
{
namespace swctool 
{
    StateGenerator::StateGenerator( const String& str, const SharedHandle< SignalConfig > signal, const SharedHandle< StateConfig > config )
        : _swcName( str )
        , _signalConfig( signal )
        , _stateConfig( config )
    {
        ;
    }

    StateGenerator::~StateGenerator()
    {
        _stateConfig.reset();
    }

    void StateGenerator::replace( String& str )
    {
        UNUSED( str );
    }

    String StateGenerator::generate( uint8_t type )
    {
        switch( static_cast< StateGenerateType >( type ) ) {
        case SGT_NONE:
            return "";
        case SGT_FsmStateValueDef:
            return innerGenerateFsmStateValueDef();
        case SGT_FsmStateInterface:
            return innerGenerateFsmStateInterface();
        case SGT_FsmStateInterfaceImp:
            return innerGenerateFsmStateInterfaceImp();
        case SGT_FsmContext:
            return innerGenerateFsmContext();
        default:
            return "";
        }
    }

    String StateGenerator::innerGenerateFsmStateValueDef( bool withNewLine )
    {
        //#define DEF_STATE_$SWC$_Standby                   ( ( TYPE_ARA_SWC_FSM_STATE )0U )
        String SWC = Util::transformToUppercase( _swcName );
        String swc = Util::transformToLowercase( _swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        stringStream << strNotice << Util::getNewLine()
                        << "#define "
                        << Util::replace( const_cast< const String& >( strState ), R"($state$)", "Standby" )
                        << "                   ( ( TYPE_ARA_SWC_FSM_STATE )0U )"
                        << Util::getNewLine();

        for ( auto it = _stateConfig->_stateList.begin(); it != _stateConfig->_stateList.end(); ++it ) {
            stringStream << "#define "
                        << Util::replace( const_cast< const String& >( strState ), R"($state$)", it->stateName )
                        << "                   ( ( TYPE_ARA_SWC_FSM_STATE )" << ( std::distance( _stateConfig->_stateList.begin(), it ) + 1 ) << "U )"
                        << Util::getNewLine();
        }

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateInterface( bool withNewLine )
    {
        // // ======== state action ======== 
        // static int32_t      actionStateAPrepare( void *item );
        // static int32_t      actionStateARoutine( void *item );
        // static int32_t      actionStateAExit( void *item );
        // static int32_t      actionStateBPrepare( void *item );
        // static int32_t      actionStateBRoutine( void *item );
        // static int32_t      actionStateBExit( void *item );
        // // ======== state action end ======== 

        // // ======== transfer check ======== 
        // static bool         checkTransEnvironment( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );

        // static bool         checkTransStateA2StateB( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );
        // static bool         checkTransStateB2StateA( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );
        // // ======== transfer check end ======== 
        String SWC = Util::transformToUppercase( _swcName );
        String swc = Util::transformToLowercase( _swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        stringStream << strNotice << Util::getNewLine()
                        << "// ======== state action ======== "
                        << Util::getNewLine();
        for( auto it = _stateConfig->_stateList.begin(); it != _stateConfig->_stateList.end(); ++it ) {
            stringStream << "static int32_t      " << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_PREPARE, R"($state$)", it->stateName ) << "( void *item );" << Util::getNewLine()
                            << "static int32_t      " << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_ROUTINE, R"($state$)", it->stateName ) << "( void *item );" << Util::getNewLine()
                            << "static int32_t      " << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_EXIT, R"($state$)", it->stateName ) << "( void *item );" << Util::getNewLine();
        }
        stringStream << "// ======== state action end ======== "
                        << Util::getNewLine();

        stringStream << "// ======== transfer check ======== "
                        << Util::getNewLine()
                        << "static bool         checkTransEnvironment( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );"
                        << Util::getNewLine();

        for ( auto it = _stateConfig->_transferList.begin(); it != _stateConfig->_transferList.end(); ++it ) {
            auto stateTrans = Util::splitString( it->first, '$' );

            if ( stateTrans.size() < 3 ) continue;

            if ( stateTrans[1] != stateTrans[2] ) {
                stringStream << "static bool         "
                                << Util::replace( Util::replace( DEF_REPLACE_FSM_TRANS_CHECK, R"($state1$)", stateTrans[1] ), R"($state2$)", stateTrans[2] )
                                << "( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );" << Util::getNewLine();
            }
        }

        // for( auto it = _stateConfig->_stateList.begin(); it != _stateConfig->_stateList.end(); ++it ) {
        //     for( auto it2 = _stateConfig->_stateList.begin(); it2 != _stateConfig->_stateList.end(); ++it2 ) {
        //         if ( it->stateName != it2->stateName ) {
        //             stringStream << "static bool         "
        //                             << Util::replace( Util::replace( DEF_REPLACE_FSM_TRANS_CHECK, R"($state1$)", it->stateName ), R"($state2$)", it2->stateName )
        //                             << "( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm );" << Util::getNewLine();
        //         }
        //     }
        // }
        stringStream << "// ======== transfer check end ======== ";

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateInterfaceImp( bool withNewLine )
    {
        String SWC = Util::transformToUppercase( _swcName );
        String swc = Util::transformToLowercase( _swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        stringStream << strNotice << Util::getNewLine();

        for ( const auto& state : _stateConfig->_stateList ) {
            stringStream << "static int32_t " << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_PREPARE, R"($state$)", state.stateName ) << "( void *item )" << Util::getNewLine()
                            << "{" << Util::getNewLine()
                            << "    UNUSED( item );" << Util::getNewLine()
                            << innerGenerateFsmStateInterfaceImpPrepare( state.entry, true )
                            << "};" << Util::getNewLine()
                            << Util::getNewLine()
                            << "static int32_t " << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_ROUTINE, R"($state$)", state.stateName ) << "( void *item )" << Util::getNewLine()
                            << "{" << Util::getNewLine()
                            << "    UNUSED( item );" << Util::getNewLine()
                            << innerGenerateFsmStateInterfaceImpRoutine( state.monitor, true )
                            << "};" << Util::getNewLine()
                            << Util::getNewLine()
                            << "static int32_t " << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_EXIT, R"($state$)", state.stateName ) << "( void *item )" << Util::getNewLine()
                            << "{" << Util::getNewLine()
                            << "    UNUSED( item );" << Util::getNewLine()
                            << innerGenerateFsmStateInterfaceImpExit( state.exit, true )
                            << "};" << Util::getNewLine()
                            << Util::getNewLine();
        }
        stringStream << innerGenerateFsmStateInterfaceImpTranstions( false );

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateInterfaceImpPrepare( const StateConfig::tagStateAction& action, bool withNewLine )
    {
        //String strIndent( indent, ' ' );
        std::ostringstream stringStream;

        stringStream << innerGenerateFsmStateAction( action, 4, false );

        stringStream << "    return 0;";

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateInterfaceImpRoutine( const StateConfig::tagStateMonitor& monitor, bool withNewLine )
    {
        //String strIndent( indent, ' ' );
        std::ostringstream stringStream;
        uint8_t indent = 4;
        String strCondition;

        for ( const auto& item : monitor.monitorList ) {
            strCondition.clear();
            strCondition = innerGenerateFsmStateCondition( item.condition, 0, false );

            if ( strCondition.empty() ) {
                stringStream << innerGenerateFsmStateAction( item.action, indent, false );
            } else {
                stringStream << "    if ( " << strCondition << " ) {" << Util::getNewLine()
                                << innerGenerateFsmStateAction( item.action, indent + 4, false )
                                << "    } else {" << Util::getNewLine()
                                << "        // Code to execute if conditions are false" << Util::getNewLine()
                                << "    }" << Util::getNewLine();
            }
        }
        stringStream << "    return 0;";

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateInterfaceImpExit( const StateConfig::tagStateAction& action, bool withNewLine )
    {
        //String strIndent( indent, ' ' );
        std::ostringstream stringStream;

        stringStream << innerGenerateFsmStateAction( action, 4, false );

        stringStream << "    return 0;";

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateInterfaceImpTranstions( bool withNewLine )
    {
        // String SWC = Util::transformToUppercase( _swcName );
        // String swc = Util::transformToLowercase( _swcName );
        // String Swc = swc;
        // Swc[0] = std::toupper( Swc[0] );

        // String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );
        std::ostringstream stringStream;

        stringStream << "// ======== transfer check imp ======== "
                        << Util::getNewLine()
                        << "bool checkTransEnvironment( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm )" << Util::getNewLine()
                        << "{" << Util::getNewLine()
                        << "    UNUSED( from );" << Util::getNewLine()
                        << "    UNUSED( to );" << Util::getNewLine()
                        << "    UNUSED( fsm );" << Util::getNewLine()
                        << "    return true;" << Util::getNewLine()
                        << "}" << Util::getNewLine()
                        << Util::getNewLine();
        for ( auto it = _stateConfig->_transferList.begin(); it != _stateConfig->_transferList.end(); ++it ) {
            auto stateTrans = Util::splitString( it->first, '$' );

            if ( stateTrans.size() < 3 ) continue;

            if ( stateTrans[1] != stateTrans[2] ) {
                stringStream << "bool "
                                << Util::replace( Util::replace( DEF_REPLACE_FSM_TRANS_CHECK, R"($state1$)", stateTrans[1] ), R"($state2$)", stateTrans[2] )
                                << "( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm )" << Util::getNewLine()
                                << "{" << Util::getNewLine()
                                << "    UNUSED( from );" << Util::getNewLine()
                                << "    UNUSED( to );" << Util::getNewLine()
                                << "    UNUSED( fsm );" << Util::getNewLine()
                                << "    return true;" << Util::getNewLine()
                                << "}" << Util::getNewLine()
                                << Util::getNewLine();
            }
        }
        // for( auto it = _stateConfig->_stateList.begin(); it != _stateConfig->_stateList.end(); ++it ) {
        //     for( auto it2 = _stateConfig->_stateList.begin(); it2 != _stateConfig->_stateList.end(); ++it2 ) {
        //         if ( it->stateName != it2->stateName ) {
        //             stringStream << "bool "
        //                             << Util::replace( Util::replace( DEF_REPLACE_FSM_TRANS_CHECK, R"($state1$)", it->stateName ), R"($state2$)", it2->stateName )
        //                             << "( TYPE_ARA_SWC_FSM_STATE from, TYPE_ARA_SWC_FSM_STATE to, void *fsm )" << Util::getNewLine()
        //                             << "{" << Util::getNewLine()
        //                             << "    UNUSED( from );" << Util::getNewLine()
        //                             << "    UNUSED( to );" << Util::getNewLine()
        //                             << "    UNUSED( fsm );" << Util::getNewLine()
        //                             << "    return true;" << Util::getNewLine()
        //                             << "}" << Util::getNewLine()
        //                             << Util::getNewLine();
        //         }
        //     }
        // }
        stringStream << "// ======== transfer check imp end ======== ";

        if ( withNewLine )    stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmContext( bool withNewLine )
    {
        String SWC = Util::transformToUppercase( _swcName );
        String swc = Util::transformToLowercase( _swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        stringStream << strNotice << Util::getNewLine()
                        << R"(DECLARE_SWC_FSM_CONTEXT( )" << _swcName << ", SWC_FSM_CONTEXT_ID_" << SWC << ", " << Util::getNewLine()
                        << innerGenerateFsmContextStates( true )
                        << innerGenerateFsmContextTransitions( true )
                        << "            checkTransEnvironment, "
                        << Util::replace( const_cast< const String& >( strState ), R"($state$)", "Standby" ) << ", "
                        << 0 << ", "
                        << Util::replace( DEF_REPLACE_FSM_INNERINIT, DEF_REPLACE_SWC_MODULE_NAME_swc, swc ) << ", "
                        << Util::replace( DEF_REPLACE_FSM_INNERROUTINE, DEF_REPLACE_SWC_MODULE_NAME_swc, swc ) << ", "
                        << Util::replace( DEF_REPLACE_FSM_INNEREXIT, DEF_REPLACE_SWC_MODULE_NAME_swc, swc )
                        << " )";

        if ( withNewLine ) stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmContextStates( bool withNewLine )
    {
//             DECLARE_SWC_FSM_STATES(
//                 DECLARE_SWC_FSM_STATE( DEF_STATE_$SWC$_Standby, NULL, NULL, NULL, DEF_INNER_$SWC$_ROUTINE_INTERVAL ),
//                 DECLARE_SWC_FSM_STATE( DEF_STATE_$SWC$_TempA, actionTempAPrepare, actionTempARoutine, actionTempAExit, DEF_INNER_$SWC$_ROUTINE_INTERVAL ),
//                 DECLARE_SWC_FSM_STATE( DEF_STATE_$SWC$_TempB, actionTempBPrepare, actionTempBRoutine, actionTempBExit, DEF_INNER_$SWC$_ROUTINE_INTERVAL ),
//             ),
        String strInternalFunc;
        ::std::ostringstream stringStream;

        String SWC = Util::transformToUppercase( _swcName );
        String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        stringStream << "            DECLARE_SWC_FSM_STATES(" << Util::getNewLine()
                        << "                DECLARE_SWC_FSM_STATE( " 
                        << Util::replace( const_cast< const String& >( strState ), R"($state$)", "Standby" ) 
                        << ", NULL, NULL, NULL, 0 ),"
                        << Util::getNewLine();

        for( auto it = _stateConfig->_stateList.begin(); it != _stateConfig->_stateList.end(); ++it ) {
            stringStream << "                DECLARE_SWC_FSM_STATE( "
                            << Util::replace( const_cast< const String& >( strState ), R"($state$)", it->stateName ) << ", "
                            << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_PREPARE, R"($state$)", it->stateName ) << ", "
                            << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_ROUTINE, R"($state$)", it->stateName ) << ", "
                            << Util::replace( DEF_REPLACE_FSM_STATE_ACTION_EXIT, R"($state$)", it->stateName ) << ", "
                            << it->interval 
                            << " ),"
                            << Util::getNewLine();
        }

        stringStream << "            ),";

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmContextTransitions( bool withNewLine )
    {
//             DECLARE_SWC_FSM_TRANSITIONS(
//                 DECLARE_SWC_FSM_TRANSITION( DEF_STATE_$SWC$_Standby, DEF_STATE_$SWC$_TempA, NULL ),
//                 DECLARE_SWC_FSM_TRANSITION( DEF_STATE_$SWC$_TempA, DEF_STATE_$SWC$_TempB, checkTransTempA2TempB ),
//                 DECLARE_SWC_FSM_TRANSITION( DEF_STATE_$SWC$_TempB, DEF_STATE_$SWC$_TempA, checkTransTempB2TempA ),
//             ),

        String strInternalFunc;
        ::std::ostringstream stringStream;

        String SWC = Util::transformToUppercase( _swcName );
        String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        stringStream << "            " << "DECLARE_SWC_FSM_TRANSITIONS(" << Util::getNewLine();

        if ( !_stateConfig->_stateList.empty() ) {
            stringStream << "                " << "DECLARE_SWC_FSM_TRANSITION( " 
                            << Util::replace( const_cast< const String& >( strState ), R"($state$)", "Standby" ) << ", "
                            << Util::replace( const_cast< const String& >( strState ), R"($state$)", _stateConfig->_stateList.front().stateName )
                            << ", NULL ),"
                            << Util::getNewLine();

            for ( auto it = _stateConfig->_transferList.begin(); it != _stateConfig->_transferList.end(); ++it ) {
                auto stateTrans = Util::splitString( it->first, '$' );

                if ( stateTrans.size() < 3 ) continue;

                if ( stateTrans[1] != stateTrans[2] ) {
                    stringStream << "                DECLARE_SWC_FSM_TRANSITION( "
                                    << Util::replace( const_cast< const String& >( strState ), R"($state$)", stateTrans[1] ) << ", "
                                    << Util::replace( const_cast< const String& >( strState ), R"($state$)", stateTrans[2] ) << ", "
                                    << Util::replace( Util::replace( DEF_REPLACE_FSM_TRANS_CHECK, R"($state1$)", stateTrans[1] ), R"($state2$)", stateTrans[2] ) 
                                    << " ),"
                                    << Util::getNewLine();
                }
            }

            // for ( auto it = _stateConfig->_stateList.begin(); it != _stateConfig->_stateList.end(); ++it ) {
            //     for ( auto it2 = _stateConfig->_stateList.begin(); it2 != _stateConfig->_stateList.end(); ++it2 ) {
            //         if ( it->stateName != it2->stateName ) {
            //             stringStream << "                DECLARE_SWC_FSM_TRANSITION( "
            //                             << Util::replace( const_cast< const String& >( strState ), R"($state$)", it->stateName ) << ", "
            //                             << Util::replace( const_cast< const String& >( strState ), R"($state$)", it2->stateName ) << ", "
            //                             << Util::replace( Util::replace( DEF_REPLACE_FSM_TRANS_CHECK, R"($state1$)", it->stateName ), R"($state2$)", it2->stateName ) 
            //                             << " ),"
            //                             << Util::getNewLine();
            //         }
            //     }
            // }
        }

        stringStream << "            ),";
        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateAction( const StateConfig::tagStateAction& action, uint8_t indent, bool withNewLine )
    {
        // struct tagStateActionItem {
        //     eStateActionType        type;
        //     //union {   // TODO : fixme
        //     struct {
        //         struct {
        //             bool            isForce;
        //             String   stateName;
        //         } trigger;
        //         _SignalValueList    setList;
        //     } action;
        // };
        String SWC = Util::transformToUppercase( _swcName );
        String swc = Util::transformToLowercase( _swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        const String strState = Util::replace( DEF_REPLACE_FSM_STATE, R"($SWC$)", SWC );

        String strIndent( indent, ' ' );

        ::std::ostringstream stringStream;

        for ( const auto& item : action.actionList ) {
            switch( item.type ) {
            case StateConfig::SAT_None:
            break;
            case StateConfig::SAT_Set:
                for ( const auto& setItem : item.action.setList ) {
                    if ( _signalConfig->signalMap().end() != _signalConfig->signalMap().find( setItem.first ) ) {
                        auto& signal = _signalConfig->signalMap().at( setItem.first );

                        stringStream << strIndent
                                        << "SET_SWC_SIGNAL_VALUE( " 
                                        << _swcName << ", "
                                        << signal.signalName
                                        << ", "
                                        << "( " << SignalConfig::valueType2String( signal.physicalValueType ) << " )"
                                        << SignalConfig::valueTo2String( signal.physicalValueType, setItem.second )
                                        << " );"
                                        << Util::getNewLine();
                    }
                }
            break;
            case StateConfig::SAT_Trigger:
                stringStream << strIndent
                                << Util::replace( DEF_REPLACE_FSM_TRANS, R"($swc$)", swc )
                                << "( "
                                << Util::replace( strState, R"($state$)", item.action.trigger.stateName )
                                << ", "
                                << ( ( item.action.trigger.isForce ) ? "true" : "false" )
                                << " );"
                                << Util::getNewLine()
                                << strIndent 
                                << "return 0;" 
                                << Util::getNewLine();
            break;
            default:
            break;
            }
        }

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String StateGenerator::innerGenerateFsmStateCondition( const StateConfig::tagStateCondition& condition, uint8_t indent, bool withNewLine )
    {
        // struct tagStateConditionItem {
        //     eStateConditionOperateType              op;
        //     String                           signalName;
        //     List< uint32_t >                 valueList;
        //     bool    parseFrom( const nlohmann::json& );
        //     void    clean( void );
        //     void    dump( uint8_t indent = 0 );
        // };

        // struct tagStateCondition {
        //     eStateConditionType                     type;
        //     List< tagStateConditionItem >    conditions;
        //     List< tagStateCondition >        children;
        //     bool    innerparseFrom( const nlohmann::json&, tagStateCondition& condition );
        //     bool    parseFrom( const nlohmann::json& );
        //     void    clean( void );
        //     void    dump( uint8_t indent = 0 );
        // };

        String SWC = Util::transformToUppercase( _swcName );
        String swc = Util::transformToLowercase( _swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        #define DEF_SWC_SIGNAL_SET_REPLACE          R"(SET_SWC_SIGNAL_VALUE( $SWc$, $signal$, $value$ ))"
        #define DEF_SWC_SIGNAL_GET_REPLACE          R"(GET_SWC_SIGNAL_VALUE( $SWc$, $signal$ ))"
        #define DEF_SWC_SIGNAL_CHECK_REPLACE        R"(CHECK_SWC_SIGNAL_VALUE( $SWc$, $signal$, $value$ ))"
        #define DEF_SWC_SIGNAL_CHECK_NOT_REPLACE    R"(CHECK_SWC_SIGNAL_NOT_VALUE( $SWc$, $signal$, $value$ ))"
        #define DEF_SWC_SIGNAL_CHECK_PRE_REPLACE    R"(( GET_SWC_SIGNAL_PRE_VALUE( $SWc$, $signal$ ) == $value$ ))"
        #define DEF_SWC_SIGNAL_UPDATE_REPLACE       R"(CHECK_SWC_SIGNAL_UPDATE_AND_CLEAN( $SWc$, $signal$ ))"

        String strIndent( indent, ' ' );

        ::std::ostringstream stringStream;

        stringStream << strIndent;

        for ( auto itConditions = condition.conditions.begin(); itConditions != condition.conditions.end(); ++itConditions ) {
            auto con = ( *itConditions );
            switch( con.op ) {
            case StateConfig::SOT_None:
            break;
            case StateConfig::SOT_GreaterThan:
                stringStream << " ( "
                                << Util::replace( Util::replace( DEF_SWC_SIGNAL_GET_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName )
                                << " > "
                                << con.valueList.front()
                                << " )";
            break;
            case StateConfig::SOT_GreaterThanOrEqual:
                stringStream << " ( "
                                << Util::replace( Util::replace( DEF_SWC_SIGNAL_GET_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName )
                                << " >= "
                                << con.valueList.front()
                                << " )";
            break;
            case StateConfig::SOT_LessThan:
                stringStream << " ( "
                                << Util::replace( Util::replace( DEF_SWC_SIGNAL_GET_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName )
                                << " < "
                                << con.valueList.front()
                                << " )";
            break;
            case StateConfig::SOT_LessThanOrEqual:
                stringStream << " ( "
                                << Util::replace( Util::replace( DEF_SWC_SIGNAL_GET_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName )
                                << " <= "
                                << con.valueList.front()
                                << " )";
            break;
            case StateConfig::SOT_Equal:
                stringStream << " ( "
                                << Util::replace( Util::replace( Util::replace( DEF_SWC_SIGNAL_CHECK_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName ), R"($value$)", SignalConfig::valueTo2String( _signalConfig->getPhysicalValueType( con.signalName ), con.valueList.front() ) )
                                << " )";
            break;
            case StateConfig::SOT_NotEqual:
                stringStream << " ( "
                                << Util::replace( Util::replace( Util::replace( DEF_SWC_SIGNAL_CHECK_NOT_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName ), R"($value$)", SignalConfig::valueTo2String( _signalConfig->getPhysicalValueType( con.signalName ), con.valueList.front() ) )
                                << " )";
            break;
            case StateConfig::SOT_Update:
                stringStream << " ( "
                                << Util::replace( Util::replace( DEF_SWC_SIGNAL_UPDATE_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName )
                                << " && "
                                << Util::replace( Util::replace( Util::replace( DEF_SWC_SIGNAL_CHECK_PRE_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName ), R"($value$)", SignalConfig::valueTo2String( _signalConfig->getPhysicalValueType( con.signalName ), con.valueList[0] ) )
                                << " && "
                                << Util::replace( Util::replace( Util::replace( DEF_SWC_SIGNAL_CHECK_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName ), R"($value$)", SignalConfig::valueTo2String( _signalConfig->getPhysicalValueType( con.signalName ), con.valueList[1] ) )
                                << " )";
            break;
            case StateConfig::SOT_IN:
                stringStream << " ( ";
                for ( auto it = con.valueList.begin(); it != con.valueList.end(); ++it ) {
                    stringStream << Util::replace( Util::replace( Util::replace( DEF_SWC_SIGNAL_CHECK_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName ), R"($value$)", SignalConfig::valueTo2String( _signalConfig->getPhysicalValueType( con.signalName ), *it ) );
                    if ( ( it + 1 ) != con.valueList.end() ) stringStream << " || ";
                }
                stringStream << " )";
            break;
            case StateConfig::SOT_NonIN:
                stringStream << " ( ";
                for ( auto it = con.valueList.begin(); it != con.valueList.end(); ++it ) {
                    stringStream << Util::replace( Util::replace( Util::replace( DEF_SWC_SIGNAL_CHECK_NOT_REPLACE, DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcName ), R"($signal$)", con.signalName ), R"($value$)", SignalConfig::valueTo2String( _signalConfig->getPhysicalValueType( con.signalName ), *it ) );
                    if ( ( it + 1 ) != con.valueList.end() ) stringStream << " && ";
                }
                stringStream << " )";
            break;
            default:
            break;
            }

            if ( itConditions != ( --( condition.conditions.end() ) ) ) {
                if ( condition.type == StateConfig::SCT_And ) {
                    stringStream << " && ";
                } else if ( condition.type == StateConfig::SCT_OR ) {
                    stringStream << " || ";
                } else {
                    // error
                }
            }
        }

        if ( !condition.children.empty() ) {
            for ( auto it = condition.children.begin(); it != condition.children.end(); ++it ) {
                if ( condition.type == StateConfig::SCT_And ) {
                    stringStream << R"( && \)"
                                    << Util::getNewLine()
                                    << strIndent << "    ("
                                    << innerGenerateFsmStateCondition( *it, 0, false )
                                    << ")";
                } else if ( condition.type == StateConfig::SCT_OR ) {
                    stringStream << R"( || \)"
                                    << Util::getNewLine()
                                    << strIndent << "    ("
                                    << innerGenerateFsmStateCondition( *it, 0, false )
                                    << ")";
                } else {
                    // error
                }
            }
        }

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }
} // namespace swctool
} // namespace ara
