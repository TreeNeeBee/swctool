#include <iostream>
#include "Typedef.hpp"
#include "Util.hpp"
#include "Path.hpp"
#include "System.hpp"
#include "SwcConfig.hpp"
#include "BuildTemplate.hpp"
#include "BuildGenerator.hpp"
#include "GeneratorMacroDefine.hpp"

namespace ara 
{
namespace swctool 
{
    BuildGenerator::BuildGenerator( const SharedHandle< ModuleConfig > config )
        : _moduleConfig( config )
    {
        ;
    }

    BuildGenerator::~BuildGenerator()
    {
        _moduleConfig.reset();
    }

    bool BuildGenerator::create( bool bForce )
    {
        UNUSED( bForce );
        String output = _moduleConfig->_outputFolder;

        String SWC = Util::transformToUppercase( _moduleConfig->_swcName );
        String swc = Util::transformToLowercase( _moduleConfig->_swcName );
        String Swc = swc;
        Swc[0] = ::std::toupper( Swc[0] );

        String strCMakeLists = DEF_TEMPLATE_BUILD_SWC_CMAKELISTS;

        Util::replace( strCMakeLists, DEF_REPLACE_SWC_MODULE_NAME_swc, swc );
        Util::replace( strCMakeLists, DEF_REPLACE_SWC_MODULE_NAME_Swc, Swc );
        Util::replace( strCMakeLists, DEF_REPLACE_SWC_MODULE_NAME_SWC, SWC );

        for ( const auto& it : DEF_TEMPLATE_BUILD_CMAKE_LIST ) {
            ::std::cout << "replace " << "$" + it.first + "$" << ::std::endl;
            Util::replace( strCMakeLists, "$" + it.first + "$", it.second );
        }

        System::writeTo( strCMakeLists, Path::append( output, DEF_TEMPLATE_BUILD_SWC_CMAKELISTS_FILENAME ) );
        ::std::cout << "BuildGenerator::create " << Path::append( output, DEF_TEMPLATE_BUILD_SWC_CMAKELISTS_FILENAME );
        return true;
    }

    void BuildGenerator::clean( void )
    {
        ;
    }
} // namespace swctool
} // namespace ara
