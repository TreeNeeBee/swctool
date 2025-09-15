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
    SignalGenerator::SignalGenerator( const String& swcName, SharedHandle< SignalConfig > config )
        : _swcName( swcName )
        , _signalConfig( config )
    {
        ;
    }

    SignalGenerator::~SignalGenerator()
    {
        _signalConfig.reset();
    }

    void SignalGenerator::replace( String& str )
    {
        UNUSED( str );
    }

    String SignalGenerator::generate( uint8_t type )
    {
        switch( static_cast< SignalGenerateType >( type ) ) {
        case SGT_NONE:
            return "";
        case SGT_SignalValueDef:
            return innerGenerateSignalValueDef();
        case SGT_SignalInterface:
            return innerGenerateSignalInterface();
        // case SGT_BuildMacro:
        //     return innerGenerateBuildMacro();
        case SGT_SignalInterfaceImp:
            return innerGenerateSignalInterfaceImp();
        case SGT_RteInternalInterface:
            return innerGenerateRteInternalInterface();
        case SGT_RteInternalInterfaceImp:
            return innerGenerateRteInternalInterfaceImp();
        default:
            return "";
        }
    }

    String SignalGenerator::innerGenerateSignalValueDef( bool withNewLine )
    {
        String str( DEF_CODEGENERATOR_COMMON_NOTICE );
        // TODO 
        // 1. load from dbc file
        // 2. make signal enum list in config
        return ( withNewLine ? ( str + Util::getNewLine() ) : str );
    }

    String SignalGenerator::innerGenerateSignalInterface( bool withNewLine )
    {
        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        stringStream.str("");
        stringStream.clear();
        stringStream << strNotice << Util::getNewLine();
        for ( const auto& signalItem : _signalConfig->signalMap() ) {
            const auto& signal = signalItem.second;
            switch ( signal.signalType ) {
            case SignalConfig::ST_SIM:
            case SignalConfig::ST_RTE:
            case SignalConfig::ST_COM:
                stringStream << "DECLARE_SWC_SIGNAL( "
                                << _swcName
                                << ", "
                                << signal.signalName
                                << ", "
                                << SignalConfig::valueType2String( signal.physicalValueType )
                                << ", "
                                << SignalConfig::valueType2String( signal.rawValueType )
                                << " )"
                                << Util::getNewLine();
            break;
            case SignalConfig::ST_Internal:
                stringStream << "DECLARE_SWC_SIGNAL( "
                                << _swcName
                                << ", "
                                << signal.signalName
                                << ", "
                                << SignalConfig::valueType2String( signal.physicalValueType )
                                << ", "
                                << SignalConfig::valueType2String( signal.rawValueType )
                                << " )"
                                << Util::getNewLine();
            break;
            case SignalConfig::ST_None:
                // do nothing
            break;
            }
        }

        if ( withNewLine ) stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String SignalGenerator::innerGenerateSignalInterfaceImp( bool withNewLine )
    {
        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;
        String strInternalFunc;
        stringStream.str("");
        stringStream.clear();
        stringStream << strNotice << Util::getNewLine();
        for ( const auto& signalItem : _signalConfig->signalMap() ) {
            const auto& signal = signalItem.second;
            if ( signal.isSend ) {
                switch ( signal.signalType ) {
                case SignalConfig::ST_SIM:
                    // DECLARE_SWC_IMP_SIM_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue )
                    stringStream << "DECLARE_SWC_IMP_SIM_SEND_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_RTE:
                    //DECLARE_SWC_IMP_RTE_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )
                    stringStream << "DECLARE_SWC_IMP_RTE_SEND_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue << ", " << "( innerValue >= " << signal.minValue << " && innerValue <= " << signal.maxValue << " )" << ", " << signal.factor << ", " << signal.offset
                                    << ", "
                                    << signal.signalInterface[0] << ", " << signal.signalInterface[1]
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_COM:
                    //DECLARE_SWC_IMP_COM_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalTxList, _signalTxCount )
                    stringStream << "DECLARE_SWC_IMP_COM_SEND_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue << ", " << "( innerValue >= " << signal.minValue << " && innerValue <= " << signal.maxValue << " )" << ", " << signal.factor << ", " << signal.offset;

                    stringStream << ", DECLARE_SWC_SIGNAL_LIST ( ";
                    for ( auto it = signal.signalInterface.begin(); it != signal.signalInterface.end(); ++it ){
                        stringStream << *it;
                        if ( ( it + 1 ) != signal.signalInterface.end() ) stringStream << ", ";
                    }
                    stringStream << " ), " << signal.signalInterface.size();

                    stringStream << " )" << Util::getNewLine();
                break;
                case SignalConfig::ST_Internal:
                    //DECLARE_SWC_IMP_INTERNAL_SEND_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _sendFunc )
                    // generate internal send imp
                    strInternalFunc = "innerSend" + _swcName + signal.signalName;
                    stringStream << "void " << strInternalFunc << "( " << SignalConfig::valueType2String( signal.physicalValueType ) << " value )" << Util::getNewLine()
                                    << "{ " << Util::getNewLine()
                                    << "    UNUSED( value );" << Util::getNewLine()
                                    << R"(    //implement with your special send)" << Util::getNewLine()
                                    << "}" << Util::getNewLine()
                                    << Util::getNewLine();

                    stringStream << "DECLARE_SWC_IMP_INTERNAL_SEND_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue << ", " << "( innerValue >= " << signal.minValue << " && innerValue <= " << signal.maxValue << " )" << ", " << signal.factor << ", " << signal.offset
                                    << ", " << strInternalFunc
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_None:
                    // do nothing
                break;
                }
            } else {
                switch ( signal.signalType ) {
                case SignalConfig::ST_SIM:
                    // DECLARE_SWC_IMP_SIM_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue )
                    stringStream << "DECLARE_SWC_IMP_SIM_RECEIVE_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_RTE:
                    //DECLARE_SWC_IMP_RTE_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _portName, _deName )
                    stringStream << "DECLARE_SWC_IMP_RTE_RECEIVE_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue << ", " << "( innerValue >= " << signal.minValue << " && innerValue <= " << signal.maxValue << " )" << ", " << signal.factor << ", " << signal.offset
                                    << ", "
                                    << signal.signalInterface[0] << ", " << signal.signalInterface[1]
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_COM:
                    //DECLARE_SWC_IMP_COM_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _signalRx )
                    stringStream << "DECLARE_SWC_IMP_COM_RECEIVE_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue << ", " << "( innerValue >= " << signal.minValue << " && innerValue <= " << signal.maxValue << " )" << ", " << signal.factor << ", " << signal.offset
                                    << ", "
                                    << signal.signalInterface[0]
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_Internal:
                    //DECLARE_SWC_IMP_INTERNAL_RECEIVE_SIGNAL( _moduleName, _signalName, _valueType, _signalType, _defaultValue, _check, _factor, _offset, _receiveFunc )
                    // generate internal recv imp
                    strInternalFunc = "innerRecv" + _swcName + signal.signalName;
                    stringStream << SignalConfig::valueType2String( signal.physicalValueType ) << " " << strInternalFunc << "( void )" << Util::getNewLine()
                                    << "{ " << Util::getNewLine()
                                    << R"(    //implement with your special send)" << Util::getNewLine()
                                    << "    return " << signal.initValue << ";" << Util::getNewLine()
                                    << "}" << Util::getNewLine()
                                    << Util::getNewLine();

                    stringStream << "DECLARE_SWC_IMP_INTERNAL_RECEIVE_SIGNAL( "
                                    << _swcName
                                    << ", "
                                    << signal.signalName
                                    << ", "
                                    << SignalConfig::valueType2String( signal.physicalValueType )
                                    << ", "
                                    << SignalConfig::valueType2String( signal.rawValueType )
                                    << ", "
                                    << signal.initValue << ", " << "( innerValue >= " << signal.minValue << " && innerValue <= " << signal.maxValue << " )" << ", " << signal.factor << ", " << signal.offset
                                    << ", " << strInternalFunc
                                    << " )"
                                    << Util::getNewLine();
                break;
                case SignalConfig::ST_None:
                    // do nothing
                break;
                }
            }
        }

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String SignalGenerator::innerGenerateBuildMacro( bool withNewLine )
    {
        std::ostringstream stringStream;

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String SignalGenerator::innerGenerateRteInternalInterface( bool withNewLine )
    {
        UNUSED( withNewLine );
        return "";
    }

    String SignalGenerator::innerGenerateRteInternalInterfaceImp( bool withNewLine )
    {
        UNUSED( withNewLine );
        return "";
    }

    String SignalGenerator::innerGenerateRteMock( bool withNewLine )
    {
        //String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }
} // namespace swctool
} // namespace ara
