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
    CodeGenerator::CodeGenerator( const SharedHandle< SwcConfig > config )
        : _swcName( config->moduleConfig()->_swcName )
        , _swcConfig( config )
        , _commentGenerator( ::std::make_shared< CommentGenerator > ( _swcName, config->commentConfig() ) )
        , _signalGenerator( ::std::make_shared< SignalGenerator > ( _swcName, config->signalConfig() ) )
        , _stateGenerator( ::std::make_shared< StateGenerator > ( _swcName, config->signalConfig(), config->stateConfig() ) )
        , _mockGenerator( ::std::make_shared< MockGenerator > ( _swcName, config->signalConfig() ) )
    {
        ::std::cout << "CodeGenerator " << _swcName << ::std::endl;

        innerInitReplaceMap();
        innerInitGenerateMap();
    }

    CodeGenerator::~CodeGenerator()
    {
        _swcConfig.reset();
        _commentGenerator.reset();
        _signalGenerator.reset();
        _stateGenerator.reset();
        _mockGenerator.reset();

        _replaceMap.clear();
        _generateMap.clear();
    }

    bool CodeGenerator::create( bool bForce )
    {
        UNUSED( bForce );
        String output = _swcConfig->moduleConfig()->_outputFolder;

        innerGenerateDoc( Path::append( output, "doc" ) );
        innerGenerateSource( Path::append( output, "source" ) );
        innerGenerateUtil( Path::append( Path::append( output, "source" ), "_util" ) );
        innerGenerateTest( Path::append( output, "test" ) );

        return true;
    }

    bool CodeGenerator::update( bool bCreate )
    {
        UNUSED( bCreate );
        String output = _swcConfig->moduleConfig()->_outputFolder;

        return true;
    }

    void CodeGenerator::clean( void )
    {
        ;
    }

    void CodeGenerator::remove( void )
    {
        ;
    }

    void CodeGenerator::backup( void )
    {
        ;
    }

    void CodeGenerator::repair( void )
    {
        ;
    }

    bool CodeGenerator::valid( void )
    {
        return true;
    }

    bool CodeGenerator::load( void )
    {
        return true;
    }

    void CodeGenerator::registerUtilCodeMap( const String& fileName, const String& path, const String& content )
    {
        if ( fileName.empty() || path.empty() || content.empty() )  return;

        if ( _utilCodeMap.find( fileName ) == _utilCodeMap.end() ) {
            _utilCodeMap.emplace( fileName, Pair< String, String >( path, content ) );
        } else {
            _utilCodeMap[fileName] = Pair< String, String >( path, content );
        }
    }

    void CodeGenerator::registerSwcCodeMap( const String& fileName, const String& path, const String& content )
    {
        if ( fileName.empty() || path.empty() || content.empty() )  return;

        if ( _swcCodeMap.find( fileName ) == _swcCodeMap.end() ) {
            _swcCodeMap.emplace( fileName, Pair< String, String >( path, content ) );
        } else {
            _swcCodeMap[fileName] = Pair< String, String >( path, content );
        }
    }

    void CodeGenerator::registerReplaceMap( const String& oldStr, const String& newStr )
    {
        if ( _replaceMap.find( oldStr ) == _replaceMap.end() ) {
            _replaceMap.emplace( oldStr, newStr );
        } else {
            _replaceMap[ oldStr ] = newStr;
        }
    }

    void CodeGenerator::registerGenerateMap( const String& startStr, const String& endStr, std::function< String() >& generate )
    {
        if ( _generateMap.find( { startStr, endStr } ) == _generateMap.end() ) {
            _generateMap.emplace( Pair< String, String >( startStr, endStr ), generate );
        } else {
            _generateMap[ { startStr, endStr } ] = generate;
        }
    }

    bool CodeGenerator::innerInitReplaceMap( void )
    {
        String SWC = Util::transformToUppercase( _swcConfig->moduleConfig()->_swcName );
        String swc = Util::transformToLowercase( _swcConfig->moduleConfig()->_swcName );
        String Swc = swc;
        Swc[0] = std::toupper( Swc[0] );

        _replaceMap = {
            { DEF_REPLACE_SWC_MODULE_NAME_SWC, SWC },
            { DEF_REPLACE_SWC_MODULE_NAME_swc, swc },
            { DEF_REPLACE_SWC_MODULE_NAME_Swc, Swc },
            { DEF_REPLACE_SWC_MODULE_NAME_SWc, _swcConfig->moduleConfig()->_swcName },
            { DEF_REPLACE_COMMENT( date ), _swcConfig->moduleConfig()->_mTime },
            { DEF_REPLACE_COMMENT( interval ), ::std::to_string( _swcConfig->moduleConfig()->_interval ) },
            { DEF_REPLACE_COMMENT( default_state ), Util::replace( Util::replace(  DEF_REPLACE_FSM_STATE, DEF_REPLACE_SWC_MODULE_NAME_SWC, SWC ), DEF_REPLACE_COMMENT( state ), ( !_swcConfig->stateConfig()->_stateList.empty() ) ? _swcConfig->stateConfig()->_stateList.front().stateName : "default" ) }
        };

        return true;
    }

    bool CodeGenerator::innerInitGenerateMap( void )
    {
        _generateMap = {
            { Pair< String, String >( DEF_CODEGENERATOR_SIGNAL_VALUE_DEF_START,         DEF_CODEGENERATOR_SIGNAL_VALUE_DEF_END ),           ::std::bind( &SignalGenerator::generate, _signalGenerator, SignalGenerator::SGT_SignalValueDef ) },
            { Pair< String, String >( DEF_CODEGENERATOR_SIGNAL_INTERFACE_START,         DEF_CODEGENERATOR_SIGNAL_INTERFACE_END ),           ::std::bind( &SignalGenerator::generate, _signalGenerator, SignalGenerator::SGT_SignalInterface ) },
            { Pair< String, String >( DEF_CODEGENERATOR_SIGNAL_INTERFACE_IMP_START,     DEF_CODEGENERATOR_SIGNAL_INTERFACE_IMP_END ),       ::std::bind( &SignalGenerator::generate, _signalGenerator, SignalGenerator::SGT_SignalInterfaceImp ) },
            //{ Pair< String, String >( DEF_CODEGENERATOR_BUILD_MACRO_START,              DEF_CODEGENERATOR_BUILD_MACRO_END ),                ::std::bind( &SignalGenerator::generate, _signalGenerator, SignalGenerator::SGT_BuildMacro ) },
            { Pair< String, String >( DEF_CODEGENERATOR_FSM_STATE_VALUE_DEF_START,      DEF_CODEGENERATOR_FSM_STATE_VALUE_DEF_END ),        ::std::bind( &StateGenerator::generate, _stateGenerator, StateGenerator::SGT_FsmStateValueDef ) },
            { Pair< String, String >( DEF_CODEGENERATOR_FSM_STATE_INTERFACE_START,      DEF_CODEGENERATOR_FSM_STATE_INTERFACE_END ),        ::std::bind( &StateGenerator::generate, _stateGenerator, StateGenerator::SGT_FsmStateInterface ) },
            { Pair< String, String >( DEF_CODEGENERATOR_FSM_STATE_INTERFACE_IMP_START,  DEF_CODEGENERATOR_FSM_STATE_INTERFACE_IMP_END ),    ::std::bind( &StateGenerator::generate, _stateGenerator, StateGenerator::SGT_FsmStateInterfaceImp ) },
            { Pair< String, String >( DEF_CODEGENERATOR_FSM_CONTEXT_START,              DEF_CODEGENERATOR_FSM_CONTEXT_END ),                ::std::bind( &StateGenerator::generate, _stateGenerator, StateGenerator::SGT_FsmContext ) },
            { Pair< String, String >( DEF_CODEGENERATOR_SIGNAL_MOCK_START,              DEF_CODEGENERATOR_SIGNAL_MOCK_END ),                ::std::bind( &MockGenerator::generate, _mockGenerator, MockGenerator::MGT_SignalMock ) },
            { Pair< String, String >( DEF_CODEGENERATOR_SIGNAL_MOCK_IMP_START,          DEF_CODEGENERATOR_SIGNAL_MOCK_IMP_END ),            ::std::bind( &MockGenerator::generate, _mockGenerator, MockGenerator::MGT_SignalMockImp ) }
        };

        return true;
    }

    bool CodeGenerator::innerLoadUtil( void )
    {
        ::std::cout << "CodeGenerator::innerLoadUtil" << ::std::endl;
        _utilCodeMap.clear();
        for ( auto& item : DEF_UTIL_SWC_FILE_LIST ) {
            _utilCodeMap.emplace( item );
        }

        return true;
    }

    bool CodeGenerator::innerLoadSwcFromTemplate( void )
    {
        String Swc = _swcConfig->moduleConfig()->_swcName;
        Swc[0] = std::toupper( Swc[0] );

        #define DEF_SWC_FILE_NAME_REPLACE   R"($Swc$)"

        _swcCodeMap.clear();
        for ( auto& item : _swcCodeMap ) {
            _swcCodeMap.emplace( Util::replace( item.first, DEF_SWC_FILE_NAME_REPLACE, Swc ), item.second );
        }

        return true;
    }

    bool CodeGenerator::innerLoadSwcFromPath( const String& sourceRoot )
    {
        String Swc = _swcConfig->moduleConfig()->_swcName;
        Swc[0] = std::toupper( Swc[0] );

        #define DEF_SWC_FILE_NAME_REPLACE   R"($Swc$)"

        _swcCodeMap.clear();
        for ( auto& item : DEF_TEMPLATE_SWC_FILE_LIST ) {
            String filePath = Path::append( Path::append( sourceRoot, item.second.first ), Util::replace( item.first, DEF_SWC_FILE_NAME_REPLACE, Swc ) );

            if ( System::exist( filePath ) ) {
                // load string from file
                _swcCodeMap.emplace( Util::replace( item.first, DEF_SWC_FILE_NAME_REPLACE, Swc ), Pair< String, String >( item.second.first, System::readFrom( filePath ) ) );
            } else {
                // file not exit, use default
                _swcCodeMap.emplace( Util::replace( item.first, DEF_SWC_FILE_NAME_REPLACE, Swc ), item.second );
            }
        }

        return true;
    }

    bool CodeGenerator::innerGenerateDoc( const String& path, bool replace )
    {
        UNUSED( path );
        UNUSED( replace );
        return true;
    }

    bool CodeGenerator::innerGenerateSource( const String& sourcePath, bool replace )
    {
        if ( System::exist( sourcePath ) && System::isDirectory( sourcePath ) ) {
            innerLoadSwcFromPath( sourcePath );
        } else {
            return false;
        }

        for ( auto& item: _swcCodeMap ) {
            innerGenerateSourceImp( item.second.second );

            System::writeTo( item.second.second, Path::append( Path::append( sourcePath, item.second.first ), item.first ), replace ); 
        }

        return true;
    }

    bool CodeGenerator::innerGenerateSourceImp( String& str )
    {
        _commentGenerator->replace( str );

        for ( const auto& item : _replaceMap ) {
            Util::replace( str, item.first, item.second );
        }

        for ( const auto& item : _generateMap ) {
            if ( String::npos != str.find( item.first.first ) && \
                    String::npos != str.find( item.first.second ) ) {
                str = Util::replaceWithMark( str, \
                                                item.first.first, \
                                                item.first.second, \
                                                item.second() );
            }
        }

        return true;
    }

    bool CodeGenerator::innerGenerateUtil( const String& utilPath, bool replace )
    {
        if ( System::exist( utilPath ) && System::isDirectory( utilPath ) ) {
            innerLoadUtil();
        } else {
            ::std::cout << "CodeGenerator::innerGenerateUtil not exist or not directory " << utilPath << ::std::endl;
        
            return false;
        }
        // generate util code
        for ( auto& item : _utilCodeMap ) {
            if ( item.first.empty() || item.second.second.empty() )    continue;

            System::writeTo( item.second.second, Path::append( Path::append( utilPath, item.second.first ), item.first ), replace );
        }

        return true;
    }
    
    bool CodeGenerator::innerGenerateTest( const String& path, bool replace )
    {
        UNUSED( path );
        UNUSED( replace );
        return true;
    }
} // namespace swctool
} // namespace ara
