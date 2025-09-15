#ifndef ARA_SWCTOOL_UTIL_H_
#define ARA_SWCTOOL_UTIL_H_

#include <string>
#include <regex>
#include <cctype>
#include <algorithm>
#include <vector>
#include <limits.h>
#ifdef __linux__
#include <unistd.h>
#endif

namespace ara
{
namespace swctool
{
    class Util final
    {
    public:
        static ::std::string transformToLowercase( const ::std::string& s )
        {
            ::std::string str( s );
            ::std::transform( str.begin(), str.end(), str.begin(), []( unsigned char c ){ return std::tolower( c ); } );

            return str;
        }

        static ::std::string transformToUppercase( const ::std::string& s )
        {
            ::std::string str( s );
            ::std::transform( str.begin(), str.end(), str.begin(), []( unsigned char c ){ return std::toupper( c ); } );

            return str;
        }

        static ::std::string replace( const ::std::string& s, const ::std::string& oldStr, const ::std::string& newStr )
        {
            ::std::string str( s );
            size_t startPos = 0;
            while ( ( startPos = str.find( oldStr, startPos ) ) != ::std::string::npos ) {
                str.replace( startPos, oldStr.length(), newStr );
                startPos += newStr.length();
            }

            return str;
        }

        static void replace( ::std::string& str, const ::std::string& oldStr, const ::std::string& newStr )
        {
            size_t startPos = 0;
            while ( ( startPos = str.find( oldStr, startPos ) ) != ::std::string::npos ) {
                str.replace( startPos, oldStr.length(), newStr );
                startPos += newStr.length();
            }
        }

        static ::std::string replaceWithRegex( const ::std::string& input, const ::std::string& pattern, const ::std::string& replacement )
        {
            ::std::regex regexPattern( pattern );

            return ::std::regex_replace( input, regexPattern, replacement );
        }

        static ::std::string replaceWithMark( const ::std::string& input, const ::std::string& startMark, const ::std::string& endMark, const ::std::string& replacement, bool withNewLine = true )
        {
            ::std::string str( input );
            size_t startPos = str.find(startMark);

            if ( startPos != ::std::string::npos ) {
                size_t endPos = str.find( endMark, startPos + startMark.length() );
                if ( endPos != ::std::string::npos ) {
                    ::std::string strReplace( replacement );
                    if ( withNewLine ) {
                        strReplace = getNewLine() + replacement + getNewLine();
                    }
                    str.replace( startPos + startMark.length(), endPos - startPos - startMark.length(), strReplace );

                    return str;
                }
            }

            return "";
        }

        static std::vector<std::string> splitString( const std::string& input, char delimiter ) 
        {
            std::vector<std::string> tokens;
            std::stringstream ss( input );
            std::string token;
            while ( std::getline( ss, token, delimiter ) ) {
                tokens.push_back( token );
            }
            return tokens;
        }

        static ::std::string getNewLine()
        {
#ifdef _WIN32 // Windows
            return "\r\n";
#else
            return "\n";
#endif
        }
    
        ~Util() = default;

    protected:
        Util() = delete;
    };
} // namespace swctool
} // namespace ara
#endif
