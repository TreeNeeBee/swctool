#ifndef ARA_SWCTOOL_SYSTEM_H_
#define ARA_SWCTOOL_SYSTEM_H_

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <boost/filesystem.hpp>

#include "Path.hpp"

#if defined(_WIN32) || defined(_WIN64)
    // Windows
    #include <Windows.h>
#endif

namespace ara
{
namespace swctool
{
    class System final
    {
    public:
        static bool createDirectory( const String& strPath, ::boost::system::error_code& ec ) noexcept
        {
            if ( !Path::valid( strPath ) )   return false;

            struct stat info;
            if ( stat( strPath.data(), &info ) != 0 ) {
                // try to create directory
                return ::boost::filesystem::create_directories( strPath.data(), ec );
            } else if ( ( info.st_mode & S_IFMT ) == S_IFDIR ) {
                // already exit as folder
                return true;
            } else {
                // exist but not a directory, cannot do anything
                return false;
            }
        }

        static bool removeDirectory( const String& strPath, ::boost::system::error_code& ec ) noexcept
        {
            if ( !Path::valid( strPath ) || !isDirectory( strPath ) )   return false;

            return ::boost::filesystem::remove_all( strPath, ec );
        }

        static bool createFile( const String& strPath ) noexcept
        {
            if ( !Path::valid( strPath ) )   return false;

            struct stat info;
            if ( stat( strPath.data(), &info ) != 0 ) {
                // try to create file
                try {
                    std::ofstream { strPath.data() };

                    return true;
                } catch ( ... ) {
                    return false;
                }
            } else if ( ( info.st_mode & S_IFMT ) == S_IFREG ) {
                // already exit as file
                return true;
            } else {
                // exist but not a file, cannot do anything
                return false;
            }
        }

        static bool removeFile( const String& strPath, ::boost::system::error_code& ec ) noexcept
        {
            if ( !Path::valid( strPath ) || !isFile( strPath ) )   return false;

            return ::boost::filesystem::remove( strPath, ec );
        }

        static bool remove( const String& strPath, ::boost::system::error_code& ec ) noexcept
        {
            if ( !Path::valid( strPath ) || !exist( strPath ) )     return true;

            if ( isDirectory( strPath ) )   return removeDirectory( strPath, ec );

            if ( isFile( strPath ) )    return removeFile( strPath, ec );

            return true;
        }

        static bool copy( const String& strPath, const String& strNewPath, ::boost::system::error_code& ec ) noexcept
        {
            if ( !Path::valid( strPath ) || !exist( strPath ) || ( strPath == strNewPath ) )     return false;

            namespace fs = ::boost::filesystem;
            fs::copy( strPath, strNewPath, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec );

            return true;
        }

        static bool rename( const String& strPath, const String& strNewPath, ::boost::system::error_code& ec ) noexcept
        {
            if ( !Path::valid( strPath ) || !exist( strPath ) )     return false;

            if ( strPath == strNewPath ) return true;

            ::boost::filesystem::rename( strPath, strNewPath, ec );

            return true;
        }

        static bool isDirectory( const String& strPath ) noexcept
        {
            struct stat info;

            return ( stat( strPath.data(), &info ) == 0 ) && ( ( info.st_mode & S_IFMT ) == S_IFDIR );
        }

        static bool isFile( const String& strPath ) noexcept
        {
            struct stat info;

            return ( stat( strPath.data(), &info ) == 0 ) && ( ( info.st_mode & S_IFMT ) == S_IFREG );
        }

        static bool exist( const String& strPath ) noexcept
        {
            struct stat info;

            return ( stat( strPath.data(), &info ) == 0 );
        }

        static String readFrom( const String& filePath ) noexcept
        {
            if ( !isFile( filePath ) )  return "";

            std::ifstream file( filePath );
            if ( !file.is_open() ) {
                // std::cerr << "Failed to open the file." << std::endl;
                return "";
            }
            std::stringstream buffer;
            buffer << file.rdbuf();
            file.close();

            return buffer.str();
        }

        static void writeTo( const String& str, const String& filePath, bool replace = false ) noexcept
        {
            if ( exist( filePath ) && !replace ) {
                std::cerr << filePath << " is exist and cannot be replace!!" << std::endl;
                return;
            }

            std::ofstream file( filePath, std::ios::trunc );
            if ( !file ) {
                std::cerr << "Failed to open the file: " << filePath << std::endl;
                return;
            }

            file << str;
            file.close();

            ::std::cout << "writeTo " << filePath << ::std::endl;
        }

        static std::string getCurrentDateTime( const std::string& format = R"(%Y_%m_%d_%H_%M_%S)" ) noexcept
        {
            auto now = std::chrono::system_clock::now();
            std::time_t time = std::chrono::system_clock::to_time_t(now);

            std::tm* local_time = std::localtime(&time);

            std::stringstream ss;
            ss << std::put_time( local_time, format.data() );

            // Return the formatted string
            return ss.str();
        }

        #define DEF_SWCTOOL_INNER_VERSION_MAGIC    101      // 0.1.1
        static std::string getCurrentVersion( void ) noexcept
        {
            // DEF_SWCTOOL_INNER_VERSION_MAGIC % 100 is the sub-minor version
            // DEF_SWCTOOL_INNER_VERSION_MAGIC / 100 % 1000 is the minor version
            // DEF_SWCTOOL_INNER_VERSION_MAGIC / 100000 is the major version

            std::stringstream ss;
            ss << DEF_SWCTOOL_INNER_VERSION_MAGIC / 100000
                << "."
                << DEF_SWCTOOL_INNER_VERSION_MAGIC / 100 % 1000
                << "."
                << DEF_SWCTOOL_INNER_VERSION_MAGIC % 100;

            return ss.str();
        }

        static std::string getSystemVersion( void ) noexcept
        {
            std::stringstream ss;
        #if defined(_WIN32) || defined(_WIN64)
            // Windows
            OSVERSIONINFO osvi;
            ZeroMemory(&osvi, sizeof(OSVERSIONINFO));
            osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

            if (GetVersionEx(&osvi)) {
                ss << osvi.dwMajorVersion << "." << osvi.dwMinorVersion;
            } else {
                ss << "Unknow windows version.";
            }
        #elif defined(__linux__)
            // Linux
            std::ifstream versionFile( "/proc/version" );
            if ( versionFile.is_open() ) {
                std::string line;
                std::getline(versionFile, line);
                ss << line;
                versionFile.close();
            } else {
                ss << "Unknow linux version." << std::endl;
            }
        #elif defined(__APPLE__) && defined(__MACH__)
            // macOS
            FILE* pipe = popen( "sw_vers -productVersion", "r" );
            if ( pipe ) {
                char buffer[128];
                if ( fgets(buffer, sizeof( buffer ), pipe ) != nullptr) {
                    ss << buffer;
                }
                pclose(pipe);
            } else {
                ss << "Unknow macos version." << std::endl;
            }
        #else
            // Unknown system
            ss << "Unknow system version." << std::endl;
        #endif

            return ss.str();
        }

        ~System() = default;

    protected:
        System() = delete;
    };
} // namespace swctool
} // namespace ara
#endif
