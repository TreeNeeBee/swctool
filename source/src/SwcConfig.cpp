#include <iostream>
#include "Util.hpp"
#include "System.hpp"
#include "SwcConfig.hpp"

namespace ara
{
namespace swctool
{
    #define DECLARE_INNER_JSON_GET_STRING( obj, key, defaultValue ) \
                ( obj.contains( key ) && obj[ key ].is_string() ) ? obj[ key ].get< String >() : defaultValue

    #define DECLARE_INNER_JSON_GET_INT( obj, key, defaultValue ) \
                ( obj.contains( key ) && obj[ key ].is_number() ) ? obj[ key ].get< int64_t >() : defaultValue

    #define DECLARE_INNER_JSON_GET_UINT( obj, key, defaultValue ) \
                ( obj.contains( key ) && obj[ key ].is_number() ) ? obj[ key ].get< uint64_t >() : defaultValue

    #define DECLARE_INNER_JSON_GET_BOOL( obj, key, defaultValue ) \
                ( obj.contains( key ) && obj[ key ].is_boolean() ) ? obj[ key ].get< bool >() : defaultValue

    #define DECLARE_INNER_JSON_GET_FLOAT( obj, key, defaultValue ) \
                ( obj.contains( key ) && obj[ key ].is_number() ) ? obj[ key ].get< double >() : defaultValue

    static uint32_t s_innerTransferKey = 0;
    #define DECLARE_INNER_FORMAT_TRANSFER_KEY( from, to )   ( ::std::to_string( s_innerTransferKey++ ) + "$" + from + "$" + to )

    SwcConfig::SwcConfig()
        : _moduleConfig( ::std::make_shared< ModuleConfig > () )
        , _commentConfig( ::std::make_shared< CommentConfig > () )
        , _signalConfig( ::std::make_shared< SignalConfig > () )
        , _stateConfig( ::std::make_shared< StateConfig > ( _signalConfig ) )
    {
        ;
    }

    SwcConfig::~SwcConfig()
    {
        _moduleConfig->clean();
        _commentConfig->clean();
        _signalConfig->clean();
        _stateConfig->clean();

        _moduleConfig.reset();
        _commentConfig.reset();
        _signalConfig.reset();
        _stateConfig.reset();
    }

    void SwcConfig::clean( void )
    {
        _moduleConfig->clean();
        _commentConfig->clean();
        _signalConfig->clean();
        _stateConfig->clean();
    }

    void SwcConfig::restore( void )
    {
        ;
    }

    bool SwcConfig::parseFrom( const nlohmann::json& obj )
    {
        bool ret = false;
        if ( obj.contains( "module" ) && obj["module"].is_object() ) {
            ret = _moduleConfig->parseFrom( obj["module"] );
        }

        if ( ret && obj.contains( "comment" ) && obj["comment"].is_object() ) {
            ret = _commentConfig->parseFrom( obj["comment"] );
        }

        if ( ret && obj.contains( "signals" ) && obj["signals"].is_array() ) {
            ret = _signalConfig->parseFrom( obj["signals"] );
        }

        if ( ret && obj.contains( "states" ) && obj["states"].is_array() ) {
            ret = _stateConfig->parseFrom( obj["states"] );
        }

        return ret;
    }

    bool SwcConfig::parseFrom( const String& str )
    {
        auto json = nlohmann::json::parse( str );

        return parseFrom( json );
    }

    void SwcConfig::syncTo( nlohmann::json& obj )
    {
        if ( obj.contains( "module" ) ) obj.erase( "module" );
        obj[ "module" ] = nlohmann::json::object();
        _moduleConfig->syncTo( obj[ "module" ] );

        if ( obj.contains( "comment" ) ) obj.erase( "comment" );
        obj[ "comment" ] = nlohmann::json::object();
        _commentConfig->syncTo( obj[ "comment" ] );

        if ( obj.contains( "signals" ) ) obj.erase( "signals" );
        obj[ "signals" ] = nlohmann::json::array();
        _signalConfig->syncTo( obj[ "signals" ] );

        if ( obj.contains( "states" ) ) obj.erase( "states" );
        obj[ "states" ] = nlohmann::json::array();
        _stateConfig->syncTo( obj[ "states" ] );
    }

    void SwcConfig::syncTo( String& str )
    {
        nlohmann::json obj;
        syncTo( obj );

        str = obj.dump( 4, ' ', true );
    }

    void SwcConfig::dump( uint8_t indent )
    {
        _moduleConfig->dump( indent );
        _commentConfig->dump( indent );
        _signalConfig->dump( indent );
        _stateConfig->dump( indent );
    }

    bool SwcConfig::valid( void )
    {
        return ( _moduleConfig->valid() && \
                    _commentConfig->valid() && \
                    _signalConfig->valid() && \
                    _stateConfig->valid() );
    }

    ModuleConfig::ModuleConfig()
        : _hasUtil( false )
        , _signalFormat( false )
        , _mock( false )
        , _interval( 10 )
        , _swcName( "default" )
        , _outputFolder( "./output" )
        , _cTime( System::getCurrentDateTime() )
        , _mTime( System::getCurrentDateTime() )
    {
        ;
    }

    ModuleConfig::~ModuleConfig()
    {
        clean();
    }

    void ModuleConfig::clean( void )
    {
        _hasUtil        = false;
        _signalFormat   = false;
        _mock           = false;
        _interval       = 10;
        _swcName        = "";
        _outputFolder   = "";
        _cTime          = "";
        _mTime          = "";
    }

    void ModuleConfig::restore( void )
    {
        // TODO
    }

    bool ModuleConfig::parseFrom( const nlohmann::json& obj )
    {
        if ( obj.empty() || !obj.is_object() )  return false;

        _hasUtil        = DECLARE_INNER_JSON_GET_BOOL( obj, "util", _hasUtil );
        _signalFormat   = DECLARE_INNER_JSON_GET_BOOL( obj, "signalFormat", _signalFormat );
        _mock           = DECLARE_INNER_JSON_GET_BOOL( obj, "mock", _mock );
        _interval       = DECLARE_INNER_JSON_GET_UINT( obj, "interval", _interval );
        _swcName        = DECLARE_INNER_JSON_GET_STRING( obj, "name", _swcName );
        _outputFolder   = DECLARE_INNER_JSON_GET_STRING( obj, "output", "./output" );
        _cTime          = DECLARE_INNER_JSON_GET_STRING( obj, "ctime", "" );
        _mTime          = DECLARE_INNER_JSON_GET_STRING( obj, "mtime", "" );

        return true;
    }

    bool ModuleConfig::parseFrom( const String& str )
    {
        auto obj = nlohmann::json::parse( str );

        return parseFrom( obj );
    }

    void ModuleConfig::syncTo( nlohmann::json& obj )
    {
        if ( !obj.is_object() )  return;

        obj["util"]             = _hasUtil;
        obj["signalFormat"]     = _signalFormat;
        obj["mock"]             = _mock;
        obj["interval"]         = _interval;
        obj["swc"]              = _swcName;
        obj["output"]           = _outputFolder;
        obj["cTime"]            = _cTime;
        obj["mTime"]            = _mTime;
    }

    void ModuleConfig::dump( uint8_t indent )
    {
        std::string strIdent( indent, ' ' );
        ::std::cout << strIdent << "swc: "              << _swcName << ::std::endl
                    << strIdent << "util: "             << ( _hasUtil ? "true" : "false" ) << ::std::endl
                    << strIdent << "signalFormat: "     << ( _signalFormat ? "true" : "false" ) << ::std::endl
                    << strIdent << "mock: "             << ( _mock ? "true" : "false" ) << ::std::endl
                    << strIdent << "interval: "         << _interval << ::std::endl
                    << strIdent << "output: "           << _outputFolder << ::std::endl
                    << strIdent << "cTime: "            << _cTime << ::std::endl
                    << strIdent << "mTime: "            << _mTime << ::std::endl;
    }

    bool ModuleConfig::valid( void ) 
    {
        return true;
    }

    CommentConfig::CommentConfig()
        : _author( "" )
        , _email( "" )
        , _platform( "" )
        , _hardware( "" )
        , _project( "" )
    {
        ;
    }

    CommentConfig::~CommentConfig()
    {
        ;
    }

    void CommentConfig::clean( void )
    {
        _author     = "";
        _email      = "";
        _platform   = "";
        _hardware   = "";
        _project    = "";
    }

    void CommentConfig::restore( void )
    {
        // TODO
    }

    bool CommentConfig::parseFrom( const nlohmann::json& obj )
    {
        if ( obj.empty() || !obj.is_object() )  return false;

        _author     = DECLARE_INNER_JSON_GET_STRING( obj, "author", _author );
        _email      = DECLARE_INNER_JSON_GET_STRING( obj, "email", _email );
        _platform   = DECLARE_INNER_JSON_GET_STRING( obj, "platform", _platform );
        _hardware   = DECLARE_INNER_JSON_GET_STRING( obj, "hardware", _hardware );
        _project    = DECLARE_INNER_JSON_GET_STRING( obj, "project", _project );

        return true;
    }

    bool CommentConfig::parseFrom( const String& str )
    {
        auto obj = nlohmann::json::parse( str );

        return parseFrom( obj );
    }

    void CommentConfig::syncTo( nlohmann::json& obj )
    {
        if ( !obj.is_object() )  return;

        obj[ "author" ]     = _author;
        obj[ "email" ]      = _email;
        obj[ "platform" ]   = _platform;
        obj[ "hardware" ]   = _hardware;
        obj[ "project" ]    = _project;
    }

    void CommentConfig::dump( uint8_t indent )
    {
        String strIndent( indent, ' ' );

        ::std::cout << strIndent << "author: "      << _author      << ::std::endl
                    << strIndent << "email: "       << _email       << ::std::endl
                    << strIndent << "platform: "    << _platform    << ::std::endl
                    << strIndent << "hardware: "    << _hardware    << ::std::endl
                    << strIndent << "project: "     << _project     << ::std::endl;
    }

    bool CommentConfig::valid( void )
    {
        return true;
    }

    bool StateConfig::tagStateAction::parseFrom( const nlohmann::json& obj, StateConfig& state, const String& stateName )
    {
        if ( !obj.is_object() )  return false;

        for ( auto& itemConfig : obj.items() ) {
            tagStateActionItem item;
            if ( Util::transformToLowercase( itemConfig.key() ) == "set" ) {
                item.type = eStateActionType::SAT_Set;
                // parse signal value list
                if ( itemConfig.value().is_array() ) {
                    for ( auto& element : itemConfig.value() ) {
                        for ( auto it = element.begin(); it != element.end(); ++it ) {
                            item.action.setList.emplace_back( it.key(), state._signalConfig->getPhysicalValue( it.key(), ::nlohmann::json{ { it.key(), *it } } ) );
                        }
                    }
                }
            } else if ( Util::transformToLowercase( itemConfig.key() ) == "trigger" ) {
                item.type = eStateActionType::SAT_Trigger;
                // parse trigger
                item.action.trigger.isForce      = DECLARE_INNER_JSON_GET_BOOL( itemConfig.value(), "force", false );
                item.action.trigger.stateName    = DECLARE_INNER_JSON_GET_STRING( itemConfig.value(), "target", "" );
                state._transferList.emplace( DECLARE_INNER_FORMAT_TRANSFER_KEY( stateName, item.action.trigger.stateName ), item );
            } else {
                item.type = eStateActionType::SAT_None;
                // stop parse
            }
            actionList.push_back( item );
        }
        return true;
    }

    void StateConfig::tagStateAction::clean( void )
    {
        for ( auto& actionItem: actionList ) {
            if ( actionItem.type == eStateActionType::SAT_Set ) {
                actionItem.action.setList.clear();
            }
        }
        actionList.clear();
    }

    void StateConfig::tagStateAction::dump( uint8_t indent )
    {
        String strIndent( indent, ' ' );
        for ( auto& item : actionList ) {
            ::std::cout << strIndent << "{ " << ::std::endl;
            ::std::cout << strIndent << "    type: "        << static_cast<int>( item.type ) << ::std::endl;
            ::std::cout << strIndent << "    isForce: "     << ( item.action.trigger.isForce ? "true" : "false" ) << ::std::endl;
            ::std::cout << strIndent << "    stateName: "   << item.action.trigger.stateName << ::std::endl;
            for ( auto& value : item.action.setList ) {
                ::std::cout << strIndent << "    { key: "   << value.first << ", value: " << value.second << "}" << ::std::endl;
            }
            ::std::cout << strIndent << "}" << ::std::endl;
        }
    }

    bool StateConfig::tagStateConditionItem::parseFrom( const nlohmann::json& itemConfig, StateConfig& state )
    {
        signalName          = DECLARE_INNER_JSON_GET_STRING( itemConfig, "signal", "" );

        std::string strOP   = DECLARE_INNER_JSON_GET_STRING( itemConfig, "operator", "" );
        UnorderedMap< String, eStateConditionOperateType > mapOperator = {
            { ">",          eStateConditionOperateType::SOT_GreaterThan },
            { ">=",         eStateConditionOperateType::SOT_GreaterThanOrEqual },
            { "<",          eStateConditionOperateType::SOT_LessThan },
            { "<=",         eStateConditionOperateType::SOT_LessThanOrEqual },
            { "=",          eStateConditionOperateType::SOT_Equal },
            { "!=",         eStateConditionOperateType::SOT_NotEqual },
            { "update",     eStateConditionOperateType::SOT_Update },
            { "in",         eStateConditionOperateType::SOT_IN },
            { "notin",      eStateConditionOperateType::SOT_NonIN }
        };
        if ( mapOperator.find( strOP ) != mapOperator.end() ) {
            op = mapOperator[strOP];
        } else {
            op = eStateConditionOperateType::SOT_None;
        }

        if ( itemConfig.contains( "value" ) ) {
            valueList.emplace_back( state._signalConfig->getPhysicalValue( signalName, nlohmann::json{ { signalName, itemConfig[ "value" ] } } ) );
        } else if ( itemConfig.contains( "valueList" ) && itemConfig[ "valueList" ].is_array() ) {
            for ( auto& signal : itemConfig[ "valueList" ].items() ) {
                valueList.emplace_back( state._signalConfig->getPhysicalValue( signalName, nlohmann::json{ { signalName, signal.value() } } ) );
            }
        } else if ( itemConfig.contains( "from" ) && \
                        itemConfig.contains( "to" ) ) {
            valueList.emplace_back( state._signalConfig->getPhysicalValue( signalName, nlohmann::json{ { signalName, itemConfig["from"] } } ) );
            valueList.emplace_back( state._signalConfig->getPhysicalValue( signalName, nlohmann::json{ { signalName, itemConfig["to"] } } ) );
        } else {
            ;
        }

        return true;
    }

    void StateConfig::tagStateConditionItem::clean( void )
    {
        op = eStateConditionOperateType::SOT_None;
        valueList.clear();
    }

    void StateConfig::tagStateConditionItem::dump( uint8_t indent )
    {
        String strIndent( indent, ' ' );

        ::std::cout << strIndent << "op: "      << static_cast< int >( op ) << ::std::endl
                    << strIndent << "signal: "  << signalName << ::std::endl;
        
        ::std::cout << strIndent << "value:[ ";
        for ( auto& value: valueList ) {
            ::std::cout << value << ", ";
        }
        ::std::cout << "]" << ::std::endl;
    }

    bool StateConfig::tagStateCondition::innerparseFrom( const nlohmann::json& config, tagStateCondition& condition, StateConfig& state )
    {
        nlohmann::json item;

        if ( config.contains( "and" ) && config[ "and" ].is_array() ) {
            condition.type = eStateConditionType::SCT_And;
            item = config[ "and" ];
        } else if ( config.contains( "or" ) && config[ "or" ].is_array() ) {
            condition.type = eStateConditionType::SCT_OR;
            item = config[ "or" ];
        } else {
            // no condition
            condition.type = eStateConditionType::SCT_None;
            return true;
        }

        for ( auto& innerItem : item ) {
            if ( innerItem.contains( "and" ) || innerItem.contains( "or" ) ) {
                tagStateCondition chConds;
                innerparseFrom( innerItem, chConds, state );
                condition.children.emplace_back( chConds );
            } else {
                tagStateConditionItem con;
                con.parseFrom( innerItem, state );
                condition.conditions.emplace_back( con );
            }
        }

        return true;
    }

    bool StateConfig::tagStateCondition::parseFrom( const nlohmann::json& config, StateConfig& state )
    {
        return innerparseFrom( config, *this, state );
    }

    void StateConfig::tagStateCondition::clean( void )
    {
        for ( auto& item : conditions ) {
            item.clean();
        }
        conditions.clear();

        for ( auto& ch : children ) {
            ch.clean();
        }
        children.clear();
    }

    void StateConfig::tagStateCondition::dump( uint8_t indent )
    {
        String strIndent( indent, ' ' );

        for ( auto& item : conditions ) {
            ::std::cout << strIndent << "{" << ( ( type == StateConfig::SCT_And ) ? "and" : "or" ) << ::std::endl;
            item.dump( indent + 4 );
            ::std::cout << strIndent << "}" << ( ( type == StateConfig::SCT_And ) ? "and" : "or" ) << ::std::endl;
        }

        for ( auto& ch : children ) {
            ::std::cout << strIndent << "{" << ( ( type == StateConfig::SCT_And ) ? "and" : "or" ) << ::std::endl;
            ch.dump( indent + 4 );
            ::std::cout << strIndent << "}" << ( ( type == StateConfig::SCT_And ) ? "and" : "or" ) << ::std::endl;
        }
    }

    bool StateConfig::tagStateMonitor::parseFrom( const nlohmann::json& config, StateConfig& stateConfig, const String& stateName )
    {
        if ( !config.is_array() )   return false;

        for ( auto& monitorItem : config ) {
            tagStateMonitorItem item;
            if ( monitorItem.contains( "conditions" ) && monitorItem[ "conditions" ].is_object() ) {
                item.condition.parseFrom( monitorItem[ "conditions" ], stateConfig );
            }

            if ( monitorItem.contains( "set" ) && monitorItem[ "set" ].is_array() ) {
                nlohmann::json jsonObject = {{ "set", monitorItem[ "set" ].get< nlohmann::json::array_t >() }};
                item.action.parseFrom( jsonObject, stateConfig, stateName );
            }

            if ( monitorItem.contains( "trigger" ) && monitorItem[ "trigger" ].is_object() ) {
                nlohmann::json jsonObject = {{ "trigger", monitorItem[ "trigger" ] }};
                item.action.parseFrom( jsonObject, stateConfig, stateName );
            }
            monitorList.emplace_back( item );
        }

        return true;
    }

    void StateConfig::tagStateMonitor::clean( void )
    {
        for ( auto& item : monitorList ) {
            item.action.clean();
            item.condition.clean();
        }

        monitorList.clear();
    }

    void StateConfig::tagStateMonitor::dump( uint8_t indent )
    {
        String strIndent( indent, ' ' );
        for( auto& item : monitorList ) {
            ::std::cout << strIndent << "condition: { " << ::std::endl;
            item.condition.dump( indent + 4 );
            ::std::cout << strIndent << "}" << ::std::endl;

            ::std::cout << strIndent << "action: { " << ::std::endl;
            item.action.dump( indent + 4 );
            ::std::cout << strIndent << "}" << ::std::endl;
        }
    }

    bool StateConfig::tagState::parseFrom( const nlohmann::json& obj, StateConfig& state )
    {
        asDefault   = DECLARE_INNER_JSON_GET_BOOL( obj, "default", false );
        stateName   = DECLARE_INNER_JSON_GET_STRING( obj, "name", "" );
        interval    = DECLARE_INNER_JSON_GET_UINT( obj, "interval", 0 );
        
        bool ret    = true;

        if ( obj.contains( "entry" ) && obj["entry"].is_object() ) {
            ret = entry.parseFrom( obj["entry"], state, stateName );
        }

        if ( ret && obj.contains( "exit" ) && obj["exit"].is_object() ) {
            exit.parseFrom( obj["exit"], state, stateName );
        }

        if ( ret && obj.contains( "monitor" ) && obj["monitor"].is_array() ) {
            monitor.parseFrom( obj["monitor"], state, stateName );
        }

        return ret;
    }

    void StateConfig::tagState::clean()
    {
        entry.clean();
        exit.clean();
        monitor.clean();
    }

    void StateConfig::tagState::dump( uint8_t indent )
    {
        String strIndent( indent, ' ' );
        ::std::cout << strIndent << "default: " << asDefault << ::std::endl
                    << strIndent << "state: "   << stateName << ::std::endl;

        ::std::cout << strIndent << "entry: {" << ::std::endl;
        entry.dump( indent + 4 );
        ::std::cout << strIndent << "} " << ::std::endl;

        ::std::cout << strIndent << "exit: {" << ::std::endl;
        exit.dump( indent + 4 );
        ::std::cout << strIndent << "} " << ::std::endl;

        ::std::cout << strIndent << "monitor: {" << ::std::endl;
        monitor.dump( indent + 4 );
        ::std::cout << strIndent << "} " << ::std::endl;
    }

    StateConfig::StateConfig( const SharedHandle< SignalConfig > signalConfig )
        : _signalConfig( signalConfig )
    {
        ;
    }

    StateConfig::~StateConfig()
    {
        clean();

        _signalConfig.reset();   
    }

    void StateConfig::clean( void )
    {
        for ( auto& item: _stateList ) {
            item.clean();
        }

        _stateList.clear();
    }

    void StateConfig::restore( void )
    {
        // TODO
        ;
    }

    bool StateConfig::parseFrom( const nlohmann::json& obj )
    {
        if ( !obj.is_array() )  return false;

        for ( auto& item : obj ) {
            tagState state;

            if ( state.parseFrom( item, *this ) ) {
                if ( state.asDefault ) {
                    // make sure default state first 
                    _stateList.emplace_front( state );
                } else {
                    _stateList.emplace_back( state );
                }
            } else {
                // parse state error
                ;
            }
        }
        return true;
    }

    bool StateConfig::parseFrom( const String& str )
    {
        auto json = nlohmann::json::parse( str );

        return parseFrom( json );
    }

    void StateConfig::syncTo( nlohmann::json& json )
    {
        UNUSED( json );
        //json["states"] = ;
    }

    void StateConfig::dump( uint8_t indent )
    {
        std::string strIdent( indent, ' ' );

        for ( auto& item : _stateList ) {
            ::std::cout << strIdent << "{ " << ::std::endl;
            item.dump( indent + 4 );
            ::std::cout << strIdent << "}" << ::std::endl;
        }
        for ( auto& item : _transferList ) {
            ::std::cout << "transfer: " << item.first << ::std::endl;
        }
    }

    bool StateConfig::valid( void )
    {
        return true;
    }

    bool SignalConfig::tagSignalItem::parseFrom( const nlohmann::json& json )
    {
        std::string str;
        str         = DECLARE_INNER_JSON_GET_STRING( json, "send-receive", "" );
        isSend      = ( str == "send" ) ? true : false;
        signalName  = DECLARE_INNER_JSON_GET_STRING( json, "name", "" );
        factor      = DECLARE_INNER_JSON_GET_FLOAT( json, "factor", 1.0f );
        offset      = DECLARE_INNER_JSON_GET_INT( json, "offset", 0 );

        str                 = DECLARE_INNER_JSON_GET_STRING( json, "rawValueType", "" );
        rawValueType        = SignalConfig::formatRawValueType( str );

        str                 = DECLARE_INNER_JSON_GET_STRING( json, "physicalValueType", "" );
        physicalValueType   = SignalConfig::formatRawValueType( str );

        str                 = DECLARE_INNER_JSON_GET_STRING( json, "type", "" );
        signalType          = formatSignalType( str );

        if ( physicalValueType == SignalConfig::SVT_BOOL ) {
            initValue   = DECLARE_INNER_JSON_GET_BOOL( json, "initValue", false );
            minValue    = DECLARE_INNER_JSON_GET_BOOL( json, "min", false );
            maxValue    = DECLARE_INNER_JSON_GET_BOOL( json, "max", false );
        } else if ( physicalValueType == SignalConfig::SVT_INT8 || \
                physicalValueType == SignalConfig::SVT_INT16 || \
                physicalValueType == SignalConfig::SVT_INT32 || \
                physicalValueType == SignalConfig::SVT_INT64 ) {
            initValue   = DECLARE_INNER_JSON_GET_INT( json, "initValue", 0 );
            minValue    = DECLARE_INNER_JSON_GET_INT( json, "min", 0 );
            maxValue    = DECLARE_INNER_JSON_GET_INT( json, "max", 0 );
        } else if ( physicalValueType == SignalConfig::SVT_UINT8 || \
                physicalValueType == SignalConfig::SVT_UINT16 || \
                physicalValueType == SignalConfig::SVT_UINT32 || \
                physicalValueType == SignalConfig::SVT_UINT64 ) {
            initValue   = DECLARE_INNER_JSON_GET_UINT( json, "initValue", 0 );
            minValue    = DECLARE_INNER_JSON_GET_UINT( json, "min", 0 );
            maxValue    = DECLARE_INNER_JSON_GET_UINT( json, "max", 0 );
        } else if ( physicalValueType == SignalConfig::SVT_FLOAT || \
                physicalValueType == SignalConfig::SVT_FLOAT64 ) {
            initValue   = DECLARE_INNER_JSON_GET_FLOAT( json, "initValue", 0.0f );
            minValue    = DECLARE_INNER_JSON_GET_FLOAT( json, "min", 0.0f );
            maxValue    = DECLARE_INNER_JSON_GET_FLOAT( json, "max", 0.0f );
        } else {
            ;
        }

        if ( signalType == eSignalType::ST_RTE ) {
            if ( json.contains( "interface" ) && json[ "interface" ].is_string() ) {
                signalInterface.emplace_back( json[ "interface" ].get< std::string >() );
            }

            if ( json.contains( "prototype" ) && json[ "prototype" ].is_string() ) {
                signalInterface.emplace_back( json[ "prototype" ].get< std::string >() );
            }
        } else if ( signalType == eSignalType::ST_COM ) {
            if ( json.contains( "signalList" ) && json[ "signalList" ].is_array() ) {
                for ( auto& innerItem : json["signalList"] ) {
                    signalInterface.emplace_back( innerItem.get< std::string >() );
                }
            }
        } else {
            // do nothing
            ;
        }

        return true;
    }

    void SignalConfig::tagSignalItem::clean( void )
    {
        signalInterface.clear();
    }

    void SignalConfig::tagSignalItem::dump( uint8_t indent ) 
    {
        std::string strIdent( indent, ' ' );

        ::std::cout << strIdent << "is send: "              << ( isSend ? "true" : "false" ) << ::std::endl
                    << strIdent << "initValue: "            << initValue << ::std::endl
                    << strIdent << "signalName: "           << signalName << ::std::endl
                    << strIdent << "factor "                << factor << ::std::endl
                    << strIdent << "offset: "               << offset << ::std::endl
                    << strIdent << "minValue: "             << minValue << ::std::endl
                    << strIdent << "maxValue: "             << maxValue << ::std::endl
                    << strIdent << "signalType: "           << ::std::to_string( static_cast< uint8_t >( signalType ) ) << ::std::endl
                    << strIdent << "rawValueType: "         << ::std::to_string( static_cast< uint8_t >( rawValueType ) ) << ::std::endl
                    << strIdent << "physicalValueType: "    << ::std::to_string( static_cast< uint8_t >( physicalValueType ) ) << ::std::endl
                    << strIdent << "interface: { "          << ::std::endl;

        for ( auto& str : signalInterface ) {
            ::std::cout << strIdent << "    " << str << std::endl;
        }

        ::std::cout << strIdent << "}" << std::endl;
    }

    SignalConfig::SignalConfig()
    {
        ;
    }

    SignalConfig::~SignalConfig()
    {
        clean();
    }

    void SignalConfig::clean( void )
    {
        for ( auto& item : _signalMap ) {
            item.second.clean();
        }
        _signalMap.clear();
    }

    void SignalConfig::restore( void )
    {
        // TODO
        ;
    }

    bool SignalConfig::parseFrom( const nlohmann::json& obj )
    {
        if ( !obj.is_array() )  return false;

        for ( auto& item : obj ) {
            tagSignalItem signal;
            if ( signal.parseFrom( item ) ) {
                _signalMap.emplace( signal.signalName, signal );
            } else {
                // parse signal error
                ;
            }
        }
        return true;
    }

    bool SignalConfig::parseFrom( const String& str )
    {
        auto json = nlohmann::json::parse( str );

        return parseFrom( json );
    }

    void SignalConfig::syncTo( nlohmann::json& )
    {
        // TODO
        ;
    }

    void SignalConfig::dump( uint8_t indent )
    {
        std::string strIdent( indent, ' ' );

        for ( auto& item : _signalMap ) {
            ::std::cout << strIdent << "{ " << ::std::endl;
            item.second.dump( indent + 4 );
            ::std::cout << strIdent << "}" << ::std::endl;
        }
    }

    bool SignalConfig::valid( void )
    {
        return true;
    }

    VariantType SignalConfig::getPhysicalValue( const String& signal, const nlohmann::json& obj )
    {
        if ( ( _signalMap.find( signal ) == _signalMap.end() ) || !( obj.is_object() ) )    return VariantType( false );
        ::std::cout << "SignalConfig::getPhysicalValue: " << signal << " : " << ::std::to_string( _signalMap[signal].physicalValueType ) << " : " << obj << ::std::endl;

        switch( _signalMap[signal].physicalValueType ) {
        case SVT_BOOL:
            return VariantType( DECLARE_INNER_JSON_GET_BOOL( obj, signal, false ) );
        case SVT_INT8:
        case SVT_INT16:
        case SVT_INT32:
        case SVT_INT64:
            return VariantType( DECLARE_INNER_JSON_GET_INT( obj, signal, 0 ) );
        case SVT_UINT8:
        case SVT_UINT16:
        case SVT_UINT32:
        case SVT_UINT64:
            return VariantType( DECLARE_INNER_JSON_GET_UINT( obj, signal, 0 ) );
        case SVT_FLOAT:
        case SVT_FLOAT64:
            ::std::cout << "SignalConfig::getPhysicalValue float: " << VariantType( DECLARE_INNER_JSON_GET_FLOAT( obj, signal, 0.0f ) ) << ::std::endl;
            return VariantType( DECLARE_INNER_JSON_GET_FLOAT( obj, signal, 0.0f ) );
        default:
            return VariantType( false );
        }
    }

    SignalConfig::eValueType SignalConfig::getPhysicalValueType( const String& signal )
    {
        if ( _signalMap.find( signal ) == _signalMap.end() ) return SignalConfig::SVT_None;

        return _signalMap[signal].physicalValueType;
    }

    String SignalConfig::valueTo2String( eValueType type, const VariantType& value )
    {
        if ( ( type == SVT_None ) || value.empty() )    return "";

        switch( type ) {
        case SVT_BOOL:
            return ( ( ::boost::get< bool >( &value ) ) && ( *( ::boost::get< bool >( &value ) ) ) ) ? "true" : "false";
        case SVT_INT8:
            return ::std::to_string( ::boost::get< int64_t >( &value ) ? static_cast< int8_t >( *( ::boost::get< int64_t >( &value ) ) ) : 0 ); 
        case SVT_INT16:
            return ::std::to_string( ::boost::get< int64_t >( &value ) ? static_cast< int16_t >( *( ::boost::get< int64_t >( &value ) ) ) : 0 ); 
        case SVT_INT32:
            return ::std::to_string( ::boost::get< int64_t >( &value ) ? static_cast< int32_t >( *( ::boost::get< int64_t >( &value ) ) ) : 0 ); 
        case SVT_INT64:
            return ::std::to_string( ::boost::get< int64_t >( &value ) ? static_cast< int64_t >( *( ::boost::get< int64_t >( &value ) ) ) : 0 ); 
        case SVT_UINT8:
            return ::std::to_string( ::boost::get< uint64_t >( &value ) ? static_cast< uint8_t >( *( ::boost::get< uint64_t >( &value ) ) ) : 0 ); 
        case SVT_UINT16:
            return ::std::to_string( ::boost::get< uint64_t >( &value ) ? static_cast< uint16_t >( *( ::boost::get< uint64_t >( &value ) ) ) : 0 ); 
        case SVT_UINT32:
            return ::std::to_string( ::boost::get< uint64_t >( &value ) ? static_cast< uint32_t >( *( ::boost::get< uint64_t >( &value ) ) ) : 0 ); 
        case SVT_UINT64:
            return ::std::to_string( ::boost::get< uint64_t >( &value ) ? static_cast< uint64_t >( *( ::boost::get< uint64_t >( &value ) ) ) : 0 ); 
        case SVT_FLOAT:
            return ::std::to_string( ::boost::get< double >( &value ) ? static_cast< float >( *( ::boost::get< double >( &value ) ) ) : 0.0f ); 
        case SVT_FLOAT64:
            return ::std::to_string( ::boost::get< double >( &value ) ? static_cast< double >( *( ::boost::get< double >( &value ) ) ) : 0.0f ); 
        default:
            return "";
        }
    }

    String SignalConfig::valueType2String( const eValueType& valueType )
    {
        switch( valueType ) {
            case SVT_None:      return "";
            case SVT_INT8:      return "int8_t";
            case SVT_UINT8:     return "uint8_t";
            case SVT_INT16:     return "int16_t";
            case SVT_UINT16:    return "uint16_t";
            case SVT_INT32:     return "int32_t";
            case SVT_UINT32:    return "uint32_t";
            case SVT_INT64:     return "int64_t";
            case SVT_UINT64:    return "uint64_t";
            case SVT_BOOL:      return "bool";
            case SVT_FLOAT:     return "float";
            case SVT_FLOAT64:   return "double";
        }

        return "";
    }

    SignalConfig::eSignalType SignalConfig::formatSignalType( const String& str )
    {
        if ( str == "rte" ) {
            return eSignalType::ST_RTE;
        } else if ( str == "com" ) {
            return eSignalType::ST_COM;
        } else if ( str == "internal" ) {
            return eSignalType::ST_Internal;
        } else if ( str == "sim" ) {
            return eSignalType::ST_SIM;
        } else {
            return eSignalType::ST_None;
        }
    }

    SignalConfig::eValueType SignalConfig::formatRawValueType( const String& str )
    {
        if ( str == "int8" || str == "int8_t" ) {
            return eValueType::SVT_INT8;
        } else if ( str == "uint8" || str == "uint8_t" ) {
            return eValueType::SVT_UINT8;
        } else if ( str == "int16" || str == "int16_t" ) {
            return eValueType::SVT_INT16;
        } else if ( str == "uint16" || str == "uint16_t" ) {
            return eValueType::SVT_UINT16;
        } else if ( str == "int32" || str == "int32_t" ) {
            return eValueType::SVT_INT32;
        } else if ( str == "uint32" || str == "uint32_t" ) {
            return eValueType::SVT_UINT32;
        } else if ( str == "int64" || str == "int64_t" ) {
            return eValueType::SVT_INT64;
        } else if ( str == "uint64" || str == "uint64_t" ) {
            return eValueType::SVT_UINT64;
        } else if ( str == "bool" ) {
            return eValueType::SVT_BOOL;
        } else if ( str == "float" ) {
            return eValueType::SVT_FLOAT;
        } else if ( str == "double" ) {
            return eValueType::SVT_FLOAT64;
        } else {
            return eValueType::SVT_None;
        }
    }
} // namespace swctool
} // namespace ara
