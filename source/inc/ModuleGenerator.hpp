#ifndef ARA_SWC_MODULEGENERATOR_H_
#define ARA_SWC_MODULEGENERATOR_H_

#include "Typedef.hpp"

namespace ara 
{
namespace swctool 
{
    class ModuleConfig;
    class GeneratorManager;
    class ModuleGenerator
    {
    public:
        bool                create( bool bForce = false );
        bool                update( bool bCreate = false );
        void                clean( void );
        void                remove( void );
        void                backup( void );
        void                repair( void );
        bool                valid( void );

        String              getModuleFolder( bool bWithSlash = false ) noexcept;

        explicit ModuleGenerator( const SharedHandle< ModuleConfig > );
        virtual ~ModuleGenerator();

    protected:
        ModuleGenerator ( const ModuleGenerator& ) = delete;
        ModuleGenerator& operator= ( const ModuleGenerator& ) = delete;

    private:
        bool                innerGenerateStruct( const String&, bool replace = false );
        bool                innerGenerateDoc( const String&, bool replace = false );
        bool                innerGenerateSource( const String&, bool replace = false );
        bool                innerGenerateUtil( const String&, bool replace = false );
        bool                innerGenerateTest( const String&, bool replace = false );

    private:
        friend class GeneratorManager;

        SharedHandle< ModuleConfig >    _moduleConfig;
    };
} // namespace swctool
} // namespace ara

#endif
