#ifndef CHKDPROFILES_H
#define CHKDPROFILES_H
#include <rarecpp/reflect.h>
#include <rarecpp/json.h>
#include <chkdraft/mapping/chkd_skin.h>
#include <cross_cut/logger.h>
#include <mapping_core/tree_group.h>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <unordered_set>

std::optional<std::string> getPreSavePath(); // Gets path holding assets to be written to the map file on save

std::optional<std::string> GetLoggerPath(); // Gets the path at which logs are stored

std::optional<std::string> GetBackupsPath(); // Gets the path at which backups are stored

std::optional<std::string> GetSettingsPath();

std::optional<std::string> GetToolPath(const std::string & toolName);

struct RemasteredSettings
{
    std::string starCraftPath = "";
    std::string cascPath = "";
    std::vector<std::string> dataFiles {};

    NOTE(defaultSkin, Json::Stringify)
    ChkdSkin defaultSkin = ChkdSkin::Classic;

    REFLECT(RemasteredSettings, starCraftPath, cascPath, dataFiles, defaultSkin)
};

struct ClassicSettings
{
    std::string starCraftPath = "";
    std::string starDatPath = "";
    std::string brooDatPath = "";
    std::string patchRtPath = "";
    std::vector<std::string> dataFiles {};

    NOTE(defaultSkin, Json::Stringify)
    ChkdSkin defaultSkin = ChkdSkin::Classic;

    REFLECT(ClassicSettings, starCraftPath, starDatPath, brooDatPath, patchRtPath, dataFiles, defaultSkin)
};

struct HistorySettings
{
    int maxMemoryUseMb = 500;
    int maxActions = 500;

    REFLECT(HistorySettings, maxMemoryUseMb, maxActions)
};

struct LoggerSettings
{
    NOTE(defaultLogLevel, Json::EnumInt)
    LogLevel defaultLogLevel = LogLevel::Info;

    REFLECT(LoggerSettings, defaultLogLevel)
};

enum class TriggerDetailLevel : std::int32_t
{
    Max = 0,
    SingleLine = 1,
    LinePerSection = 2
};

enum class TriggerCommentBehavior : std::int32_t
{
    MinimizeToComments = 0,
    HeadlineWithComments = 1,
    IgnoreComments = 2
};

enum class TriggerIdBehavior : std::int32_t
{
    HideIds = 0,
    PrefixWithIds = 1,
    OnlyShowIds = 2
};

enum class TriggerNameBehavior : std::int32_t
{
    UseDefault = 0,
    UseGameString = 1,
    PreferEditorString = 2
};

enum class SpecialCharacterStyle : std::int32_t
{
    Default = 0,
    Representative = 1,
    Hidden = 2,
    ChkdStyle = 3,
    EscStyle = 4
};

struct TriggerSettings
{
    struct DisplayOptions
    {
        std::uint32_t maxDisplayedStringLength = 0;
        bool showEmptyTriggers = true;
        bool showTriggerIndex = true;
        bool showPreservedIndicator = true;
        bool showDisabledIndicator = true;
        bool showTriggerOwners = false;
        bool showConditions = true;
        bool showActions = true;
        NOTE(detailLevel, Json::Stringify)
        TriggerDetailLevel detailLevel = TriggerDetailLevel::Max;

        REFLECT(DisplayOptions, maxDisplayedStringLength, showEmptyTriggers, showTriggerIndex, showPreservedIndicator, showDisabledIndicator,
            showTriggerOwners, showConditions, showActions, detailLevel)
    };

    struct CommentSettings
    {
        NOTE(commentBehavior, Json::Stringify)
        TriggerCommentBehavior commentBehavior = TriggerCommentBehavior::MinimizeToComments;
        bool singleLineComments = false;

        REFLECT(CommentSettings, commentBehavior, singleLineComments)
    };

    struct IdSettings
    {
        std::string idFormat = "[%d]";
        TriggerIdBehavior playerIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior unitIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior locationIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior switchIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior soundIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior stringIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior scriptIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior conditionTypeIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior actionTypeIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior numericComparisonIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior switchStateIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior comparisonIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior scoreTypeIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior resourceTypeIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior conditionTypeIndexIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior actionTypeIndexIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior secondaryActionTypeIndexIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior unitAmountIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior orderIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior cuwpIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior numericModifierIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior switchModifierIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior stateModifierIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior allianceStateModifierIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior memoryOffsetIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior memoryBitmaskIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior maskFlagIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior textFlagIds = TriggerIdBehavior::HideIds;
        TriggerIdBehavior flagIds = TriggerIdBehavior::HideIds;
        
        NOTE(playerIds, Json::Stringify)
        NOTE(unitIds, Json::Stringify)
        NOTE(locationIds, Json::Stringify)
        NOTE(switchIds, Json::Stringify)
        NOTE(soundIds, Json::Stringify)
        NOTE(stringIds, Json::Stringify)
        NOTE(scriptIds, Json::Stringify)
        NOTE(conditionTypeIds, Json::Stringify)
        NOTE(actionTypeIds, Json::Stringify)
        NOTE(numericComparisonIds, Json::Stringify)
        NOTE(switchStateIds, Json::Stringify)
        NOTE(comparisonIds, Json::Stringify)
        NOTE(scoreTypeIds, Json::Stringify)
        NOTE(resourceTypeIds, Json::Stringify)
        NOTE(conditionTypeIndexIds, Json::Stringify)
        NOTE(actionTypeIndexIds, Json::Stringify)
        NOTE(secondaryActionTypeIndexIds, Json::Stringify)
        NOTE(unitAmountIds, Json::Stringify)
        NOTE(orderIds, Json::Stringify)
        NOTE(cuwpIds, Json::Stringify)
        NOTE(numericModifierIds, Json::Stringify)
        NOTE(switchModifierIds, Json::Stringify)
        NOTE(stateModifierIds, Json::Stringify)
        NOTE(allianceStateModifierIds, Json::Stringify)
        NOTE(memoryOffsetIds, Json::Stringify)
        NOTE(memoryBitmaskIds, Json::Stringify)
        NOTE(maskFlagIds, Json::Stringify)
        NOTE(textFlagIds, Json::Stringify)
        NOTE(flagIds, Json::Stringify)

        REFLECT(IdSettings, idFormat, playerIds, unitIds, locationIds, switchIds, soundIds, stringIds, scriptIds, conditionTypeIds, actionTypeIds,
            numericComparisonIds, switchStateIds, comparisonIds, scoreTypeIds, resourceTypeIds, conditionTypeIndexIds, actionTypeIndexIds,
            secondaryActionTypeIndexIds, unitAmountIds, orderIds, cuwpIds, numericModifierIds, switchModifierIds, stateModifierIds, allianceStateModifierIds,
            memoryOffsetIds, memoryBitmaskIds, maskFlagIds, textFlagIds, flagIds)
    };

    struct NameSettings
    {
        TriggerNameBehavior forceNames = TriggerNameBehavior::UseGameString;
        TriggerNameBehavior unitNames = TriggerNameBehavior::UseGameString;
        TriggerNameBehavior locationNames = TriggerNameBehavior::UseGameString;
        TriggerNameBehavior switchNames = TriggerNameBehavior::UseGameString;
        bool fullPathSounds = true;
        bool hideSoundExtension = false;
        
        NOTE(forceNames, Json::Stringify)
        NOTE(unitNames, Json::Stringify)
        NOTE(locationNames, Json::Stringify)
        NOTE(switchNames, Json::Stringify)

        REFLECT(NameSettings, forceNames, unitNames, locationNames, switchNames, fullPathSounds, hideSoundExtension)
    };

    struct SpecialCharacterSettings
    {
        SpecialCharacterStyle defaultSpecialCharacters = SpecialCharacterStyle::Representative;
        SpecialCharacterStyle stringSpecialCharacters = SpecialCharacterStyle::Default;
        SpecialCharacterStyle forceSpecialCharacters = SpecialCharacterStyle::Default;
        SpecialCharacterStyle unitSpecialCharacters = SpecialCharacterStyle::Default;
        SpecialCharacterStyle locationSpecialCharacters = SpecialCharacterStyle::Default;
        SpecialCharacterStyle switchSpecialCharacters = SpecialCharacterStyle::Default;
        
        NOTE(defaultSpecialCharacters, Json::Stringify)
        NOTE(stringSpecialCharacters, Json::Stringify)
        NOTE(forceSpecialCharacters, Json::Stringify)
        NOTE(unitSpecialCharacters, Json::Stringify)
        NOTE(locationSpecialCharacters, Json::Stringify)
        NOTE(switchSpecialCharacters, Json::Stringify)

        REFLECT(SpecialCharacterSettings, defaultSpecialCharacters, stringSpecialCharacters,
            forceSpecialCharacters, unitSpecialCharacters, locationSpecialCharacters, switchSpecialCharacters)
    };
    
    bool useAddressesForMemory = true;
    std::uint64_t deathTableStart = 0x58A364;
    DisplayOptions displayOptions;
    CommentSettings comments;
    IdSettings ids;
    NameSettings names;
    SpecialCharacterSettings specialCharacters;

    REFLECT(TriggerSettings, useAddressesForMemory, deathTableStart, displayOptions, comments, ids, names, specialCharacters)
};

struct UnitSettings
{
    Json::OrderedObject customTree;
    TreeGroup parsedCustomTree;

    REFLECT(UnitSettings, customTree)
};

struct SpriteSettings
{
    Json::OrderedObject customTree;
    TreeGroup parsedCustomTree;

    REFLECT(SpriteSettings, customTree)
};

struct ChkdProfile
{
    NOTE(profilePath, Json::Ignore)
    std::string profilePath {};

    NOTE(menuId, Json::Ignore)
    std::uint64_t menuId = 0;

    std::string profileName {};
    std::vector<std::string> additionalProfileDirectories {};
    bool isDefaultProfile = false;
    bool autoLoadOnStart = false;
    bool useRemastered = true;
    RemasteredSettings remastered {};
    ClassicSettings classic {};
    HistorySettings history {};
    LoggerSettings logger {};
    TriggerSettings triggers {};
    UnitSettings units {};
    SpriteSettings sprites {};
    std::vector<std::string> recentMaps {};

    REFLECT(ChkdProfile, profileName, additionalProfileDirectories, isDefaultProfile, autoLoadOnStart, useRemastered,
        remastered, classic, history, logger, triggers, units, sprites, recentMaps)

    void fixPathsToForwardSlash();
    void saveProfile();
};

class ChkdProfiles
{
    ChkdProfile* current;

public:
    std::vector<std::unique_ptr<ChkdProfile>> profiles {};
    ChkdProfile* getCurrProfile() { return current; }
    void setCurrProfile(std::size_t index) {
        if ( index < profiles.size() )
            current = profiles[index].get();
        else
            throw std::out_of_range("Index out of range for the profiles array!");
    }

    inline ChkdProfile & operator[](const std::size_t & i) { return *(profiles[i]); } // Returns the ith profile from profiles
    inline ChkdProfile & operator()() const { return *current; } // Returns the current profile

    void saveCurrProfile();
    ChkdProfile* loadProfile(const std::string & filePath);
    void loadProfiles();
    ChkdProfiles();
    bool nameUsed(const std::string & profileName) const;
    bool addRecentMap(const std::string & recentMap); // Adds recentMap to the recentMaps for the current profile, returns true if the recent maps was changed
    const std::vector<std::string> & getRecentMaps();
    std::optional<std::string> getRecentMap(std::size_t index);
    void clearRecentMaps();
};

template <typename T>
inline std::istream & readEnum(std::istream & is, T & value, const std::unordered_map<std::string, T> & mapping)
{
    std::string input {};
    is >> input;
    for ( auto & c : input )
        c = std::tolower(c);

    auto found = mapping.find(input);
    if ( found != mapping.end() )
        value = found->second;

    return is;
}

inline std::istream & operator>>(std::istream & is, TriggerDetailLevel & value)
{
    static const std::unordered_map<std::string, TriggerDetailLevel> mapping {
        { "Max", TriggerDetailLevel::Max },
        { "SingleLine", TriggerDetailLevel::SingleLine },
        { "LinePerSection", TriggerDetailLevel::LinePerSection }
    };
    return readEnum(is, value, mapping);
}

inline std::ostream & operator<<(std::ostream & os, const TriggerDetailLevel & value)
{
    switch ( value )
    {
        case TriggerDetailLevel::Max: os << "Max"; break;
        case TriggerDetailLevel::SingleLine: os << "SingleLine"; break;
        case TriggerDetailLevel::LinePerSection: os << "LinePerSection"; break;
    }
    return os;
}

inline std::istream & operator>>(std::istream & is, TriggerCommentBehavior & value)
{
    static const std::unordered_map<std::string, TriggerCommentBehavior> mapping {
        { "MinimizeToComments", TriggerCommentBehavior::MinimizeToComments },
        { "HeadlineWithComments", TriggerCommentBehavior::HeadlineWithComments },
        { "IgnoreComments", TriggerCommentBehavior::IgnoreComments }
    };
    return readEnum(is, value, mapping);
}

inline std::ostream & operator<<(std::ostream & os, const TriggerCommentBehavior & value)
{
    switch ( value )
    {
        case TriggerCommentBehavior::MinimizeToComments: os << "MinimizeToComments"; break;
        case TriggerCommentBehavior::HeadlineWithComments: os << "HeadlineWithComments"; break;
        case TriggerCommentBehavior::IgnoreComments: os << "IgnoreComments"; break;
    }
    return os;
}

inline std::istream & operator>>(std::istream & is, TriggerIdBehavior & value)
{
    static const std::unordered_map<std::string, TriggerIdBehavior> mapping {
        { "HideIds", TriggerIdBehavior::HideIds },
        { "PrefixWithIds", TriggerIdBehavior::PrefixWithIds },
        { "OnlyShowIds", TriggerIdBehavior::OnlyShowIds }
    };
    return readEnum(is, value, mapping);
}

inline std::ostream & operator<<(std::ostream & os, const TriggerIdBehavior & value)
{
    switch ( value )
    {
        case TriggerIdBehavior::HideIds: os << "HideIds"; break;
        case TriggerIdBehavior::PrefixWithIds: os << "PrefixWithIds"; break;
        case TriggerIdBehavior::OnlyShowIds: os << "OnlyShowIds"; break;
    }
    return os;
}

inline std::istream & operator>>(std::istream & is, TriggerNameBehavior & value)
{
    static const std::unordered_map<std::string, TriggerNameBehavior> mapping {
        { "UseDefault", TriggerNameBehavior::UseDefault },
        { "UseGameString", TriggerNameBehavior::UseGameString },
        { "PreferEditorString", TriggerNameBehavior::PreferEditorString }
    };
    return readEnum(is, value, mapping);
}

inline std::ostream & operator<<(std::ostream & os, const TriggerNameBehavior & value)
{
    switch ( value )
    {
        case TriggerNameBehavior::UseDefault: os << "UseDefault"; break;
        case TriggerNameBehavior::UseGameString: os << "UseGameString"; break;
        case TriggerNameBehavior::PreferEditorString: os << "PreferEditorString"; break;
    }
    return os;
}

inline std::istream & operator>>(std::istream & is, SpecialCharacterStyle & value)
{
    static const std::unordered_map<std::string, SpecialCharacterStyle> mapping {
        { "Default", SpecialCharacterStyle::Default },
        { "Representative", SpecialCharacterStyle::Representative },
        { "Hidden", SpecialCharacterStyle::Hidden },
        { "ChkdStyle", SpecialCharacterStyle::ChkdStyle },
        { "EscStyle", SpecialCharacterStyle::EscStyle }
    };
    return readEnum(is, value, mapping);
}

inline std::ostream & operator<<(std::ostream & os, const SpecialCharacterStyle & value)
{
    switch ( value )
    {
        case SpecialCharacterStyle::Default: os << "Default"; break;
        case SpecialCharacterStyle::Representative: os << "Representative"; break;
        case SpecialCharacterStyle::Hidden: os << "Hidden"; break;
        case SpecialCharacterStyle::ChkdStyle: os << "ChkdStyle"; break;
        case SpecialCharacterStyle::EscStyle: os << "EscStyle"; break;
    }
    return os;
}

#endif