#ifndef ARA_SWC_GENERATORMANAGER_H_
#define ARA_SWC_GENERATORMANAGER_H_

#include "Typedef.hpp"

namespace ara 
{
namespace swctool 
{
    class ModuleGenerator;
    class CodeGenerator;
    class BuildGenerator;
    class GeneratorManager final
    {
    public:
    private:
    public:
        static GeneratorManager& instance() noexcept
        {
            static GeneratorManager instance;

            return instance;
        }

        bool        generate( const String&, bool bForce = false ) noexcept;
        bool        remove( const String& ) noexcept;
        bool        update( void ) noexcept;

        const inline SharedHandle< ModuleGenerator >    moduleGenerator() const { return _moduleGenerator; }
        const inline SharedHandle< CodeGenerator >      codeGenerator() const   { return _codeGenerator; }
        const inline SharedHandle< BuildGenerator >     buildGenerator() const  { return _buildGenerator; }

    private:
        GeneratorManager() noexcept;
        ~GeneratorManager();
        GeneratorManager ( const GeneratorManager& ) = delete;
        GeneratorManager& operator= ( const GeneratorManager& ) = delete;

    private:
        SharedHandle< ModuleGenerator >     _moduleGenerator;
        SharedHandle< CodeGenerator >       _codeGenerator;
        SharedHandle< BuildGenerator >      _buildGenerator;
    };
} // namespace swctool
} // namespace ara

#endif
