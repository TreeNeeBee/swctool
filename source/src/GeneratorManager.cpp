#include "GeneratorManager.hpp"
#include "ConfigManager.hpp"
#include "ModuleGenerator.hpp"
#include "CodeGenerator.hpp"
#include "BuildGenerator.hpp"

namespace ara 
{
namespace swctool 
{
    GeneratorManager::GeneratorManager() noexcept
        : _moduleGenerator( ::std::make_shared< ModuleGenerator >( ConfigManager::instance().config()->moduleConfig() ) )
        , _codeGenerator( ::std::make_shared< CodeGenerator >( ConfigManager::instance().config() ) )
        , _buildGenerator( ::std::make_shared< BuildGenerator >( ConfigManager::instance().config()->moduleConfig() ) )
    {
        ;
    }

    GeneratorManager::~GeneratorManager()
    {
        _moduleGenerator->clean();
        _codeGenerator->clean();
        _buildGenerator->clean();

        _moduleGenerator.reset();
        _codeGenerator.reset();
        _buildGenerator.reset();
    }

    bool GeneratorManager::generate( const String& type, bool bForce ) noexcept
    {
        UNUSED( type );
        return ( _moduleGenerator->create( bForce ) && _codeGenerator->create( bForce ) && _buildGenerator->create( bForce ) );
    }

    bool GeneratorManager::remove( const String& proj ) noexcept
    {
        UNUSED( proj );

        return true;
    }
    
    bool GeneratorManager::update( void ) noexcept
    {
        return true;
    }
} // namespace swctool
} // namespace ara
