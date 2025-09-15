#ifndef ARA_SWC_BUILDGENERATOR_H_
#define ARA_SWC_BUILDGENERATOR_H_

#include "Typedef.hpp"

namespace ara 
{
namespace swctool 
{
    class ModuleConfig;
    class BuildGenerator
    {
    public:
        bool                create( bool bForce = false );
        bool                update( bool bCreate = false );
        void                clean( void );
        void                remove( void );
        void                backup( void );
        void                repair( void );
        bool                valid( void );

        explicit BuildGenerator( const SharedHandle< ModuleConfig > );
        virtual ~BuildGenerator();

    protected:
        BuildGenerator ( const BuildGenerator& ) = delete;
        BuildGenerator& operator= ( const BuildGenerator& ) = delete;

    private:

    private:
        friend class GeneratorManager;

        SharedHandle< ModuleConfig >    _moduleConfig;
    };
} // namespace swctool
} // namespace ara

#endif
