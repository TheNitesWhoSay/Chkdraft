#include "trig_editor.h"
#include "chkdraft/chkdraft.h"
#include <windows/windows_ui.h>
#include <chkdraft/ui/chkd_controls/input_dialog.h>

enum_t(Id, u32, {
    WIN_NETTABTAB = ID_FIRST,
    WIN_TRIGGERS,
    WIN_TEMPLATES,
    WIN_COUNTERS,
    WIN_CUWPS,
    WIN_SWITCHES
});

TrigEditorWindow::TrigEditorWindow() : currTab(Tab::Triggers)
{

}

TrigEditorWindow::~TrigEditorWindow()
{

}

bool TrigEditorWindow::CreateThis(HWND hParent)
{
    if ( getHandle() == NULL &&
         ClassDialog::CreateModelessDialog(MAKEINTRESOURCE(IDD_TRIGEDIT), hParent) )
    {
        ShowNormal();
        ChangeTab(currTab);
        return true;
    }
    else
    {
        ChangeTab(currTab);
        RefreshWindow();
        return false;
    }
}

bool TrigEditorWindow::DestroyThis()
{
    this->Hide();
    triggersWindow.trigModifyWindow.DestroyThis();
    triggersWindow.DestroyThis();
    templatesWindow.DestroyThis();
    countersWindow.DestroyThis();
    cuwpsWindow.DestroyThis();
    switchesWindow.DestroyThis();
    this->currTab = Tab::Triggers;
    return ClassDialog::DestroyDialog();
}

void TrigEditorWindow::ChangeTab(Tab tab)
{
    if ( tabs.GetCurSel() != u32(tab) )
    {
        tabs.SetCurSel((u32)tab);

        tabs.HideTab(Id::WIN_TRIGGERS);
        tabs.HideTab(Id::WIN_TEMPLATES);
        tabs.HideTab(Id::WIN_COUNTERS);
        tabs.HideTab(Id::WIN_CUWPS);
        tabs.HideTab(Id::WIN_SWITCHES);

        switch ( tab )
        {
            case Tab::Triggers  : tabs.ShowTab(Id::WIN_TRIGGERS ); break;
            case Tab::Templates : tabs.ShowTab(Id::WIN_TEMPLATES); break;
            case Tab::Counters  : tabs.ShowTab(Id::WIN_COUNTERS ); break;
            case Tab::Cuwps     : tabs.ShowTab(Id::WIN_CUWPS    ); break;
            case Tab::Switches  : tabs.ShowTab(Id::WIN_SWITCHES ); break;
        }

        currTab = tab;
    }
}

void TrigEditorWindow::RefreshWindow()
{
    if ( getHandle() == NULL )
        return;

    switch ( currTab )
    {
        case Tab::Triggers: triggersWindow.RefreshWindow(false); break;
        case Tab::Templates: templatesWindow.RefreshWindow(); break;
        case Tab::Counters: countersWindow.RefreshWindow(); break;
        case Tab::Cuwps: cuwpsWindow.RefreshWindow(true); break;
        case Tab::Switches: switchesWindow.RefreshWindow(); break;
    }
    ChangeTab(currTab);
}

void TrigEditorWindow::refreshMenus()
{
    menu.SetCheck(ID_OPTIONS_USEADDRESSESFORMEMORY40690, chkd.profiles().triggers.useAddressesForMemory);
    menu.SetCheck(ID_OPTIONS_SHOWEMPTYTRIGGERS, chkd.profiles().triggers.displayOptions.showEmptyTriggers);
    menu.SetCheck(ID_OPTIONS_SHOWTRIGGERINDEX, chkd.profiles().triggers.displayOptions.showTriggerIndex);
    menu.SetCheck(ID_OPTIONS_SHOWPRESERVED, chkd.profiles().triggers.displayOptions.showPreservedIndicator);
    menu.SetCheck(ID_OPTIONS_SHOWDISABLED, chkd.profiles().triggers.displayOptions.showDisabledIndicator);
    menu.SetCheck(ID_OPTIONS_SHOWTRIGGEROWNERS, chkd.profiles().triggers.displayOptions.showTriggerOwners);
    menu.SetCheck(ID_OPTIONS_SHOWCONDITIONS, chkd.profiles().triggers.displayOptions.showConditions);
    menu.SetCheck(ID_OPTIONS_SHOWACTIONS, chkd.profiles().triggers.displayOptions.showActions);
    menu.SetCheck(ID_OPTIONS_SINGLELINEDETAILS, chkd.profiles().triggers.displayOptions.detailLevel == TriggerDetailLevel::SingleLine);
    menu.SetCheck(ID_OPTIONS_LOWDETAILLEVEL, chkd.profiles().triggers.displayOptions.detailLevel == TriggerDetailLevel::LinePerSection);
    menu.SetCheck(ID_OPTIONS_MAXDETAILLEVEL, chkd.profiles().triggers.displayOptions.detailLevel == TriggerDetailLevel::Max);
    
    menu.SetCheck(ID_COMMENTS_MINIMIZETOCOMMENTS, chkd.profiles().triggers.comments.commentBehavior == TriggerCommentBehavior::MinimizeToComments);
    menu.SetCheck(ID_COMMENTS_HEADLINEWITHCOMMENTS, chkd.profiles().triggers.comments.commentBehavior == TriggerCommentBehavior::HeadlineWithComments);
    menu.SetCheck(ID_COMMENTS_IGNORECOMMENTS, chkd.profiles().triggers.comments.commentBehavior == TriggerCommentBehavior::IgnoreComments);
    menu.SetCheck(ID_COMMENTS_SINGLELINECOMMENTS, chkd.profiles().triggers.comments.singleLineComments);
    menu.SetCheck(ID_COMMENTS_MULTILINECOMMENTS, !chkd.profiles().triggers.comments.singleLineComments);
    
    menu.SetCheck(ID_PLAYERS_PREFIXWITHIDS, chkd.profiles().triggers.ids.playerIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_PLAYERS_ONLYSHOWIDS, chkd.profiles().triggers.ids.playerIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_PLAYERS_HIDEIDS, chkd.profiles().triggers.ids.playerIds == TriggerIdBehavior::HideIds);

    menu.SetCheck(ID_UNITS_PREFIXWITHIDS, chkd.profiles().triggers.ids.unitIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_UNITS_ONLYSHOWIDS, chkd.profiles().triggers.ids.unitIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_UNITS_HIDEIDS, chkd.profiles().triggers.ids.unitIds == TriggerIdBehavior::HideIds);

    menu.SetCheck(ID_LOCATIONS_PREFIXWITHIDS, chkd.profiles().triggers.ids.locationIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_LOCATIONS_ONLYSHOWIDS, chkd.profiles().triggers.ids.locationIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_LOCATIONS_HIDEIDS, chkd.profiles().triggers.ids.locationIds == TriggerIdBehavior::HideIds);

    menu.SetCheck(ID_SWITCHES_PREFIXWITHIDS, chkd.profiles().triggers.ids.switchIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SWITCHES_ONLYSHOWIDS, chkd.profiles().triggers.ids.switchIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SWITCHES_HIDEIDS, chkd.profiles().triggers.ids.switchIds == TriggerIdBehavior::HideIds);

    menu.SetCheck(ID_SOUNDS_PREFIXWITHIDS, chkd.profiles().triggers.ids.soundIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SOUNDS_ONLYSHOWIDS, chkd.profiles().triggers.ids.soundIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SOUNDS_HIDEIDS, chkd.profiles().triggers.ids.soundIds == TriggerIdBehavior::HideIds);

    menu.SetCheck(ID_STRINGS_PREFIXWITHIDS, chkd.profiles().triggers.ids.stringIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_STRINGS_ONLYSHOWIDS, chkd.profiles().triggers.ids.stringIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_STRINGS_HIDEIDS, chkd.profiles().triggers.ids.stringIds == TriggerIdBehavior::HideIds);

    menu.SetCheck(ID_SCRIPTS_PREFIXWITHIDS, chkd.profiles().triggers.ids.scriptIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SCRIPTS_ONLYSHOWIDS, chkd.profiles().triggers.ids.scriptIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SCRIPTS_HIDEIDS, chkd.profiles().triggers.ids.scriptIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_CONDITIONTYPES_PREFIXWITHIDS, chkd.profiles().triggers.ids.conditionTypeIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_CONDITIONTYPES_ONLYSHOWIDS, chkd.profiles().triggers.ids.conditionTypeIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_CONDITIONTYPES_HIDEIDS, chkd.profiles().triggers.ids.conditionTypeIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_ACTIONTYPES_PREFIXWITHIDS, chkd.profiles().triggers.ids.actionTypeIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_ACTIONTYPES_ONLYSHOWIDS, chkd.profiles().triggers.ids.actionTypeIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_ACTIONTYPES_HIDEIDS, chkd.profiles().triggers.ids.actionTypeIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_NUMERICCOMPARISONS_PREFIXWITHIDS, chkd.profiles().triggers.ids.numericComparisonIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_NUMERICCOMPARISONS_ONLYSHOWIDS, chkd.profiles().triggers.ids.numericComparisonIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_NUMERICCOMPARISONS_HIDEIDS, chkd.profiles().triggers.ids.numericComparisonIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_SWITCHSTATES_PREFIXWITHIDS, chkd.profiles().triggers.ids.switchStateIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SWITCHSTATES_ONLYSHOWIDS, chkd.profiles().triggers.ids.switchStateIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SWITCHSTATES_HIDEIDS, chkd.profiles().triggers.ids.switchStateIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_COMPARISONS_PREFIXWITHIDS, chkd.profiles().triggers.ids.comparisonIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_COMPARISONS_ONLYSHOWIDS, chkd.profiles().triggers.ids.comparisonIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_COMPARISONS_HIDEIDS, chkd.profiles().triggers.ids.comparisonIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_SCORETYPES_PREFIXWITHIDS, chkd.profiles().triggers.ids.scoreTypeIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SCORETYPES_ONLYSHOWIDS, chkd.profiles().triggers.ids.scoreTypeIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SCORETYPES_HIDEIDS, chkd.profiles().triggers.ids.scoreTypeIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_RESOURCETYPES_PREFIXWITHIDS, chkd.profiles().triggers.ids.resourceTypeIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_RESOURCETYPES_ONLYSHOWIDS, chkd.profiles().triggers.ids.resourceTypeIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_RESOURCETYPES_HIDEIDS, chkd.profiles().triggers.ids.resourceTypeIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_CONDITIONTYPEINDEXES_PREFIXWITHIDS, chkd.profiles().triggers.ids.conditionTypeIndexIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_CONDITIONTYPEINDEXES_ONLYSHOWIDS, chkd.profiles().triggers.ids.conditionTypeIndexIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_CONDITIONTYPEINDEXES_HIDEIDS, chkd.profiles().triggers.ids.conditionTypeIndexIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_ACTIONTYPEINDEXES_PREFIXWITHIDS, chkd.profiles().triggers.ids.actionTypeIndexIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_ACTIONTYPEINDEXES_ONLYSHOWIDS, chkd.profiles().triggers.ids.actionTypeIndexIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_ACTIONTYPEINDEXES_HIDEIDS, chkd.profiles().triggers.ids.actionTypeIndexIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_SECONDARYACTIONTYPEINDEXES_PREFIXWITHIDS, chkd.profiles().triggers.ids.secondaryActionTypeIndexIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SECONDARYACTIONTYPEINDEXES_ONLYSHOWIDS, chkd.profiles().triggers.ids.secondaryActionTypeIndexIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SECONDARYACTIONTYPEINDEXES_HIDEIDS, chkd.profiles().triggers.ids.secondaryActionTypeIndexIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_UNITAMOUNTS_PREFIXWITHIDS, chkd.profiles().triggers.ids.unitAmountIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_UNITAMOUNTS_ONLYSHOWIDS, chkd.profiles().triggers.ids.unitAmountIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_UNITAMOUNTS_HIDEIDS, chkd.profiles().triggers.ids.unitAmountIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_ORDERS_PREFIXWITHIDS, chkd.profiles().triggers.ids.orderIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_ORDERS_ONLYSHOWIDS, chkd.profiles().triggers.ids.orderIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_ORDERS_HIDEIDS, chkd.profiles().triggers.ids.orderIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_CUWPS_PREFIXWITHIDS, chkd.profiles().triggers.ids.cuwpIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_CUWPS_ONLYSHOWIDS, chkd.profiles().triggers.ids.cuwpIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_CUWPS_HIDEIDS, chkd.profiles().triggers.ids.cuwpIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_NUMERICMODIFIERS_PREFIXWITHIDS, chkd.profiles().triggers.ids.numericModifierIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_NUMERICMODIFIERS_ONLYSHOWIDS, chkd.profiles().triggers.ids.numericModifierIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_NUMERICMODIFIERS_HIDEIDS, chkd.profiles().triggers.ids.numericModifierIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_SWITCHMODIFIERS_PREFIXWITHIDS, chkd.profiles().triggers.ids.switchModifierIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_SWITCHMODIFIERS_ONLYSHOWIDS, chkd.profiles().triggers.ids.switchModifierIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_SWITCHMODIFIERS_HIDEIDS, chkd.profiles().triggers.ids.switchModifierIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_STATEMODIFIERS_PREFIXWITHIDS, chkd.profiles().triggers.ids.stateModifierIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_STATEMODIFIERS_ONLYSHOWIDS, chkd.profiles().triggers.ids.stateModifierIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_STATEMODIFIERS_HIDEIDS, chkd.profiles().triggers.ids.stateModifierIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_ALLIANCESTATES_PREFIXWITHIDS, chkd.profiles().triggers.ids.allianceStateModifierIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_ALLIANCESTATES_ONLYSHOWIDS, chkd.profiles().triggers.ids.allianceStateModifierIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_ALLIANCESTATES_HIDEIDS, chkd.profiles().triggers.ids.allianceStateModifierIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_MEMORYOFFSETS_PREFIXWITHIDS, chkd.profiles().triggers.ids.memoryOffsetIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_MEMORYOFFSETS_ONLYSHOWIDS, chkd.profiles().triggers.ids.memoryOffsetIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_MEMORYOFFSETS_HIDEIDS, chkd.profiles().triggers.ids.memoryOffsetIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_MEMORYBITMASKS_PREFIXWITHIDS, chkd.profiles().triggers.ids.memoryBitmaskIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_MEMORYBITMASKS_ONLYSHOWIDS, chkd.profiles().triggers.ids.memoryBitmaskIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_MEMORYBITMASKS_HIDEIDS, chkd.profiles().triggers.ids.memoryBitmaskIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_MASKFLAGS_PREFIXWITHIDS, chkd.profiles().triggers.ids.maskFlagIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_MASKFLAGS_ONLYSHOWIDS, chkd.profiles().triggers.ids.maskFlagIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_MASKFLAGS_HIDEIDS, chkd.profiles().triggers.ids.maskFlagIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_TEXTFLAGS_PREFIXWITHIDS, chkd.profiles().triggers.ids.textFlagIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_TEXTFLAGS_ONLYSHOWIDS, chkd.profiles().triggers.ids.textFlagIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_TEXTFLAGS_HIDEIDS, chkd.profiles().triggers.ids.textFlagIds == TriggerIdBehavior::HideIds);
    menu.SetCheck(ID_FLAGS_PREFIXWITHIDS, chkd.profiles().triggers.ids.flagIds == TriggerIdBehavior::PrefixWithIds);
    menu.SetCheck(ID_FLAGS_ONLYSHOWIDS, chkd.profiles().triggers.ids.flagIds == TriggerIdBehavior::OnlyShowIds);
    menu.SetCheck(ID_FLAGS_HIDEIDS, chkd.profiles().triggers.ids.flagIds == TriggerIdBehavior::HideIds);
    
    menu.SetCheck(ID_FORCES_USEDEFAULTS, chkd.profiles().triggers.names.forceNames == TriggerNameBehavior::UseDefault);
    menu.SetCheck(ID_FORCES_USEGAMESTRINGS, chkd.profiles().triggers.names.forceNames == TriggerNameBehavior::UseGameString);
    menu.SetCheck(ID_UNITS_USEDEFAULTS, chkd.profiles().triggers.names.unitNames == TriggerNameBehavior::UseDefault);
    menu.SetCheck(ID_UNITS_USEGAMESTRINGS, chkd.profiles().triggers.names.unitNames == TriggerNameBehavior::UseGameString);
    menu.SetCheck(ID_LOCATIONS_USEDEFAULTS, chkd.profiles().triggers.names.locationNames == TriggerNameBehavior::UseDefault);
    menu.SetCheck(ID_LOCATIONS_USEGAMESTRINGS, chkd.profiles().triggers.names.locationNames == TriggerNameBehavior::UseGameString);
    menu.SetCheck(ID_LOCATIONS_USEEDITORSTRINGS, chkd.profiles().triggers.names.locationNames == TriggerNameBehavior::PreferEditorString);
    menu.SetCheck(ID_SWITCHES_USEDEFAULT, chkd.profiles().triggers.names.switchNames == TriggerNameBehavior::UseDefault);
    menu.SetCheck(ID_SWITCHES_USEGAMESTRINGS, chkd.profiles().triggers.names.switchNames == TriggerNameBehavior::UseGameString);
    menu.SetCheck(ID_SWITCHES_USEEDITORSTRINGS, chkd.profiles().triggers.names.switchNames == TriggerNameBehavior::PreferEditorString);
    menu.SetCheck(ID_SOUNDS_USEFULLPATH, chkd.profiles().triggers.names.fullPathSounds);
    menu.SetCheck(ID_SOUNDS_USENAME, !chkd.profiles().triggers.names.fullPathSounds);
    menu.SetCheck(ID_SOUNDS_HIDEEXTENSIONS, chkd.profiles().triggers.names.hideSoundExtension);
    
    menu.SetCheck(ID_DEFAULT_REPRESENTATIVE, chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters == SpecialCharacterStyle::Representative);
    menu.SetCheck(ID_DEFAULT_HIDDEN, chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters == SpecialCharacterStyle::Hidden);
    menu.SetCheck(ID_DEFAULT_CHKD, chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters == SpecialCharacterStyle::ChkdStyle);
    menu.SetCheck(ID_DEFAULT_ESC, chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters == SpecialCharacterStyle::EscStyle);
    
    menu.SetCheck(ID_STRINGS_DEFAULT, chkd.profiles().triggers.specialCharacters.stringSpecialCharacters == SpecialCharacterStyle::Default);
    menu.SetCheck(ID_STRINGS_REPRESENTATIVE, chkd.profiles().triggers.specialCharacters.stringSpecialCharacters == SpecialCharacterStyle::Representative);
    menu.SetCheck(ID_STRINGS_HIDDEN, chkd.profiles().triggers.specialCharacters.stringSpecialCharacters == SpecialCharacterStyle::Hidden);
    menu.SetCheck(ID_STRINGS_CHKD, chkd.profiles().triggers.specialCharacters.stringSpecialCharacters == SpecialCharacterStyle::ChkdStyle);
    menu.SetCheck(ID_STRINGS_ESC, chkd.profiles().triggers.specialCharacters.stringSpecialCharacters == SpecialCharacterStyle::EscStyle);
    
    menu.SetCheck(ID_FORCES_DEFAULT, chkd.profiles().triggers.specialCharacters.forceSpecialCharacters == SpecialCharacterStyle::Default);
    menu.SetCheck(ID_FORCES_REPRESENTATIVE, chkd.profiles().triggers.specialCharacters.forceSpecialCharacters == SpecialCharacterStyle::Representative);
    menu.SetCheck(ID_FORCES_HIDDEN, chkd.profiles().triggers.specialCharacters.forceSpecialCharacters == SpecialCharacterStyle::Hidden);
    menu.SetCheck(ID_FORCES_CHKD, chkd.profiles().triggers.specialCharacters.forceSpecialCharacters == SpecialCharacterStyle::ChkdStyle);
    menu.SetCheck(ID_FORCES_ESC, chkd.profiles().triggers.specialCharacters.forceSpecialCharacters == SpecialCharacterStyle::EscStyle);
    
    menu.SetCheck(ID_UNITS_DEFAULT, chkd.profiles().triggers.specialCharacters.unitSpecialCharacters == SpecialCharacterStyle::Default);
    menu.SetCheck(ID_UNITS_REPRESENTATIVE, chkd.profiles().triggers.specialCharacters.unitSpecialCharacters == SpecialCharacterStyle::Representative);
    menu.SetCheck(ID_UNITS_HIDDEN, chkd.profiles().triggers.specialCharacters.unitSpecialCharacters == SpecialCharacterStyle::Hidden);
    menu.SetCheck(ID_UNITS_CHKD, chkd.profiles().triggers.specialCharacters.unitSpecialCharacters == SpecialCharacterStyle::ChkdStyle);
    menu.SetCheck(ID_UNITS_ESC, chkd.profiles().triggers.specialCharacters.unitSpecialCharacters == SpecialCharacterStyle::EscStyle);
    
    menu.SetCheck(ID_LOCATIONS_DEFAULT, chkd.profiles().triggers.specialCharacters.locationSpecialCharacters == SpecialCharacterStyle::Default);
    menu.SetCheck(ID_LOCATIONS_REPRESENTATIVE, chkd.profiles().triggers.specialCharacters.locationSpecialCharacters == SpecialCharacterStyle::Representative);
    menu.SetCheck(ID_LOCATIONS_HIDDEN, chkd.profiles().triggers.specialCharacters.locationSpecialCharacters == SpecialCharacterStyle::Hidden);
    menu.SetCheck(ID_LOCATIONS_CHKD, chkd.profiles().triggers.specialCharacters.locationSpecialCharacters == SpecialCharacterStyle::ChkdStyle);
    menu.SetCheck(ID_LOCATIONS_ESC, chkd.profiles().triggers.specialCharacters.locationSpecialCharacters == SpecialCharacterStyle::EscStyle);
    
    menu.SetCheck(ID_SWITCHES_DEFAULT, chkd.profiles().triggers.specialCharacters.switchSpecialCharacters == SpecialCharacterStyle::Default);
    menu.SetCheck(ID_SWITCHES_REPRESENTATIVE, chkd.profiles().triggers.specialCharacters.switchSpecialCharacters == SpecialCharacterStyle::Representative);
    menu.SetCheck(ID_SWITCHES_HIDDEN, chkd.profiles().triggers.specialCharacters.switchSpecialCharacters == SpecialCharacterStyle::Hidden);
    menu.SetCheck(ID_SWITCHES_CHKD, chkd.profiles().triggers.specialCharacters.switchSpecialCharacters == SpecialCharacterStyle::ChkdStyle);
    menu.SetCheck(ID_SWITCHES_ESC, chkd.profiles().triggers.specialCharacters.switchSpecialCharacters == SpecialCharacterStyle::EscStyle);
}

void TrigEditorWindow::updateMaxStringLength()
{
    std::uint32_t maxLen = chkd.profiles().triggers.displayOptions.maxDisplayedStringLength;
    if ( auto res = InputDialog::getInput(getHandle(), "Update Max String Length", "Length:", std::to_string(maxLen)) )
        chkd.profiles().triggers.displayOptions.maxDisplayedStringLength = std::atoi(res->c_str()); // Defaulting to 0 (result if NaN) works fine here
}

void TrigEditorWindow::restoreDefaultIdSettings()
{
    chkd.profiles().triggers.ids = TriggerSettings::IdSettings{};
}

void TrigEditorWindow::prefixAllWithIds()
{
    RareTs::Members<TriggerSettings::IdSettings>::forEach(chkd.profiles().triggers.ids, [&](auto member, auto & value) {
        using Member = decltype(member);
        if constexpr ( std::is_same_v<typename Member::type, TriggerIdBehavior> )
            value = TriggerIdBehavior::PrefixWithIds;
    });
}

void TrigEditorWindow::onlyShowAllIds()
{
    RareTs::Members<TriggerSettings::IdSettings>::forEach(chkd.profiles().triggers.ids, [&](auto member, auto & value) {
        using Member = decltype(member);
        if constexpr ( std::is_same_v<typename Member::type, TriggerIdBehavior> )
            value = TriggerIdBehavior::OnlyShowIds;
    });
}

void TrigEditorWindow::hideAllIds()
{
    RareTs::Members<TriggerSettings::IdSettings>::forEach(chkd.profiles().triggers.ids, [&](auto member, auto & value) {
        using Member = decltype(member);
        if constexpr ( std::is_same_v<typename Member::type, TriggerIdBehavior> )
            value = TriggerIdBehavior::HideIds;
    });
}

void TrigEditorWindow::updateIdFormat()
{
    std::string idFormat = chkd.profiles().triggers.ids.idFormat;
    if ( auto res = InputDialog::getInput(getHandle(), "Update ID Format", "Format:", idFormat) )
        chkd.profiles().triggers.ids.idFormat = *res;
}

void TrigEditorWindow::CreateSubWindows(HWND hWnd)
{
    tabs.FindThis(hWnd, IDC_TRIGEDITTABS);
    const std::vector<std::string> tabLabels = { "Triggers", "Templates", "Counters", "CUWPs", "Switches" };
    for ( size_t i=0; i<tabLabels.size(); i++ )
        tabs.InsertTab((u32)i, tabLabels[i]);
    
    menu.FindThis(hWnd);

    triggersWindow.CreateThis(tabs.getHandle(), Id::WIN_TRIGGERS);
    templatesWindow.CreateThis(tabs.getHandle(), Id::WIN_TEMPLATES);
    countersWindow.CreateThis(tabs.getHandle(), Id::WIN_COUNTERS);
    cuwpsWindow.CreateThis(tabs.getHandle(), Id::WIN_CUWPS);
    switchesWindow.CreateThis(tabs.getHandle(), Id::WIN_SWITCHES);
    DoSize();
    
    refreshMenus();
}

void TrigEditorWindow::DoSize()
{
    RECT rcCli;
    getClientRect(rcCli);
    tabs.SetPos(rcCli.left, rcCli.top, rcCli.right-rcCli.left, rcCli.bottom-rcCli.top);
    tabs.getClientRect(rcCli);
    
    triggersWindow.SetPos(rcCli.left, rcCli.top+22, rcCli.right-rcCli.left, rcCli.bottom-rcCli.top-22);
    templatesWindow.SetPos(rcCli.left, rcCli.top+22, rcCli.right-rcCli.left, rcCli.bottom-rcCli.top-22);
    countersWindow.SetPos(rcCli.left, rcCli.top+22, rcCli.right-rcCli.left, rcCli.bottom-rcCli.top-22);
    cuwpsWindow.SetPos(rcCli.left, rcCli.top+22, rcCli.right-rcCli.left, rcCli.bottom-rcCli.top-22);
    switchesWindow.SetPos(rcCli.left, rcCli.top+22, rcCli.right-rcCli.left, rcCli.bottom-rcCli.top-22);

    triggersWindow.DoSize();
    templatesWindow.DoSize();
    countersWindow.DoSize();
    cuwpsWindow.DoSize();
    switchesWindow.DoSize();
}

BOOL TrigEditorWindow::DlgNotify(HWND hWnd, WPARAM idFrom, NMHDR* nmhdr)
{
    switch ( nmhdr->code )
    {
    case TCN_SELCHANGE:
    {
        Tab selectedTab = (Tab)tabs.GetCurSel();
        switch ( selectedTab )
        {
        case Tab::Triggers: tabs.ShowTab(Id::WIN_TRIGGERS); break;
        case Tab::Templates: tabs.ShowTab(Id::WIN_TEMPLATES); break;
        case Tab::Counters: tabs.ShowTab(Id::WIN_COUNTERS); break;
        case Tab::Cuwps: tabs.ShowTab(Id::WIN_CUWPS); break;
        case Tab::Switches: tabs.ShowTab(Id::WIN_SWITCHES); break;
        }
        currTab = selectedTab;
    }
    break;
    case TCN_SELCHANGING:
    {
        chkd.trigEditorWindow->SetWinText("Trigger Editor");
        Tab selectedTab = (Tab)tabs.GetCurSel();
        switch ( selectedTab )
        {
        case Tab::Triggers: tabs.HideTab(Id::WIN_TRIGGERS); break;
        case Tab::Templates: tabs.HideTab(Id::WIN_TEMPLATES); break;
        case Tab::Counters: tabs.HideTab(Id::WIN_COUNTERS); break;
        case Tab::Cuwps: tabs.HideTab(Id::WIN_CUWPS); break;
        case Tab::Switches: tabs.HideTab(Id::WIN_SWITCHES); break;
        }
    }
    break;
    default:
        return FALSE;
        break;
    }
    return TRUE;
}

BOOL TrigEditorWindow::DlgCommand(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    bool saveProfile = true;
#define TOGGLE(x) x = !x
    switch ( LOWORD(wParam) )
    {
        case ID_OPTIONS_USEADDRESSESFORMEMORY40690: TOGGLE(chkd.profiles().triggers.useAddressesForMemory); break;
        case ID_OPTIONS_SETMAXSTRINGLENGTH: updateMaxStringLength(); break;
        case ID_OPTIONS_SHOWEMPTYTRIGGERS: TOGGLE(chkd.profiles().triggers.displayOptions.showEmptyTriggers); break;
        case ID_OPTIONS_SHOWTRIGGERINDEX: TOGGLE(chkd.profiles().triggers.displayOptions.showTriggerIndex); break;
        case ID_OPTIONS_SHOWPRESERVED: TOGGLE(chkd.profiles().triggers.displayOptions.showPreservedIndicator); break;
        case ID_OPTIONS_SHOWDISABLED: TOGGLE(chkd.profiles().triggers.displayOptions.showDisabledIndicator); break;
        case ID_OPTIONS_SHOWTRIGGEROWNERS: TOGGLE(chkd.profiles().triggers.displayOptions.showTriggerOwners); break;
        case ID_OPTIONS_SHOWCONDITIONS: TOGGLE(chkd.profiles().triggers.displayOptions.showConditions); break;
        case ID_OPTIONS_SHOWACTIONS: TOGGLE(chkd.profiles().triggers.displayOptions.showActions); break;
        case ID_OPTIONS_SINGLELINEDETAILS: chkd.profiles().triggers.displayOptions.detailLevel = TriggerDetailLevel::SingleLine; break;
        case ID_OPTIONS_LOWDETAILLEVEL: chkd.profiles().triggers.displayOptions.detailLevel = TriggerDetailLevel::LinePerSection; break;
        case ID_OPTIONS_MAXDETAILLEVEL: chkd.profiles().triggers.displayOptions.detailLevel = TriggerDetailLevel::Max; break;

        case ID_COMMENTS_MINIMIZETOCOMMENTS: chkd.profiles().triggers.comments.commentBehavior = TriggerCommentBehavior::MinimizeToComments; break;
        case ID_COMMENTS_HEADLINEWITHCOMMENTS: chkd.profiles().triggers.comments.commentBehavior = TriggerCommentBehavior::HeadlineWithComments; break;
        case ID_COMMENTS_IGNORECOMMENTS: chkd.profiles().triggers.comments.commentBehavior = TriggerCommentBehavior::IgnoreComments; break;
        case ID_COMMENTS_SINGLELINECOMMENTS: chkd.profiles().triggers.comments.singleLineComments = true; break;
        case ID_COMMENTS_MULTILINECOMMENTS: chkd.profiles().triggers.comments.singleLineComments = false; break;

        case ID_IDS_RESTOREDEFAULTIDS: restoreDefaultIdSettings(); break;
        case ID_IDS_PREFIXALLWITHIDS: prefixAllWithIds(); break;
        case ID_IDS_ONLYSHOWALLIDS: onlyShowAllIds(); break;
        case ID_IDS_HIDEALLIDS: hideAllIds(); break;
        case ID_UPDATEIDFORMAT: updateIdFormat(); break;

        case ID_PLAYERS_PREFIXWITHIDS: chkd.profiles().triggers.ids.playerIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_PLAYERS_ONLYSHOWIDS: chkd.profiles().triggers.ids.playerIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_PLAYERS_HIDEIDS: chkd.profiles().triggers.ids.playerIds = TriggerIdBehavior::HideIds; break;

        case ID_UNITS_PREFIXWITHIDS: chkd.profiles().triggers.ids.unitIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_UNITS_ONLYSHOWIDS: chkd.profiles().triggers.ids.unitIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_UNITS_HIDEIDS: chkd.profiles().triggers.ids.unitIds = TriggerIdBehavior::HideIds; break;

        case ID_LOCATIONS_PREFIXWITHIDS: chkd.profiles().triggers.ids.locationIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_LOCATIONS_ONLYSHOWIDS: chkd.profiles().triggers.ids.locationIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_LOCATIONS_HIDEIDS: chkd.profiles().triggers.ids.locationIds = TriggerIdBehavior::HideIds; break;

        case ID_SWITCHES_PREFIXWITHIDS: chkd.profiles().triggers.ids.switchIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SWITCHES_ONLYSHOWIDS: chkd.profiles().triggers.ids.switchIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SWITCHES_HIDEIDS: chkd.profiles().triggers.ids.switchIds = TriggerIdBehavior::HideIds; break;

        case ID_SOUNDS_PREFIXWITHIDS: chkd.profiles().triggers.ids.soundIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SOUNDS_ONLYSHOWIDS: chkd.profiles().triggers.ids.soundIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SOUNDS_HIDEIDS: chkd.profiles().triggers.ids.soundIds = TriggerIdBehavior::HideIds; break;

        case ID_STRINGS_PREFIXWITHIDS: chkd.profiles().triggers.ids.stringIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_STRINGS_ONLYSHOWIDS: chkd.profiles().triggers.ids.stringIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_STRINGS_HIDEIDS: chkd.profiles().triggers.ids.stringIds = TriggerIdBehavior::HideIds; break;

        case ID_SCRIPTS_PREFIXWITHIDS: chkd.profiles().triggers.ids.scriptIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SCRIPTS_ONLYSHOWIDS: chkd.profiles().triggers.ids.scriptIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SCRIPTS_HIDEIDS: chkd.profiles().triggers.ids.scriptIds = TriggerIdBehavior::HideIds; break;

        case ID_CONDITIONTYPES_PREFIXWITHIDS: chkd.profiles().triggers.ids.conditionTypeIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_CONDITIONTYPES_ONLYSHOWIDS: chkd.profiles().triggers.ids.conditionTypeIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_CONDITIONTYPES_HIDEIDS: chkd.profiles().triggers.ids.conditionTypeIds = TriggerIdBehavior::HideIds; break;
        case ID_ACTIONTYPES_PREFIXWITHIDS: chkd.profiles().triggers.ids.actionTypeIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_ACTIONTYPES_ONLYSHOWIDS: chkd.profiles().triggers.ids.actionTypeIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_ACTIONTYPES_HIDEIDS: chkd.profiles().triggers.ids.actionTypeIds = TriggerIdBehavior::HideIds; break;

        case ID_NUMERICCOMPARISONS_PREFIXWITHIDS: chkd.profiles().triggers.ids.numericComparisonIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_NUMERICCOMPARISONS_ONLYSHOWIDS: chkd.profiles().triggers.ids.numericComparisonIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_NUMERICCOMPARISONS_HIDEIDS: chkd.profiles().triggers.ids.numericComparisonIds = TriggerIdBehavior::HideIds; break;
        case ID_SWITCHSTATES_PREFIXWITHIDS: chkd.profiles().triggers.ids.switchStateIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SWITCHSTATES_ONLYSHOWIDS: chkd.profiles().triggers.ids.switchStateIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SWITCHSTATES_HIDEIDS: chkd.profiles().triggers.ids.switchStateIds = TriggerIdBehavior::HideIds; break;
        case ID_COMPARISONS_PREFIXWITHIDS: chkd.profiles().triggers.ids.comparisonIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_COMPARISONS_ONLYSHOWIDS: chkd.profiles().triggers.ids.comparisonIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_COMPARISONS_HIDEIDS: chkd.profiles().triggers.ids.comparisonIds = TriggerIdBehavior::HideIds; break;

        case ID_SCORETYPES_PREFIXWITHIDS: chkd.profiles().triggers.ids.scoreTypeIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SCORETYPES_ONLYSHOWIDS: chkd.profiles().triggers.ids.scoreTypeIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SCORETYPES_HIDEIDS: chkd.profiles().triggers.ids.scoreTypeIds = TriggerIdBehavior::HideIds; break;
        case ID_RESOURCETYPES_PREFIXWITHIDS: chkd.profiles().triggers.ids.resourceTypeIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_RESOURCETYPES_ONLYSHOWIDS: chkd.profiles().triggers.ids.resourceTypeIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_RESOURCETYPES_HIDEIDS: chkd.profiles().triggers.ids.resourceTypeIds = TriggerIdBehavior::HideIds; break;

        case ID_CONDITIONTYPEINDEXES_PREFIXWITHIDS: chkd.profiles().triggers.ids.conditionTypeIndexIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_CONDITIONTYPEINDEXES_ONLYSHOWIDS: chkd.profiles().triggers.ids.conditionTypeIndexIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_CONDITIONTYPEINDEXES_HIDEIDS: chkd.profiles().triggers.ids.conditionTypeIndexIds = TriggerIdBehavior::HideIds; break;
        case ID_ACTIONTYPEINDEXES_PREFIXWITHIDS: chkd.profiles().triggers.ids.actionTypeIndexIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_ACTIONTYPEINDEXES_ONLYSHOWIDS: chkd.profiles().triggers.ids.actionTypeIndexIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_ACTIONTYPEINDEXES_HIDEIDS: chkd.profiles().triggers.ids.actionTypeIndexIds = TriggerIdBehavior::HideIds; break;
        case ID_SECONDARYACTIONTYPEINDEXES_PREFIXWITHIDS: chkd.profiles().triggers.ids.secondaryActionTypeIndexIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SECONDARYACTIONTYPEINDEXES_ONLYSHOWIDS: chkd.profiles().triggers.ids.secondaryActionTypeIndexIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SECONDARYACTIONTYPEINDEXES_HIDEIDS: chkd.profiles().triggers.ids.secondaryActionTypeIndexIds = TriggerIdBehavior::HideIds; break;

        case ID_UNITAMOUNTS_PREFIXWITHIDS: chkd.profiles().triggers.ids.unitAmountIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_UNITAMOUNTS_ONLYSHOWIDS: chkd.profiles().triggers.ids.unitAmountIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_UNITAMOUNTS_HIDEIDS: chkd.profiles().triggers.ids.unitAmountIds = TriggerIdBehavior::HideIds; break;

        case ID_ORDERS_PREFIXWITHIDS: chkd.profiles().triggers.ids.orderIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_ORDERS_ONLYSHOWIDS: chkd.profiles().triggers.ids.orderIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_ORDERS_HIDEIDS: chkd.profiles().triggers.ids.orderIds = TriggerIdBehavior::HideIds; break;
        case ID_CUWPS_PREFIXWITHIDS: chkd.profiles().triggers.ids.cuwpIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_CUWPS_ONLYSHOWIDS: chkd.profiles().triggers.ids.cuwpIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_CUWPS_HIDEIDS: chkd.profiles().triggers.ids.cuwpIds = TriggerIdBehavior::HideIds; break;

        case ID_NUMERICMODIFIERS_PREFIXWITHIDS: chkd.profiles().triggers.ids.numericModifierIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_NUMERICMODIFIERS_ONLYSHOWIDS: chkd.profiles().triggers.ids.numericModifierIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_NUMERICMODIFIERS_HIDEIDS: chkd.profiles().triggers.ids.numericModifierIds = TriggerIdBehavior::HideIds; break;
        case ID_SWITCHMODIFIERS_PREFIXWITHIDS: chkd.profiles().triggers.ids.switchModifierIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_SWITCHMODIFIERS_ONLYSHOWIDS: chkd.profiles().triggers.ids.switchModifierIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_SWITCHMODIFIERS_HIDEIDS: chkd.profiles().triggers.ids.switchModifierIds = TriggerIdBehavior::HideIds; break;
        case ID_STATEMODIFIERS_PREFIXWITHIDS: chkd.profiles().triggers.ids.stateModifierIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_STATEMODIFIERS_ONLYSHOWIDS: chkd.profiles().triggers.ids.stateModifierIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_STATEMODIFIERS_HIDEIDS: chkd.profiles().triggers.ids.stateModifierIds = TriggerIdBehavior::HideIds; break;
        case ID_ALLIANCESTATES_PREFIXWITHIDS: chkd.profiles().triggers.ids.allianceStateModifierIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_ALLIANCESTATES_ONLYSHOWIDS: chkd.profiles().triggers.ids.allianceStateModifierIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_ALLIANCESTATES_HIDEIDS: chkd.profiles().triggers.ids.allianceStateModifierIds = TriggerIdBehavior::HideIds; break;

        case ID_MEMORYOFFSETS_PREFIXWITHIDS: chkd.profiles().triggers.ids.memoryOffsetIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_MEMORYOFFSETS_ONLYSHOWIDS: chkd.profiles().triggers.ids.memoryOffsetIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_MEMORYOFFSETS_HIDEIDS: chkd.profiles().triggers.ids.memoryOffsetIds = TriggerIdBehavior::HideIds; break;
        case ID_MEMORYBITMASKS_PREFIXWITHIDS: chkd.profiles().triggers.ids.memoryBitmaskIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_MEMORYBITMASKS_ONLYSHOWIDS: chkd.profiles().triggers.ids.memoryBitmaskIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_MEMORYBITMASKS_HIDEIDS: chkd.profiles().triggers.ids.memoryBitmaskIds = TriggerIdBehavior::HideIds; break;

        case ID_MASKFLAGS_PREFIXWITHIDS: chkd.profiles().triggers.ids.maskFlagIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_MASKFLAGS_ONLYSHOWIDS: chkd.profiles().triggers.ids.maskFlagIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_MASKFLAGS_HIDEIDS: chkd.profiles().triggers.ids.maskFlagIds = TriggerIdBehavior::HideIds; break;
        case ID_TEXTFLAGS_PREFIXWITHIDS: chkd.profiles().triggers.ids.textFlagIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_TEXTFLAGS_ONLYSHOWIDS: chkd.profiles().triggers.ids.textFlagIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_TEXTFLAGS_HIDEIDS: chkd.profiles().triggers.ids.textFlagIds = TriggerIdBehavior::HideIds; break;
        case ID_FLAGS_PREFIXWITHIDS: chkd.profiles().triggers.ids.flagIds = TriggerIdBehavior::PrefixWithIds; break;
        case ID_FLAGS_ONLYSHOWIDS: chkd.profiles().triggers.ids.flagIds = TriggerIdBehavior::OnlyShowIds; break;
        case ID_FLAGS_HIDEIDS: chkd.profiles().triggers.ids.flagIds = TriggerIdBehavior::HideIds; break;

        case ID_FORCES_USEDEFAULTS: chkd.profiles().triggers.names.forceNames = TriggerNameBehavior::UseDefault; break;
        case ID_FORCES_USEGAMESTRINGS: chkd.profiles().triggers.names.forceNames = TriggerNameBehavior::UseGameString; break;
        case ID_UNITS_USEDEFAULTS: chkd.profiles().triggers.names.unitNames = TriggerNameBehavior::UseDefault; break;
        case ID_UNITS_USEGAMESTRINGS: chkd.profiles().triggers.names.unitNames = TriggerNameBehavior::UseGameString; break;
        case ID_LOCATIONS_USEDEFAULTS: chkd.profiles().triggers.names.locationNames = TriggerNameBehavior::UseDefault; break;
        case ID_LOCATIONS_USEGAMESTRINGS: chkd.profiles().triggers.names.locationNames = TriggerNameBehavior::UseGameString; break;
        case ID_LOCATIONS_USEEDITORSTRINGS: chkd.profiles().triggers.names.locationNames = TriggerNameBehavior::PreferEditorString; break;
        case ID_SWITCHES_USEDEFAULT: chkd.profiles().triggers.names.switchNames = TriggerNameBehavior::UseDefault; break;
        case ID_SWITCHES_USEGAMESTRINGS: chkd.profiles().triggers.names.switchNames = TriggerNameBehavior::UseGameString; break;
        case ID_SWITCHES_USEEDITORSTRINGS: chkd.profiles().triggers.names.switchNames = TriggerNameBehavior::PreferEditorString; break;
        case ID_SOUNDS_USEFULLPATH: chkd.profiles().triggers.names.fullPathSounds = true; break;
        case ID_SOUNDS_USENAME: chkd.profiles().triggers.names.fullPathSounds = false; break;
        case ID_SOUNDS_HIDEEXTENSIONS: TOGGLE(chkd.profiles().triggers.names.hideSoundExtension); break;

        case ID_DEFAULT_REPRESENTATIVE: chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters = SpecialCharacterStyle::Representative; break;
        case ID_DEFAULT_HIDDEN: chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters = SpecialCharacterStyle::Hidden; break;
        case ID_DEFAULT_CHKD: chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters = SpecialCharacterStyle::ChkdStyle; break;
        case ID_DEFAULT_ESC: chkd.profiles().triggers.specialCharacters.defaultSpecialCharacters = SpecialCharacterStyle::EscStyle; break;

        case ID_STRINGS_DEFAULT: chkd.profiles().triggers.specialCharacters.stringSpecialCharacters = SpecialCharacterStyle::Default; break;
        case ID_STRINGS_REPRESENTATIVE: chkd.profiles().triggers.specialCharacters.stringSpecialCharacters = SpecialCharacterStyle::Representative; break;
        case ID_STRINGS_HIDDEN: chkd.profiles().triggers.specialCharacters.stringSpecialCharacters = SpecialCharacterStyle::Hidden; break;
        case ID_STRINGS_CHKD: chkd.profiles().triggers.specialCharacters.stringSpecialCharacters = SpecialCharacterStyle::ChkdStyle; break;
        case ID_STRINGS_ESC: chkd.profiles().triggers.specialCharacters.stringSpecialCharacters = SpecialCharacterStyle::EscStyle; break;

        case ID_FORCES_DEFAULT: chkd.profiles().triggers.specialCharacters.forceSpecialCharacters = SpecialCharacterStyle::Default; break;
        case ID_FORCES_REPRESENTATIVE: chkd.profiles().triggers.specialCharacters.forceSpecialCharacters = SpecialCharacterStyle::Representative; break;
        case ID_FORCES_HIDDEN: chkd.profiles().triggers.specialCharacters.forceSpecialCharacters = SpecialCharacterStyle::Hidden; break;
        case ID_FORCES_CHKD: chkd.profiles().triggers.specialCharacters.forceSpecialCharacters = SpecialCharacterStyle::ChkdStyle; break;
        case ID_FORCES_ESC: chkd.profiles().triggers.specialCharacters.forceSpecialCharacters = SpecialCharacterStyle::EscStyle; break;

        case ID_UNITS_DEFAULT: chkd.profiles().triggers.specialCharacters.unitSpecialCharacters = SpecialCharacterStyle::Default; break;
        case ID_UNITS_REPRESENTATIVE: chkd.profiles().triggers.specialCharacters.unitSpecialCharacters = SpecialCharacterStyle::Representative; break;
        case ID_UNITS_HIDDEN: chkd.profiles().triggers.specialCharacters.unitSpecialCharacters = SpecialCharacterStyle::Hidden; break;
        case ID_UNITS_CHKD: chkd.profiles().triggers.specialCharacters.unitSpecialCharacters = SpecialCharacterStyle::ChkdStyle; break;
        case ID_UNITS_ESC: chkd.profiles().triggers.specialCharacters.unitSpecialCharacters = SpecialCharacterStyle::EscStyle; break;

        case ID_LOCATIONS_DEFAULT: chkd.profiles().triggers.specialCharacters.locationSpecialCharacters = SpecialCharacterStyle::Default; break;
        case ID_LOCATIONS_REPRESENTATIVE: chkd.profiles().triggers.specialCharacters.locationSpecialCharacters = SpecialCharacterStyle::Representative; break;
        case ID_LOCATIONS_HIDDEN: chkd.profiles().triggers.specialCharacters.locationSpecialCharacters = SpecialCharacterStyle::Hidden; break;
        case ID_LOCATIONS_CHKD: chkd.profiles().triggers.specialCharacters.locationSpecialCharacters = SpecialCharacterStyle::ChkdStyle; break;
        case ID_LOCATIONS_ESC: chkd.profiles().triggers.specialCharacters.locationSpecialCharacters = SpecialCharacterStyle::EscStyle; break;

        case ID_SWITCHES_DEFAULT: chkd.profiles().triggers.specialCharacters.switchSpecialCharacters = SpecialCharacterStyle::Default; break;
        case ID_SWITCHES_REPRESENTATIVE: chkd.profiles().triggers.specialCharacters.switchSpecialCharacters = SpecialCharacterStyle::Representative; break;
        case ID_SWITCHES_HIDDEN: chkd.profiles().triggers.specialCharacters.switchSpecialCharacters = SpecialCharacterStyle::Hidden; break;
        case ID_SWITCHES_CHKD: chkd.profiles().triggers.specialCharacters.switchSpecialCharacters = SpecialCharacterStyle::ChkdStyle; break;
        case ID_SWITCHES_ESC: chkd.profiles().triggers.specialCharacters.switchSpecialCharacters = SpecialCharacterStyle::EscStyle; break;

        default: saveProfile = false; break;
    }
#undef TOGGLE

    if ( saveProfile )
    {
        chkd.profiles.saveCurrProfile();
        refreshMenus();
        RefreshWindow();
    }

    return ClassDialog::DlgCommand(hWnd, wParam, lParam);
}

BOOL TrigEditorWindow::DlgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch ( msg )
    {
        case WM_ACTIVATE:
            if ( LOWORD(wParam) != WA_INACTIVE )
                chkd.SetCurrDialog(hWnd);
            return FALSE;
            break;

        case WM_INITDIALOG:
            SetSmallIcon(WinLib::ResourceManager::getIcon(IDI_PROGRAM_ICON, 16, 16));
            CreateSubWindows(hWnd);
            defaultChildFonts();
            RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE);
            break;

        case WM_SIZE:
            DoSize();
            break;

        case WM_CLOSE:
            DestroyThis();
            return FALSE;
            break;

        default:
            return FALSE;
            break;
    }
    return TRUE;
}
