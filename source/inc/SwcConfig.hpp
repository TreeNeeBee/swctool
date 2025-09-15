#ifndef ARA_SWC_CONFIG_H_
#define ARA_SWC_CONFIG_H_

#include <nlohmann/json.hpp>
#include "Typedef.hpp"

namespace ara
{
namespace swctool
{
    using VariantType = Variant< bool, int64_t, uint64_t, double >;

    class IConfig
    {
    public:
        virtual void        clean( void )                       = 0;
        virtual void        restore( void )                     = 0;
        virtual bool        parseFrom( const nlohmann::json& )  = 0;
        virtual bool        parseFrom( const String& )          = 0;
        virtual void        syncTo( nlohmann::json& )           = 0;
        virtual void        dump( uint8_t indentation = 0 )     = 0;
        virtual bool        valid( void )                       = 0;
    };

    class ModuleConfig;
    class CommentConfig;
    class StateConfig;
    class SignalConfig;
    class SwcConfig : public IConfig
    {
    public:
        inline SharedHandle< ModuleConfig >        moduleConfig() const noexcept       { return _moduleConfig; }
        inline SharedHandle< CommentConfig >       commentConfig() const noexcept      { return _commentConfig; }
        inline SharedHandle< SignalConfig >        signalConfig()const noexcept        { return _signalConfig; }
        inline SharedHandle< StateConfig >         stateConfig() const noexcept        { return _stateConfig; }
        
        SwcConfig();
        virtual ~SwcConfig();

        void        clean( void ) override;
        void        restore( void ) override;
        bool        parseFrom( const nlohmann::json& ) override;
        bool        parseFrom( const String& ) override;
        void        syncTo( nlohmann::json& ) override;
        void        syncTo( String& );
        void        dump( uint8_t indent = 0 ) override;
        bool        valid( void ) override;
    
    protected:
        SwcConfig ( const SwcConfig& ) = delete;
        SwcConfig& operator= ( const SwcConfig& ) = delete;

    private:
        SharedHandle< ModuleConfig >   _moduleConfig;
        SharedHandle< CommentConfig >  _commentConfig;
        SharedHandle< SignalConfig >   _signalConfig;
        SharedHandle< StateConfig >    _stateConfig;
    };

    class ModuleConfig final : public IConfig
    {
    public:
        void        clean( void ) override;
        void        restore( void ) override;
        bool        parseFrom( const nlohmann::json& ) override;
        bool        parseFrom( const String& ) override;
        void        syncTo( nlohmann::json& ) override;
        void        dump( uint8_t indent = 0 ) override;
        bool        valid( void ) override;

        ModuleConfig();
        ~ModuleConfig();

    protected:
        ModuleConfig ( const ModuleConfig& ) = delete;
        ModuleConfig& operator= ( const ModuleConfig& ) = delete;

    public:
        friend class SwcConfig;
        bool            _hasUtil;
        bool            _signalFormat;
        bool            _mock;
        uint32_t        _interval;
        String          _swcName;
        String          _outputFolder;
        String          _cTime;
        String          _mTime;
    };

    class CommentConfig final : public IConfig
    {
    public:
        void        clean( void ) override;
        void        restore( void ) override;
        bool        parseFrom( const nlohmann::json& ) override;
        bool        parseFrom( const String& ) override;
        void        syncTo( nlohmann::json& ) override;
        void        dump( uint8_t indent = 0 ) override;
        bool        valid( void ) override;

        CommentConfig();
        ~CommentConfig();

    protected:
        CommentConfig ( const CommentConfig& ) = delete;
        CommentConfig& operator= ( const CommentConfig& ) = delete;

    public:
        friend class SwcConfig;
        String       _author;
        String       _email;
        String       _platform;
        String       _hardware;
        String       _project;
    };

    class SignalConfig final : public IConfig
    {
    public:
        enum eSignalType : uint8_t {
            ST_None     = 0,
            ST_SIM,
            ST_RTE,
            ST_COM,
            ST_Internal
        };

        enum eValueType : uint8_t {
            SVT_None    = 0,
            SVT_INT8,
            SVT_UINT8,
            SVT_INT16,
            SVT_UINT16,
            SVT_INT32,
            SVT_UINT32,
            SVT_INT64,
            SVT_UINT64,
            SVT_BOOL,
            SVT_FLOAT,
            SVT_FLOAT64
        };

        struct tagSignalItem {
            bool                    isSend;
            VariantType             initValue;
            String                  signalName;
            float                   factor;
            int32_t                 offset;
            VariantType             minValue;
            VariantType             maxValue;
            eSignalType             signalType;
            eValueType              rawValueType;
            eValueType              physicalValueType;
            Vector< String >        signalInterface;

            bool    parseFrom( const nlohmann::json& );
            void    clean( void );
            void    dump( uint8_t indent = 0 );
        };

    public:
        void        clean( void ) override;
        void        restore( void ) override;
        bool        parseFrom( const nlohmann::json& ) override;
        bool        parseFrom( const String& ) override;
        void        syncTo( nlohmann::json& ) override;
        void        dump( uint8_t indent = 0 ) override;
        bool        valid( void ) override;

        VariantType getPhysicalValue( const String&, const nlohmann::json& );
        eValueType  getPhysicalValueType( const String& );

        Map< String, tagSignalItem >&    signalMap() { return _signalMap; }

        SignalConfig();
        ~SignalConfig();

        static String   valueTo2String( eValueType, const VariantType& );
        static String   valueType2String( const eValueType& valueType );      

    protected:
        SignalConfig ( const SignalConfig& ) = delete;
        SignalConfig& operator= ( const SignalConfig& ) = delete;

    private:
        static inline eSignalType       formatSignalType( const String& );
        static inline eValueType        formatRawValueType( const String& );

    public:
        friend class SwcConfig;
        Map< String, tagSignalItem >  _signalMap;
    };

    class StateConfig final : public IConfig
    {
    public:
        typedef List< Pair< String, VariantType > > _SignalValueList;

        enum eStateActionType : uint8_t {
            SAT_None            = 0,
            SAT_Set,
            SAT_Trigger,
        };

        enum eStateConditionType : uint8_t {
            SCT_None            = 0,
            SCT_And,
            SCT_OR,
        };

        enum eStateConditionOperateType : uint8_t {
            SOT_None            = 0,
            SOT_GreaterThan,
            SOT_GreaterThanOrEqual,
            SOT_LessThan,
            SOT_LessThanOrEqual,
            SOT_Equal,
            SOT_NotEqual,
            SOT_Update,
            SOT_IN,
            SOT_NonIN,
        };

        struct tagStateActionItem {
            eStateActionType        type;
            //union {   // TODO : fixme
            struct {
                struct {
                    bool        isForce;
                    String      stateName;
                } trigger;
                _SignalValueList    setList;
            } action;
        };

        struct tagStateAction {
            List< tagStateActionItem >      actionList;

            bool    parseFrom( const nlohmann::json&, StateConfig&, const String& );
            void    clean( void );
            void    dump( uint8_t indent = 0 );
        };

        struct tagStateConditionItem {
            eStateConditionOperateType      op;
            String                          signalName;
            Vector< VariantType >           valueList;
            bool    parseFrom( const nlohmann::json&, StateConfig& );
            void    clean( void );
            void    dump( uint8_t indent = 0 );
        };

        struct tagStateCondition {
            eStateConditionType             type;
            List< tagStateConditionItem >   conditions;
            List< tagStateCondition >       children;
            bool    innerparseFrom( const nlohmann::json&, tagStateCondition& condition, StateConfig& );
            bool    parseFrom( const nlohmann::json&, StateConfig& state );
            void    clean( void );
            void    dump( uint8_t indent = 0 );
        };

        struct tagStateMonitorItem {
            tagStateCondition   condition;
            tagStateAction      action;
        };

        struct tagStateMonitor {
            List< tagStateMonitorItem >  monitorList;

            bool    parseFrom( const nlohmann::json&, StateConfig&, const String& );
            void    clean( void );
            void    dump( uint8_t indent = 0 );
        };

        struct tagState {
            bool                asDefault;
            String              stateName;
            uint32_t            interval;
            tagStateAction      entry;
            tagStateAction      exit;
            tagStateMonitor     monitor;
            bool    parseFrom( const nlohmann::json&, StateConfig& );
            void    clean( void );
            void    dump( uint8_t indent = 0 );
        };
        typedef Map< String, tagStateActionItem >  _TransferList;

    public:
        void        clean( void ) override;
        void        restore( void ) override;
        bool        parseFrom( const nlohmann::json& ) override;
        bool        parseFrom( const String& ) override;
        void        syncTo( nlohmann::json& ) override;
        void        dump( uint8_t indent = 0 ) override;
        bool        valid( void ) override;

        StateConfig( const SharedHandle< SignalConfig > );
        ~StateConfig();

    protected:
        StateConfig ( const StateConfig& ) = delete;
        StateConfig& operator= ( const StateConfig& ) = delete;

    public:
        friend class SwcConfig;
        SharedHandle< SignalConfig >    _signalConfig;
        List< tagState >                _stateList;
        _TransferList                   _transferList;
    };
} // namespace swctool
} // namespace ara
#endif
