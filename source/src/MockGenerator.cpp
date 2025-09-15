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
    MockGenerator::MockGenerator( const String& swcName, SharedHandle< SignalConfig > config )
        : _swcName( swcName )
        , _signalConfig( config )
    {
        ;
    }

    MockGenerator::~MockGenerator()
    {
        _signalConfig.reset();
    }

    void MockGenerator::replace( String& str )
    {
        UNUSED( str );
    }

    String MockGenerator::generate( uint8_t type )
    {
        switch( static_cast<MockGenerateType>( type ) ) {
        case MGT_NONE:
            return "";
        case MGT_SignalMock:
            return innerGenerateSignalMock( false );
        case MGT_SignalMockImp:
            return innerGenerateSignalMockImp( false );
        case MGT_MainMock:
            return innerGenerateMainMock( false );
        default:
            return "";
        }
    }

    String MockGenerator::innerGenerateSignalMock( bool withNewLine )
    {
        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;

        stringStream << strNotice << Util::getNewLine();
        stringStream << "#ifdef ARA_SWC_BUILD_WITH_MOCK" << Util::getNewLine();

        std::ostringstream stringStreamRte;
        std::ostringstream stringStreamRteFormat;
        std::ostringstream stringStreamCom;
        uint16_t comSignalID = 0;
        for ( const auto& item : _signalConfig->signalMap() ) {
            auto& signal = item.second;

            switch ( signal.signalType ) {
            case SignalConfig::ST_RTE:
                if ( signal.isSend ) {
                    stringStreamRte << "DECLARE_SWC_RTE_WRITE( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << SignalConfig::valueType2String( signal.physicalValueType )
                                        << " )"
                                        << Util::getNewLine();
                    stringStreamRteFormat << "DECLARE_SWC_RTE_WRITE( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << "uint16_t"
                                        << " )"
                                        << Util::getNewLine();
                } else {
                    stringStreamRte << "DECLARE_SWC_RTE_READ( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << SignalConfig::valueType2String( signal.physicalValueType )
                                        << " )"
                                        << Util::getNewLine();
                    stringStreamRteFormat << "DECLARE_SWC_RTE_READ( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << "uint16_t"
                                        << " )"
                                        << Util::getNewLine();
                }
            break;
            case SignalConfig::ST_COM:
                for ( auto& signalID : signal.signalInterface ) {
                    stringStreamCom << "#define " << signalID << "        " << comSignalID++ << Util::getNewLine();
                }
            break;
            default:
            break;
            }
        }

        stringStream << stringStreamCom.str()
                        << R"(DECLARE_SWC_COM_READ_MOCK)" << Util::getNewLine()
                        << R"(DECLARE_SWC_COM_WRITE_MOCK)" << Util::getNewLine();
        stringStream << "#ifdef ARA_SWC_BUILD_WITH_SIGNAL_FORMAT" << Util::getNewLine()
                        << stringStreamRteFormat.str()
                        << "#else" << Util::getNewLine()
                        << stringStreamRte.str()
                        << "#endif" << Util::getNewLine();

        stringStream << "#endif" << Util::getNewLine();

        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String MockGenerator::innerGenerateSignalMockImp( bool withNewLine )
    {
        String strNotice( DEF_CODEGENERATOR_COMMON_NOTICE );
        std::ostringstream stringStream;
        std::ostringstream stringStreamRte;
        std::ostringstream stringStreamRteFormat;

        stringStream << strNotice << Util::getNewLine();
        stringStream << "#ifdef ARA_SWC_BUILD_WITH_MOCK" << Util::getNewLine();

        stringStream << "DECLARE_SWC_COM_READ_IMP_MOCK" << Util::getNewLine()
                        << "DECLARE_SWC_COM_WRITE_IMP_MOCK" << Util::getNewLine();

        for ( const auto& item : _signalConfig->signalMap() ) {
            auto& signal = item.second;

            if ( signal.signalType == SignalConfig::ST_RTE ) {
                if ( signal.isSend ) {
                    stringStreamRte << "DECLARE_SWC_RTE_WRITE_IMP_MOCK( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << SignalConfig::valueType2String( signal.physicalValueType )
                                        << ", "
                                        << "DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL( "
                                        << signal.initValue << ", " << signal.factor << ", " << signal.offset << ", " << SignalConfig::valueType2String( signal.physicalValueType ) << " )"
                                        << " )"
                                        << Util::getNewLine();
                    stringStreamRteFormat << "DECLARE_SWC_RTE_WRITE_IMP_MOCK( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << "uint16_t"
                                        << ", 0 )"
                                        << Util::getNewLine();

                } else {
                    stringStreamRte << "DECLARE_SWC_RTE_READ_IMP_MOCK( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << SignalConfig::valueType2String( signal.physicalValueType )
                                        << ", "
                                        << "DECLARE_SWC_FORMAT_SIGNAL_2_PHYSICAL( "
                                        << signal.initValue << ", " << signal.factor << ", " << signal.offset << ", " << SignalConfig::valueType2String( signal.physicalValueType ) << " )"
                                        << " )"
                                        << Util::getNewLine();
                    stringStreamRteFormat << "DECLARE_SWC_RTE_READ_IMP_MOCK( "
                                        << signal.signalInterface[0]
                                        << ", "
                                        << signal.signalInterface[1]
                                        << ", "
                                        << "uint16_t"
                                        << ", 0 )"
                                        << Util::getNewLine();
                }
            } else {
                // do nothing
            }
        }
        stringStream << "#ifdef ARA_SWC_BUILD_WITH_SIGNAL_FORMAT" << Util::getNewLine()
                << stringStreamRteFormat.str()
                << "#else" << Util::getNewLine()
                << stringStreamRte.str()
                << "#endif" << Util::getNewLine();

        stringStream << "#endif" << Util::getNewLine();
        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

    String MockGenerator::innerGenerateMainMock( bool withNewLine )
    {
        std::ostringstream stringStream;
        if ( withNewLine )  stringStream << Util::getNewLine();

        return stringStream.str();
    }

} // namespace swctool
} // namespace ara
