#ifndef ARA_SWC_CONFIGMANAGER_H_
#define ARA_SWC_CONFIGMANAGER_H_

#include "SwcConfig.hpp"

namespace ara 
{
namespace swctool 
{
    class ConfigManager final
    {
    public:
    private:
    public:
        static ConfigManager& instance() noexcept
        {
            static ConfigManager instance;

            return instance;
        }

        bool            load( const String& strConfigFile ) noexcept;
        void            sync( const String& strConfigFile ) noexcept;
        void            clean( void ) noexcept;
        void            dump( void ) noexcept;

        //void            registerConfigParser( ::std::unique_ptr<IConfigParser> parser );

        const inline SharedHandle< SwcConfig >     config() const { return _config; }

    private:
        ConfigManager() noexcept;
        ~ConfigManager();
        ConfigManager ( const ConfigManager& ) = delete;
        ConfigManager& operator= ( const ConfigManager& ) = delete;

        bool parseSwcConfig( const String& strConfig ) noexcept;
    
    private:
        SharedHandle< SwcConfig >   _config;
    };
} // namespace swctool
} // namespace ara

#endif
