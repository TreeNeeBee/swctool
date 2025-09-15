#ifndef ARA_SWC_CODEGENERATOR_H_
#define ARA_SWC_CODEGENERATOR_H_

#include "Typedef.hpp"

namespace ara 
{
namespace swctool 
{
    class SwcConfig;
    class GeneratorManager;
    class CommentGenerator;
    class SignalGenerator;
    class StateGenerator;
    class MockGenerator;
    class CodeGenerator
    {
    public:
        using CodeMap       = UnorderedMap< String, Pair< String, String > >;
        using ReplaceMap    = UnorderedMap< String, String >;
        using GenerateMap   = UnorderedMapPair< Pair< String, String >, std::function< String() > >;      

    public:
        bool        create( bool bForce = false );
        bool        update( bool bCreate = false );
        void        clean( void );
        void        remove( void );
        void        backup( void );
        void        repair( void );
        bool        valid( void );
        bool        load( void );

        void        registerUtilCodeMap( const String&, const String&, const String& );
        void        registerSwcCodeMap( const String&, const String&, const String& );
        void        registerReplaceMap( const String&, const String& );
        void        registerGenerateMap( const String&, const String&, std::function< String() >& );

        explicit CodeGenerator( const SharedHandle< SwcConfig > );
        virtual ~CodeGenerator();

    protected:
        CodeGenerator ( const CodeGenerator& ) = delete;
        CodeGenerator& operator= ( const CodeGenerator& ) = delete;

    private:
        bool        innerInitReplaceMap( void );
        bool        innerInitGenerateMap( void );
        bool        innerLoadUtil( void );
        bool        innerLoadSwcFromTemplate( void );
        bool        innerLoadSwcFromPath( const String& );       
        bool        innerGenerateDoc( const String&, bool replace = false );
        bool        innerGenerateSource( const String&, bool replace = false );
        bool        innerGenerateSourceImp( String& );
        bool        innerGenerateUtil( const String&, bool replace = false );
        bool        innerGenerateTest( const String&, bool replace = false );

    private:
        friend class GeneratorManager;

        String                              _swcName;
        SharedHandle< SwcConfig >           _swcConfig;
        CodeMap                             _utilCodeMap;
        CodeMap                             _swcCodeMap;
        ReplaceMap                          _replaceMap;
        GenerateMap                         _generateMap;

        SharedHandle< CommentGenerator >    _commentGenerator;
        SharedHandle< SignalGenerator >     _signalGenerator;
        SharedHandle< StateGenerator >      _stateGenerator;
        SharedHandle< MockGenerator >       _mockGenerator;
    };

    class CommentConfig;
    class CommentGenerator final
    {
    public:
        void        replace( String& );
        String      generate( uint8_t type = 0 );

    //protected:
        explicit CommentGenerator( const String&, const SharedHandle< CommentConfig > );
        virtual ~CommentGenerator();

        CommentGenerator ( const CommentGenerator& ) = delete;
        CommentGenerator& operator= ( const CommentGenerator& ) = delete;

    private:
        friend class CodeGenerator;

        String                          _swcName;
        SharedHandle< CommentConfig >   _commentConfig;
    };

    class SignalConfig;
    class SignalGenerator
    {
    public:
        enum SignalGenerateType : uint8_t {
            SGT_NONE = 0,
            SGT_SignalValueDef,
            SGT_SignalInterface,
            SGT_SignalInterfaceImp,
            SGT_BuildMacro,
            SGT_SignalMock,
            SGT_SignalMockImp,
            SGT_RteInternalInterface,
            SGT_RteInternalInterfaceImp
        };

    public:
        void        replace( String& );
        String      generate( uint8_t type = 0 );

    //protected:
        explicit SignalGenerator( const String&, const SharedHandle< SignalConfig > );
        virtual ~SignalGenerator();

        SignalGenerator ( const SignalGenerator& ) = delete;
        SignalGenerator& operator= ( const SignalGenerator& ) = delete;

    private:
        String innerGenerateSignalValueDef( bool withNewLine = true );
        String innerGenerateSignalInterface( bool withNewLine = true );
        String innerGenerateSignalInterfaceImp( bool withNewLine = true );
        String innerGenerateBuildMacro( bool withNewLine = true );
        String innerGenerateRteInternalInterface( bool withNewLine = true );
        String innerGenerateRteInternalInterfaceImp( bool withNewLine = true );
        String innerGenerateRteMock( bool withNewLine = true );

    private:
        friend class CodeGenerator;
        
        String                          _swcName;
        SharedHandle< SignalConfig >    _signalConfig;
    };

    class StateConfig;
    class StateGenerator
    {
    public:
        enum StateGenerateType : uint8_t {
            SGT_NONE = 0,
            SGT_FsmStateValueDef,
            SGT_FsmStateInterface,
            SGT_FsmStateInterfaceImp,
            SGT_FsmContext
        };

    public:
        void        replace( String& );
        String      generate( uint8_t type = 0 );

    //protected:
        explicit StateGenerator( const String&, const SharedHandle< SignalConfig >, const SharedHandle< StateConfig > );
        virtual ~StateGenerator();

        StateGenerator ( const StateGenerator& ) = delete;
        StateGenerator& operator= ( const StateGenerator& ) = delete;
 
    private:
        String innerGenerateFsmStateValueDef( bool withNewLine = true );
        String innerGenerateFsmStateInterface( bool withNewLine = true );
        String innerGenerateFsmStateInterfaceImp( bool withNewLine = true );
        String innerGenerateFsmStateInterfaceImpPrepare( const StateConfig::tagStateAction&, bool withNewLine = true );
        String innerGenerateFsmStateInterfaceImpRoutine( const StateConfig::tagStateMonitor&, bool withNewLine = true );
        String innerGenerateFsmStateInterfaceImpExit( const StateConfig::tagStateAction&, bool withNewLine = true );
        String innerGenerateFsmStateInterfaceImpTranstions( bool withNewLine = true );
        String innerGenerateFsmContext( bool withNewLine = true );
        String innerGenerateFsmContextStates( bool withNewLine = true );
        String innerGenerateFsmContextTransitions( bool withNewLine = true );
        String innerGenerateFsmStateAction( const StateConfig::tagStateAction&, uint8_t indent = 0, bool withNewLine = true );
        String innerGenerateFsmStateCondition( const StateConfig::tagStateCondition&, uint8_t indent = 0, bool withNewLine = true );

    private:
        friend class CodeGenerator;

        String                          _swcName;
        SharedHandle< SignalConfig >    _signalConfig;
        SharedHandle< StateConfig >     _stateConfig;
    };

    class MockGenerator
    {
    public:
        enum MockGenerateType : uint8_t {
            MGT_NONE = 0,
            MGT_SignalMock,
            MGT_SignalMockImp,
            MGT_MainMock,
        };

    public:
        void        replace( String& );
        String      generate( uint8_t type = 0 );

    //protected:
        explicit MockGenerator( const String&, const SharedHandle< SignalConfig > );
        virtual ~MockGenerator();

        MockGenerator ( const MockGenerator& ) = delete;
        MockGenerator& operator= ( const MockGenerator& ) = delete;
 
    private:
        String innerGenerateSignalMock( bool withNewLine = true );
        String innerGenerateSignalMockImp( bool withNewLine = true );
        String innerGenerateMainMock( bool withNewLine = true );

    private:
        friend class CodeGenerator;

        String                          _swcName;
        SharedHandle< SignalConfig >    _signalConfig;
    };
} // namespace swctool
} // namespace ara

#endif
