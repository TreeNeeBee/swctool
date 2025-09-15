#ifndef ARA_SWCTOOL_TYPEDEF_H_
#define ARA_SWCTOOL_TYPEDEF_H_

#include <string>
#include <cstdint>
#include <memory>
#include <array>
#include <vector>
#include <list>
#include <utility>
#include <map>
#include <unordered_map>
#include <chrono>
#include <functional> 
#include <boost/variant.hpp>

namespace ara
{
namespace swctool
{
#ifndef UNUSED
    #define UNUSED(X)   ( void )( X )
#endif

#if GCC_VERSION > 40000
    #define DEF_SWCTOOL_DEBUG_FUNCTION              __attribute__((used, cold))
    #define DEF_SWCTOOL_DEBUG_VARIABLE              __attribute__((used, cold))
#else 
    #define DEF_SWCTOOL_DEBUG_FUNCTION
    #define DEF_SWCTOOL_DEBUG_VARIABLE
#endif

    #define DEF_SWCTOOL_IF_LIKELY( x )              __builtin_expect(!!(x), 1)
    #define DEF_SWCTOOL_IF_UNLIKELY( x )            __builtin_expect(!!(x), 0)

#ifndef DEF_SWCTOOL_NONE
    #define DEF_SWCTOOL_NONE                        UNUSED(0u)
#endif

#ifndef TRUE
    #define TEUR                                    ( 1u )
#endif

#ifndef FALSE
    #define FALSE                                   ( 0u )
#endif

    using Int8                  = ::std::int8_t;
    using UInt8                 = ::std::uint8_t;

    using Int16                 = ::std::int16_t;  
    using UInt16                = ::std::uint16_t;

    using Int32                 = ::std::int32_t;
    using UInt32                = ::std::uint32_t;
    using Int                   = Int32;

    using Int64                 = ::std::int64_t;
    using UInt64                = ::std::uint64_t;

    using Size                  = ::std::size_t;

    using Float                 = float;
    using Double                = double;

    using Bool                  = bool;

    using Char                  = char;
    using Byte                  = UInt8;
    //enum class Byte : std::uint8_t {};

    using String                = ::std::basic_string< Char, std::char_traits< Char > >;
    // using StringView            = ::boost::basic_string_view< Char, std::char_traits< Char > >;

    using SystemClock           = ::std::chrono::system_clock;
    using SteadyClock           = ::std::chrono::steady_clock;
    // using Exception             = ::std::exception;

    template < typename T, ::std::size_t N >
    using Array                 = ::std::array< T, N >;

    template < typename T >
    using Vector                = ::std::vector< T >;

    template < typename T >
    using List                  = ::std::list< T >;

    template < typename T1, typename T2 >
    using Pair                  = ::std::pair< T1, T2 >;

    template < typename K, typename V, typename Compare = std::less< K > >
    using Map                   = ::std::map< K, V, Compare >;

    template < typename K, typename V, typename Hash = std::hash< K >, typename KeyEqual = std::equal_to< K > >
    using UnorderedMap          = ::std::unordered_map< K, V, Hash, KeyEqual >;

    struct PairHash {
    template <class T1, class T2>
        std::size_t operator () ( const std::pair<T1, T2>& p ) const {
            auto hash1 = std::hash<T1>{}( p.first );
            auto hash2 = std::hash<T2>{}( p.second );
            return hash1 ^ hash2;
        }
    };

    struct PairEqual {
    template <class T1, class T2>
        bool operator () ( const std::pair< T1, T2 >& p1, const std::pair< T1, T2 >& p2 ) const {
            return ( p1.first == p2.first ) && ( p1.second == p2.second );
        }
    };

    template < typename K, typename V >
    using UnorderedMapPair      = ::std::unordered_map< K, V, PairHash, PairEqual >;

    // template < typename T >
    // using Span                  = ::boost::beast::span< T >;

    // template < typename T >
    // using Optional              = ::boost::optional< T >;

    template < typename... T >
    using Variant               = ::boost::variant< T... >;

    template <typename T>
    using UniqueHandle          = ::std::unique_ptr< T >;

    template <typename T>
    using SharedHandle          = ::std::shared_ptr< T >;
} // namespace swctool
} // namespace ara
#endif
