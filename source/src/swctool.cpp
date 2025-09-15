#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <CLI/CLI.hpp>
#include "ConfigManager.hpp"
#include "GeneratorManager.hpp"
#include "System.hpp"

namespace command
{
    using namespace ara::swctool;

    void show_version( int64_t )
    {
        ::std::cout << "swctool version " << System::getCurrentVersion()
                    << " ( " << System::getSystemVersion() << " )"
                    << ::std::endl;
    }

    void create( const std::string& config )
    {
        String strConfigFile = "default.json";
        if ( !config.empty() )  strConfigFile = config;

        ConfigManager::instance().sync( strConfigFile );
    }

    void generate( const std::string& config, const std::string& generate, bool bForce )
    {
        if ( !ConfigManager::instance().load( config ) ) {
            ::std::cerr << "Failed to load file " << config << std::endl;

            return;
        }
        ConfigManager::instance().dump();

        GeneratorManager::instance().generate( generate, bForce );
    }

    void remove( const std::string& proj )
    {
        UNUSED( proj );
    }
}

int main( int argc, char const *argv[] )
{
    CLI::App app{"swctool"};
    
    app.add_flag_function( "-v,--version", command::show_version, "Show version information" );  

    std::string cmdString1;
    std::string cmdString2;
    CLI::App* create_command = app.add_subcommand( "create", "Create a project config file use default" );
    create_command->add_option( "config file", cmdString1, "Config file name" )->required( false );
    create_command->callback( [&]() { command::create( cmdString1 ); } );

    CLI::App* generate_command = app.add_subcommand( "generate", "Generate a project from config file" );
    cmdString1.clear();
    bool bForce = false;
    generate_command->add_flag( "-f,--force", bForce, "Force operation" );
    generate_command->add_option( "config file", cmdString1, "Config file name" )->required( true );
    generate_command->add_option( "generate type", cmdString2, "Generate type" )->required( false );
    generate_command->callback( [&]() { command::generate( cmdString1, cmdString2, bForce ); } );

    CLI::App* remove_command = app.add_subcommand( "remove", "Remove a project by name" );
    cmdString1.clear();
    remove_command->add_option( "project", cmdString1, "Project name" )->required( true );
    remove_command->callback( [&]() { command::remove( cmdString1 ); } );

    if ( argc == 1 ) {
        std::cout << app.help();
    } else {
        CLI11_PARSE( app, argc, argv );
    }
    return 0;
}
