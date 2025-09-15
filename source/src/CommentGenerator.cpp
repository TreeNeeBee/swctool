#include <iostream>
#include "Path.hpp"
#include "System.hpp"
#include "Util.hpp"
#include "SwcConfig.hpp"
#include "CodeUtil.hpp"
#include "CodeTemplate.hpp"
#include "CodeGenerator.hpp"
#include "GeneratorMacroDefine.hpp"

namespace ara 
{
namespace swctool 
{
    CommentGenerator::CommentGenerator( const String& swcName, SharedHandle< CommentConfig > config )
        : _swcName( swcName )
        , _commentConfig( config )
    {
        ;
    }

    CommentGenerator::~CommentGenerator()
    {
        _commentConfig.reset();
    }

    void CommentGenerator::replace( String& str )
    {
        Util::replace( str, DEF_REPLACE_COMMENT( author ), _commentConfig->_author );
        Util::replace( str, DEF_REPLACE_COMMENT( email ), _commentConfig->_email );
        Util::replace( str, DEF_REPLACE_COMMENT( hardware ), _commentConfig->_hardware );
        Util::replace( str, DEF_REPLACE_COMMENT( platform ), _commentConfig->_platform );
        Util::replace( str, DEF_REPLACE_COMMENT( project ), _commentConfig->_project );
    }

    String CommentGenerator::generate( uint8_t type )
    {
        UNUSED( type );

        return "";
    }
} // namespace swctool
} // namespace ara
