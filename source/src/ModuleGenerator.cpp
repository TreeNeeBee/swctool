#include <iostream>
#include "Path.hpp"
#include "System.hpp"

#include "SwcConfig.hpp"
#include "CodeUtil.hpp"
#include "ModuleGenerator.hpp"

namespace ara 
{
namespace swctool 
{
    ModuleGenerator::ModuleGenerator( const SharedHandle< ModuleConfig > config )
        : _moduleConfig( config )
    {
        ;
    }

    ModuleGenerator::~ModuleGenerator()
    {
        _moduleConfig.reset();
    }

    bool ModuleGenerator::create( bool bForce )
    {
        std::string strModuleFolder = Path::getApplicationFolder( true ) + _moduleConfig->_outputFolder;

        ::std::cout << "ModuleGenerator::create " << strModuleFolder << ::std::endl;
        if ( System::isDirectory( strModuleFolder ) ) {
            if ( bForce ) {
                // backup before create
                backup();
            } else {
                // module already exit
                return true;
            }
        }

        ::boost::system::error_code ec;
        if ( !System::createDirectory( strModuleFolder, ec ) ) {
            // can not create dir
            ::std::cout << ec << ::std::endl;

            return false;
        }

        // make module struct
        innerGenerateStruct( strModuleFolder, true );
        return true;
    }

    bool ModuleGenerator::update( bool bCreate )
    {
        UNUSED( bCreate );
        return true;
    }

    void ModuleGenerator::clean( void )
    {
        // do nothing
        ;
    }

    void ModuleGenerator::remove( void )
    {
        std::string strModuleFolder = Path::append( Path::getApplicationFolder(), _moduleConfig->_outputFolder );
        
        if ( System::isDirectory( strModuleFolder ) ) {
            // backup before remove 
            backup();

            ::boost::system::error_code ec;
            System::removeDirectory( strModuleFolder, ec );
        }
    }

    void ModuleGenerator::backup( void )
    {
        std::string strModuleFolder = Path::append( Path::getApplicationFolder(), _moduleConfig->_outputFolder );

        if ( System::isDirectory( strModuleFolder ) ) {
            std::string ts = System::getCurrentDateTime();

            ::boost::system::error_code ec;
            System::rename( strModuleFolder, strModuleFolder + "_" + ts, ec );
        }
    }

    void ModuleGenerator::repair( void )
    {
        ;
    }

    bool ModuleGenerator::valid( void )
    {
        return true;
    }

    String ModuleGenerator::getModuleFolder( bool bWithSlash ) noexcept
    {
        String strPath = Path::append( Path::getApplicationFolder(), _moduleConfig->_outputFolder );

        return bWithSlash ? Path::append( strPath ) : strPath;
    }

    bool ModuleGenerator::innerGenerateStruct( const String& output, bool replace )
    {
        // doc/
        // source/
        //      inc/
        //      src/
        //      _util/
        //          inc/
        //          src/
        // test/
        // CMakeLists.txt
        std::string strDocFolder    = Path::append( output, "doc" );
        std::string strSourceFolder = Path::append( output, "source" );
        std::string strUtilFolder   = Path::append( strSourceFolder, "_util" );
        std::string strTestFolder   = Path::append( output, "test" );

        if ( !innerGenerateDoc( strDocFolder, replace ) )           return false;
        if ( !innerGenerateSource( strSourceFolder, replace ) )     return false;
        if ( !innerGenerateUtil( strUtilFolder, replace ) )         return false;
        if ( !innerGenerateTest( strTestFolder, replace ) )         return false;

        return true;
    }

    bool ModuleGenerator::innerGenerateDoc( const String& output, bool replace )
    {
        boost::system::error_code ec;
        if ( replace && System::isDirectory( output ) )  System::remove( output, ec );

        if ( System::exist( output ) )  return false;

        return System::createDirectory( output, ec );
    }

    bool ModuleGenerator::innerGenerateSource( const String& output, bool replace )
    {
        boost::system::error_code ec;
        if ( replace && System::isDirectory( output ) )  System::remove( output, ec );

        if ( System::exist( output ) )  return false;

        if ( !System::createDirectory( output, ec ) )   return false;
        if ( !System::createDirectory( Path::append( output, "inc" ), ec ) )    return false;
        if ( !System::createDirectory( Path::append( output, "src" ), ec ) )    return false;

        return true;
    }

    bool ModuleGenerator::innerGenerateUtil( const String& output, bool replace )
    {
        boost::system::error_code ec;
        if ( replace && System::isDirectory( output ) )  System::remove( output, ec );

        if ( System::exist( output ) )  return false;

        if ( !System::createDirectory( output, ec ) )   return false;
        if ( !System::createDirectory( Path::append( output, "inc" ), ec ) )    return false;
        if ( !System::createDirectory( Path::append( output, "src" ), ec ) )    return false;

        return true;
    }

    bool ModuleGenerator::innerGenerateTest( const String& output, bool replace )
    {
        boost::system::error_code ec;
        if ( replace && System::isDirectory( output ) )  System::remove( output, ec );

        if ( System::exist( output ) )  return false;

        return System::createDirectory( output, ec );
    }
} // namespace swctool
} // namespace ara
