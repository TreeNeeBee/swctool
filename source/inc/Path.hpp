#ifndef ARA_SWC_PATH_HPP_
#define ARA_SWC_PATH_HPP_

#include <limits.h>
#include <regex>
#include <string>
#include <cstdlib>
#include <unistd.h>
#include "Typedef.hpp"

namespace ara
{
namespace swctool
{
    class Path final
    {
    public:
        static String getApplicationFolder( bool bWithSlash = false ) noexcept
        {
#if defined( __linux__ )
            char buffer [PATH_MAX ];
            if ( getcwd( buffer, sizeof( buffer ) ) != nullptr ) {
                return ( bWithSlash ? append( buffer ) : "" ) ;
            } else {
                return "";
            }
#else
            return "";
#endif
        }

        static String getBaseName( const String& strPath ) noexcept
        {
            if ( !valid( strPath ) )   return strPath;

            return strPath.substr( strPath.find_last_of( "/\\" ) + 1 );
        }

        static String getFolder( const String& strPath ) noexcept
        {
            if ( !valid( strPath ) )   return "";

#ifdef _WIN32 // Windows
            return strPath.substr( 0, strPath.rfind( '\\' ) );
#else
            return strPath.substr( 0, strPath.rfind( '/' ) );
#endif
        }

        static String append( const String& strBase, const String& extra = "" ) noexcept
        {
            String strPath{ strBase.data() };
#ifdef _WIN32 // Windows
            strPath.append( "\\" );
#else
            strPath.append( "/" );
#endif
            strPath.append( extra.data() );

            return strPath;
        }

        static bool valid( const String& strPath ) noexcept
        {
            ::std::regex regPath( "^[\\/]([\\w\\.\\/]+)$" );

            return ::std::regex_match( strPath.data(), regPath );
        }

        static bool isHeader( const String& strPath ) noexcept
        {
            ::std::regex regPath( "([\\w\\.\\/]+)h$" );

            return ::std::regex_match( strPath.data(), regPath );
        }

        static bool isSource( const String& strPath ) noexcept
        {
            ::std::regex regPath( "([\\w\\.\\/]+)c$" );

            return ::std::regex_match( strPath.data(), regPath );
        }

        ~Path() = default;

    protected:
        Path() = delete;

    private:
    };
} // namespace core
} // namespace ara
#endif