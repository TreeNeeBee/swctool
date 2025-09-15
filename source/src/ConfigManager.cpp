#include <string>
#include <fstream>
#include "Typedef.hpp"
#include "System.hpp"
#include "ConfigManager.hpp"

namespace ara 
{
namespace swctool 
{
    ConfigManager::ConfigManager() noexcept
        : _config( ::std::make_shared< SwcConfig > () )
    {
        ;
    }

    ConfigManager::~ConfigManager()
    {
        _config->clean();
        _config.reset();
    }

    bool ConfigManager::load( const String& strConfigFile ) noexcept
    {
        ::std::ifstream file( strConfigFile );

        if ( !file.is_open() ) {
            //std::cerr << "Failed to open file!" << std::endl;
            return false;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string fileContents = buffer.str();
        file.close();

        return parseSwcConfig( fileContents );
    }

    void ConfigManager::sync( const String& strConfigFile ) noexcept
    {
        std::string fileContents;
        _config->syncTo( fileContents );

        System::writeTo( fileContents, strConfigFile );
    }

    void ConfigManager::clean( void ) noexcept
    {
        _config->clean();
    }

    void ConfigManager::dump( void ) noexcept
    {
        _config->dump();
    }

    bool ConfigManager::parseSwcConfig( const String& strConfig ) noexcept
    {
        return _config->parseFrom( strConfig );
    }
} // namespace swctool
} // namespace ara
