#if defined _discordbridge_included
    #endinput
#endif
#define _discordbridge_included

#pragma semicolon 1

enum
{
    DBRIDGE_VERSION_MAJOR = 1,
    DBRIDGE_VERSION_MINOR = 0,
    DBRIDGE_VERSION_PATCH = 0
};

enum DBridge_InteractionType
{
    DBRIDGE_INTERACTION_UNKNOWN = 0,
    DBRIDGE_INTERACTION_COMMAND,
    DBRIDGE_INTERACTION_BUTTON,
    DBRIDGE_INTERACTION_SELECT,
    DBRIDGE_INTERACTION_MODAL,
    DBRIDGE_INTERACTION_AUTOCOMP
};

enum DBridge_Status
{
    DBRIDGE_STATUS_ONLINE = 0,
    DBRIDGE_STATUS_IDLE,
    DBRIDGE_STATUS_DND,
    DBRIDGE_STATUS_INVISIBLE,
    DBRIDGE_STATUS_OFFLINE
};

enum DBridge_ActivityType
{
    DBRIDGE_ACTIVITY_PLAYING = 0,
    DBRIDGE_ACTIVITY_STREAMING,
    DBRIDGE_ACTIVITY_LISTENING,
    DBRIDGE_ACTIVITY_WATCHING,
    DBRIDGE_ACTIVITY_CUSTOM,
    DBRIDGE_ACTIVITY_COMPETING
};

enum DBridge_ButtonStyle
{
    DBRIDGE_BUTTON_PRIMARY = 1,
    DBRIDGE_BUTTON_SECONDARY,
    DBRIDGE_BUTTON_SUCCESS,
    DBRIDGE_BUTTON_DANGER,
    DBRIDGE_BUTTON_LINK,
    DBRIDGE_BUTTON_PREMIUM
};

enum DBridge_TextInputStyle
{
    DBRIDGE_TEXT_INPUT_SHORT = 1,
    DBRIDGE_TEXT_INPUT_PARAGRAPH
};

enum DBridge_ChannelType
{
    DBRIDGE_CHANNEL_TEXT = 0,
    DBRIDGE_CHANNEL_DM = 1,
    DBRIDGE_CHANNEL_VOICE = 2,
    DBRIDGE_CHANNEL_GROUP_DM = 3,
    DBRIDGE_CHANNEL_CATEGORY = 4,
    DBRIDGE_CHANNEL_ANNOUNCEMENT = 5,
    DBRIDGE_CHANNEL_ANN_THREAD = 10,
    DBRIDGE_CHANNEL_PUBLIC_THREAD = 11,
    DBRIDGE_CHANNEL_PRIVATE_THREAD = 12,
    DBRIDGE_CHANNEL_STAGE = 13,
    DBRIDGE_CHANNEL_DIRECTORY = 14,
    DBRIDGE_CHANNEL_FORUM = 15,
    DBRIDGE_CHANNEL_MEDIA = 16
};

enum DBridge_SelectMenuType
{
    DBRIDGE_SELECT_STRING = 3,
    DBRIDGE_SELECT_USER = 5,
    DBRIDGE_SELECT_ROLE = 6,
    DBRIDGE_SELECT_MENTIONABLE = 7,
    DBRIDGE_SELECT_CHANNEL = 8
};

enum DBridge_CommandOptionType
{
    DBRIDGE_OPTION_SUB_COMMAND = 1,
    DBRIDGE_OPTION_SUBCMD_GROUP = 2,
    DBRIDGE_OPTION_STRING = 3,
    DBRIDGE_OPTION_INTEGER = 4,
    DBRIDGE_OPTION_BOOLEAN = 5,
    DBRIDGE_OPTION_USER = 6,
    DBRIDGE_OPTION_CHANNEL = 7,
    DBRIDGE_OPTION_ROLE = 8,
    DBRIDGE_OPTION_MENTIONABLE = 9,
    DBRIDGE_OPTION_NUMBER = 10,
    DBRIDGE_OPTION_ATTACHMENT = 11
};

enum DBridge_CommandContext
{
    DBRIDGE_CONTEXT_GUILD = 0,
    DBRIDGE_CONTEXT_BOT_DM = 1,
    DBRIDGE_CONTEXT_PRIVATE_CHANNEL = 2
};

enum DBridge_IntegrationType
{
    DBRIDGE_INTEGRATION_GUILD = 0,
    DBRIDGE_INTEGRATION_USER = 1
};

enum DBridge_SeparatorSpacing
{
    DBRIDGE_SEPARATOR_SMALL = 1,
    DBRIDGE_SEPARATOR_LARGE = 2
};

enum DBridge_DataState
{
    DBRIDGE_DATA_UNKNOWN = -1,
    DBRIDGE_DATA_FALSE = 0,
    DBRIDGE_DATA_TRUE = 1
};

enum DBridge_ComponentType
{
    DBRIDGE_COMPONENT_ACTION_ROW = 1,
    DBRIDGE_COMPONENT_BUTTON = 2,
    DBRIDGE_COMPONENT_STRING_SELECT = 3,
    DBRIDGE_COMPONENT_TEXT_INPUT = 4,
    DBRIDGE_COMPONENT_USER_SELECT = 5,
    DBRIDGE_COMPONENT_ROLE_SELECT = 6,
    DBRIDGE_COMPONENT_MENTION_SEL = 7,
    DBRIDGE_COMPONENT_CHANNEL_SEL = 8,
    DBRIDGE_COMPONENT_SECTION = 9,
    DBRIDGE_COMPONENT_TEXT_DISPLAY = 10,
    DBRIDGE_COMPONENT_THUMBNAIL = 11,
    DBRIDGE_COMPONENT_MEDIA_GALLERY = 12,
    DBRIDGE_COMPONENT_FILE = 13,
    DBRIDGE_COMPONENT_SEPARATOR = 14,
    DBRIDGE_COMPONENT_CONTAINER = 17,
    DBRIDGE_COMPONENT_LABEL = 18,
    DBRIDGE_COMPONENT_FILE_UPLOAD = 19,
    DBRIDGE_COMPONENT_RADIO_GROUP = 21,
    DBRIDGE_COMPONENT_CHECKBOX_GRP = 22,
    DBRIDGE_COMPONENT_CHECKBOX = 23
};

enum DBridge_Embed
{
    DBridge_Embed_Invalid = 0
};

enum DBridge_Button
{
    DBridge_Button_Invalid = 0
};

enum DBridge_ActionRow
{
    DBridge_ActionRow_Invalid = 0
};

enum DBridge_SelectMenu
{
    DBridge_SelectMenu_Invalid = 0
};

enum DBridge_Modal
{
    DBridge_Modal_Invalid = 0
};

enum DBridge_Command
{
    DBridge_Command_Invalid = 0
};

enum DBridge_CommandOption
{
    DBridge_CommandOption_Invalid = 0
};

enum DBridge_V2
{
    DBridge_V2_Invalid = 0
};

enum DBridge_V2Component
{
    DBridge_V2Component_Invalid = 0
};

native DBridge_GetVersionMajor();
native DBridge_GetVersionMinor();
native DBridge_GetVersionPatch();

native DBridge_Connect(const token[]);
native DBridge_Disconnect();

native DBridge_SetDebug(bool:enabled);
native bool:DBridge_IsDebug();

native DBridge_SetStatus(DBridge_Status:status);
native DBridge_SetActivity(DBridge_ActivityType:type, const name[], const activityState[] = "", const url[] = "");
native DBridge_ClearActivity();
native DBridge_SetPresence(DBridge_Status:status, DBridge_ActivityType:activityType, const name[], const activityState[] = "", const url[] = "", bool:afk = false);

native DBridge_SendMessage(const channelId[], const message[]);
native DBridge_EditMessage(const channelId[], const messageId[], const content[]);
native DBridge_DeleteMessage(const channelId[], const messageId[]);

native DBridge_Embed:DBridge_CreateEmbed();
native DBridge_DestroyEmbed(DBridge_Embed:embed);
native DBridge_EmbedSetTitle(DBridge_Embed:embed, const title[]);
native DBridge_EmbedSetDescription(DBridge_Embed:embed, const description[]);
native DBridge_EmbedSetUrl(DBridge_Embed:embed, const url[]);
native DBridge_EmbedSetColor(DBridge_Embed:embed, color);
native DBridge_EmbedSetAuthor(DBridge_Embed:embed, const name[], const url[] = "", const iconUrl[] = "");
native DBridge_EmbedClearAuthor(DBridge_Embed:embed);
native DBridge_EmbedSetThumbnail(DBridge_Embed:embed, const url[]);
native DBridge_EmbedClearThumbnail(DBridge_Embed:embed);
native DBridge_EmbedSetImage(DBridge_Embed:embed, const url[]);
native DBridge_EmbedClearImage(DBridge_Embed:embed);
native DBridge_EmbedSetFooter(DBridge_Embed:embed, const text[], const iconUrl[] = "");
native DBridge_EmbedClearFooter(DBridge_Embed:embed);
native DBridge_EmbedAddField(DBridge_Embed:embed, const name[], const value[], bool:inlineField = false);
native DBridge_EmbedClearFields(DBridge_Embed:embed);
native DBridge_EmbedClear(DBridge_Embed:embed);
native DBridge_SendEmbed(const channelId[], DBridge_Embed:embed);

native DBridge_Button:DBridge_CreateButton();
native DBridge_DestroyButton(DBridge_Button:button);
native DBridge_ButtonSetLabel(DBridge_Button:button, const label[]);
native DBridge_ButtonSetCustomId(DBridge_Button:button, const customId[]);
native DBridge_ButtonSetUrl(DBridge_Button:button, const url[]);
native DBridge_ButtonSetEmoji(DBridge_Button:button, const emoji[]);
native DBridge_ButtonSetEmojiEx(DBridge_Button:button, const name[], const id[], bool:animated = false);
native DBridge_ButtonSetSkuId(DBridge_Button:button, const skuId[]);
native DBridge_ButtonSetComponentId(DBridge_Button:button, componentId);
native DBridge_ButtonSetStyle(DBridge_Button:button, DBridge_ButtonStyle:style);
native DBridge_ButtonSetDisabled(DBridge_Button:button, bool:disabled = false);
native DBridge_ButtonClear(DBridge_Button:button);

native DBridge_SelectMenu:DBridge_CreateSelectMenu();
native DBridge_SelectMenu:DBridge_CreateSelectMenuType(DBridge_SelectMenuType:type);
native DBridge_DestroySelectMenu(DBridge_SelectMenu:menu);
native DBridge_SelectMenuSetType(DBridge_SelectMenu:menu, DBridge_SelectMenuType:type);
native DBridge_SelectMenuSetCustomId(DBridge_SelectMenu:menu, const customId[]);
native DBridge_SelectSetPlaceholder(DBridge_SelectMenu:menu, const placeholder[]);
native DBridge_SelectMenuSetRange(DBridge_SelectMenu:menu, minValues = 1, maxValues = 1);
native DBridge_SelectMenuSetDisabled(DBridge_SelectMenu:menu, bool:disabled = false);
native DBridge_SelectMenuAddOption(DBridge_SelectMenu:menu, const label[], const value[], const description[] = "", const emoji[] = "", bool:isDefault = false);
native DBridge_SelectAddChannelType(DBridge_SelectMenu:menu, DBridge_ChannelType:channelType);

native DBridge_ActionRow:DBridge_CreateActionRow();
native DBridge_DestroyActionRow(DBridge_ActionRow:row);
native DBridge_ActionRowAddButton(DBridge_ActionRow:row, DBridge_Button:button);
native DBridge_ActionRowRemoveButton(DBridge_ActionRow:row, DBridge_Button:button);
native DBridge_ActionRowSetSelectMenu(DBridge_ActionRow:row, DBridge_SelectMenu:menu);
native DBridge_ActionRowClear(DBridge_ActionRow:row);
native DBridge_SendComponents(const channelId[], DBridge_ActionRow:row);

native DBridge_Modal:DBridge_CreateModal();
native DBridge_DestroyModal(DBridge_Modal:modal);
native DBridge_ModalSetCustomId(DBridge_Modal:modal, const customId[]);
native DBridge_ModalSetTitle(DBridge_Modal:modal, const title[]);
native DBridge_ModalAddTextInput(DBridge_Modal:modal, const customId[], const label[], DBridge_TextInputStyle:style = DBRIDGE_TEXT_INPUT_SHORT, const placeholder[] = "", const value[] = "", bool:required = true, minLength = 0, maxLength = 4000);
native DBridge_ModalAddSelectMenu(DBridge_Modal:modal, DBridge_SelectMenu:menu, const label[], const description[] = "");
native DBridge_ModalAddFileUpload(DBridge_Modal:modal, const customId[], const label[], const description[] = "", minValues = 1, maxValues = 1, bool:required = true);
native DBridge_ModalAddTextDisplay(DBridge_Modal:modal, const content[]);
native DBridge_ModalAddComponent(DBridge_Modal:modal, component);
native DBridge_ShowModal(const interactionId[], const interactionToken[], DBridge_Modal:modal);
native DBridge_ModalGetValue(const customId[], output[], size);

native DBridge_RespondInteraction(const interactionId[], const interactionToken[], const content[], bool:ephemeral = true);
native DBridge_InteractionValueCount();
native DBridge_InteractionGetValue(index, output[], size);
native DBridge_InteractionGetField(const name[], output[], size);
native DBridge_RespondAutocomplete(const interactionId[], const interactionToken[], const choicesJson[]);

native DBridge_CreateChannel(const guildId[], const name[], DBridge_ChannelType:type = DBRIDGE_CHANNEL_TEXT);
native DBridge_DeleteChannel(const channelId[]);

native DBridge_CreateRole(const guildId[], const name[], color = 0, bool:hoist = false, bool:mentionable = false);
native DBridge_DeleteRole(const guildId[], const roleId[]);
native DBridge_AddMemberRole(const guildId[], const userId[], const roleId[]);
native DBridge_RemoveMemberRole(const guildId[], const userId[], const roleId[]);

native DBridge_KickMember(const guildId[], const userId[], const reason[] = "");
native DBridge_BanMember(const guildId[], const userId[], deleteMessageSeconds = 0, const reason[] = "");
native DBridge_UnbanMember(const guildId[], const userId[], const reason[] = "");

native DBridge_SetMemberNick(const guildId[], const userId[], const nickname[]);
native DBridge_SetBotUsername(const username[]);
native DBridge_SetBotAvatar(const imageData[]);
native DBridge_SetBotBanner(const imageData[]);

native DBridge_Command:DBridge_CreateCommand(const name[], const description[]);
native DBridge_DestroyCommand(DBridge_Command:command);
native DBridge_CommandAddOption(DBridge_Command:command, DBridge_CommandOptionType:type, const name[], const description[], bool:required = false);
native DBridge_CommandOption:DBridge_CommandAddOptionEx(DBridge_Command:command, DBridge_CommandOptionType:type, const name[], const description[], bool:required = false, DBridge_CommandOption:parent = DBridge_CommandOption_Invalid);
native DBridge_CommandAddChoice(DBridge_Command:command, DBridge_CommandOption:option, const name[], const value[]);
native DBridge_CommandAddNumericChoice(DBridge_Command:command, DBridge_CommandOption:option, const name[], const value[]);
native DBridge_CommandSetAutocomplete(DBridge_Command:command, DBridge_CommandOption:option, bool:enabled = true);
native DBridge_CommandSetNumberRange(DBridge_Command:command, DBridge_CommandOption:option, Float:minValue, Float:maxValue);
native DBridge_CommandSetStringLength(DBridge_Command:command, DBridge_CommandOption:option, minLength, maxLength);
native DBridge_CommandAddChannelType(DBridge_Command:command, DBridge_CommandOption:option, DBridge_ChannelType:channelType);
native DBridge_CommandSetPermissions(DBridge_Command:command, const permissions[]);
native DBridge_CommandSetNsfw(DBridge_Command:command, bool:enabled = true);
native DBridge_CommandAddContext(DBridge_Command:command, DBridge_CommandContext:context);
native DBridge_CommandAddIntegration(DBridge_Command:command, DBridge_IntegrationType:type);

native DBridge_SetCommandGuild(const guildId[], bool:autoDeploy = true);
native DBridge_DeployCommands(const guildId[] = "");
native DBridge_ClearCommands();

native DBridge_CommandGetValue(const name[], output[], size);
native DBridge_CommandGetString(const name[], output[], size);
native DBridge_CommandGetBoolean(const name[], output[], size);
native DBridge_CommandGetInteger(const name[], output[], size);
native DBridge_CommandGetNumber(const name[], output[], size);
native DBridge_CommandGetUser(const name[], output[], size);
native DBridge_CommandGetChannel(const name[], output[], size);
native DBridge_CommandGetRole(const name[], output[], size);
native DBridge_CommandGetMentionable(const name[], output[], size);
native DBridge_CommandGetAttachment(const name[], output[], size);
native DBridge_CommandGetSubcommand(output[], size);
native DBridge_CommandGetGroup(output[], size);

native DBridge_V2:DBridge_CreateV2();
native DBridge_DestroyV2(DBridge_V2:v2);
native DBridge_V2AddText(DBridge_V2:v2, const content[]);
native DBridge_V2AddSeparator(DBridge_V2:v2, bool:divider = true, DBridge_SeparatorSpacing:spacing = DBRIDGE_SEPARATOR_SMALL);
native DBridge_V2AddContainer(DBridge_V2:v2, const content[], accentColor = -1, bool:spoiler = false);
native DBridge_V2AddSection(DBridge_V2:v2, const content[], const thumbnailUrl[]);
native DBridge_V2AddSectionButton(DBridge_V2:v2, const content[], const label[], const customId[], DBridge_ButtonStyle:style = DBRIDGE_BUTTON_PRIMARY, bool:disabled = false);
native DBridge_V2AddMedia(DBridge_V2:v2, const url[], const description[] = "", bool:spoiler = false);
native DBridge_V2AddFile(DBridge_V2:v2, const attachmentName[], bool:spoiler = false);
native DBridge_V2AddActionRow(DBridge_V2:v2, DBridge_ActionRow:row);

native DBridge_V2Component:DBridge_V2CreateContainer(DBridge_V2:v2, accentColor = -1, bool:spoiler = false);
native DBridge_V2ContainerAddText(DBridge_V2:v2, DBridge_V2Component:container, const content[]);
native DBridge_V2ContainerAddSeparator(DBridge_V2:v2, DBridge_V2Component:container, bool:divider = true, DBridge_SeparatorSpacing:spacing = DBRIDGE_SEPARATOR_SMALL);
native DBridge_V2ContainerAddActionRow(DBridge_V2:v2, DBridge_V2Component:container, DBridge_ActionRow:row);
native DBridge_V2ContainerAddMedia(DBridge_V2:v2, DBridge_V2Component:container, const url[], const description[] = "", bool:spoiler = false);

native DBridge_V2Component:DBridge_V2CreateSection(DBridge_V2:v2);
native DBridge_V2SectionAddText(DBridge_V2:v2, DBridge_V2Component:section, const content[]);
native DBridge_V2SectionSetThumbnail(DBridge_V2:v2, DBridge_V2Component:section, const url[], const description[] = "", bool:spoiler = false);
native DBridge_V2SectionSetButton(DBridge_V2:v2, DBridge_V2Component:section, const label[], const customId[], DBridge_ButtonStyle:style = DBRIDGE_BUTTON_PRIMARY, bool:disabled = false);

native DBridge_SendV2(const channelId[], DBridge_V2:v2);
native DBridge_EditV2(const channelId[], const messageId[], DBridge_V2:v2);
native DBridge_RespondV2(const interactionId[], const interactionToken[], DBridge_V2:v2, bool:ephemeral = true);

native DBridge_FetchGuild(const guildId[]);
native DBridge_FetchChannel(const channelId[]);
native DBridge_FetchRole(const guildId[], const roleId[]);
native DBridge_FetchMember(const guildId[], const userId[]);
native DBridge_FetchUser(const userId[]);

native DBridge_GetGuildName(const guildId[], output[], size);
native DBridge_GetGuildOwner(const guildId[], output[], size);
native DBridge_GetGuildMembers(const guildId[]);
native DBridge_GetGuildIcon(const guildId[], output[], size);
native DBridge_GetGuildIconUrl(const guildId[], output[], size);
native DBridge_GetGuildBanner(const guildId[], output[], size);
native DBridge_GetGuildBannerUrl(const guildId[], output[], size);
native DBridge_GetGuildDescription(const guildId[], output[], size);

native DBridge_GetChannelName(const channelId[], output[], size);
native DBridge_GetChannelType(const channelId[]);
native DBridge_GetChannelTopic(const channelId[], output[], size);
native DBridge_GetChannelParent(const channelId[], output[], size);
native DBridge_GetChannelGuild(const channelId[], output[], size);
native DBridge_GetChannelPosition(const channelId[]);
native DBridge_GetChannelNsfw(const channelId[]);
native DBridge_GetChannelSlowmode(const channelId[]);

native DBridge_GetRoleName(const guildId[], const roleId[], output[], size);
native DBridge_GetRoleColor(const guildId[], const roleId[]);
native DBridge_GetRolePosition(const guildId[], const roleId[]);
native DBridge_GetRoleHoist(const guildId[], const roleId[]);
native DBridge_GetRoleMentionable(const guildId[], const roleId[]);
native DBridge_GetRolePermissions(const guildId[], const roleId[], output[], size);
native DBridge_GetRoleManaged(const guildId[], const roleId[]);

native DBridge_GetMemberNick(const guildId[], const userId[], output[], size);
native DBridge_GetMemberName(const guildId[], const userId[], output[], size);
native DBridge_GetMemberGlobalName(const guildId[], const userId[], output[], size);
native DBridge_GetMemberAvatar(const guildId[], const userId[], output[], size);
native DBridge_GetMemberAvatarUrl(const guildId[], const userId[], output[], size);
native DBridge_GetMemberJoinedAt(const guildId[], const userId[], output[], size);
native DBridge_GetMemberRoleCount(const guildId[], const userId[]);
native DBridge_GetMemberRole(const guildId[], const userId[], index, output[], size);
native DBridge_MemberHasRole(const guildId[], const userId[], const roleId[]);

native DBridge_IsMemberBot(const guildId[], const userId[]);
native DBridge_IsGuildMember(const guildId[], const userId[]);
native DBridge_IsMemberPending(const guildId[], const userId[]);
native DBridge_IsMemberMuted(const guildId[], const userId[]);
native DBridge_IsMemberDeaf(const guildId[], const userId[]);
native DBridge_GetMemberTimeout(const guildId[], const userId[], output[], size);
native DBridge_GetMemberPremium(const guildId[], const userId[], output[], size);
native DBridge_IsGuildOwner(const guildId[], const userId[]);

native DBridge_DataState:DBridge_GetMemberBotState(const guildId[], const userId[]);
native DBridge_DataState:DBridge_GetMemberPendingState(const guildId[], const userId[]);
native DBridge_DataState:DBridge_GetMemberMutedState(const guildId[], const userId[]);
native DBridge_DataState:DBridge_GetMemberDeafState(const guildId[], const userId[]);

native bool:DBridge_IsMemberCached(const guildId[], const userId[]);

native DBridge_GetUserName(const userId[], output[], size);
native DBridge_GetUserGlobal(const userId[], output[], size);
native DBridge_GetUserGlobalName(const userId[], output[], size);
native DBridge_GetUserAvatar(const userId[], output[], size);
native DBridge_GetUserAvatarUrl(const userId[], output[], size);
native DBridge_GetUserBanner(const userId[], output[], size);
native DBridge_GetUserBannerUrl(const userId[], output[], size);
native DBridge_GetUserFlags(const userId[]);

native DBridge_IsUserBot(const userId[]);
native DBridge_IsUserSystem(const userId[]);
native DBridge_IsCurrentBot(const userId[]);

native DBridge_DataState:DBridge_GetUserBotState(const userId[]);
native DBridge_DataState:DBridge_GetUserSystemState(const userId[]);

native bool:DBridge_IsUserCached(const userId[]);

native DBridge_CreateComponent(DBridge_ComponentType:type);
native DBridge_DestroyComponent(component);
native DBridge_ComponentSetId(component, const customId[]);
native DBridge_ComponentSetLabel(component, const label[]);
native DBridge_ComponentSetDesc(component, const description[]);
native DBridge_ComponentSetContent(component, const content[]);
native DBridge_ComponentSetPlaceholder(component, const placeholder[]);
native DBridge_ComponentSetValue(component, const value[]);
native DBridge_ComponentSetUrl(component, const url[]);
native DBridge_ComponentSetEmoji(component, const emoji[]);
native DBridge_ComponentSetSku(component, const skuId[]);
native bool:DBridge_ComponentSetStyle(component, DBridge_ButtonStyle:style);
native DBridge_ComponentSetDisabled(component, bool:disabled);
native DBridge_ComponentSetRequired(component, bool:required);
native DBridge_ComponentSetRange(component, minValues, maxValues);
native DBridge_ComponentSetLength(component, minLength, maxLength);
native DBridge_ComponentSetAccent(component, accentColor);
native DBridge_ComponentSetSpoiler(component, bool:spoiler);
native DBridge_ComponentSetDivider(component, bool:divider);
native DBridge_ComponentSetSpacing(component, DBridge_SeparatorSpacing:spacing);
native DBridge_ComponentAddOption(component, const label[], const value[], const description[] = "");
native DBridge_ComponentAddOptionEx(component, const label[], const value[], const description[] = "", const emoji[] = "", bool:isDefault = false);
native DBridge_ComponentAddMedia(component, const url[], const description[] = "", bool:spoiler = false);
native DBridge_ComponentAddChanType(component, DBridge_ChannelType:type);
native DBridge_ComponentAdd(parent, child);
native DBridge_ComponentAccessory(section, child);
native DBridge_SendComponent(const channelId[], component);

native DBridge_GetDroppedEvents();
native DBridge_GetDroppedRequests();
native DBridge_GetProcessedEvents();
native DBridge_GetRateLimits();
native DBridge_GetReconnects();
native DBridge_GetHttpErrors();

forward DBridge_OnReady();

forward DBridge_OnMessageCreate(const userId[], const channelId[], const message[]);
forward DBridge_OnMessageSent(bool:success, const channelId[], const messageId[]);
forward DBridge_OnMessageEdited(bool:success, const channelId[], const messageId[]);
forward DBridge_OnMessageDeleted(bool:success, const channelId[], const messageId[]);

forward DBridge_OnGuildMemberAdd(const guildId[], const userId[]);
forward DBridge_OnGuildMemberRemove(const guildId[], const userId[]);

forward DBridge_OnEmbedSent(bool:success, const channelId[], const messageId[]);
forward DBridge_OnComponentsSent(bool:success, const channelId[], const messageId[]);

forward DBridge_OnButtonClick(const userId[], const channelId[], const customId[]);
forward DBridge_OnButtonInteraction(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[]);

forward DBridge_OnSelectMenu(const userId[], const channelId[], const customId[], const value[], const interactionId[], const interactionToken[]);
forward DBridge_OnModalSubmit(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[]);

forward DBridge_OnChannelCreated(bool:success, const guildId[], const channelId[]);
forward DBridge_OnChannelDeleted(bool:success, const guildId[], const channelId[]);

forward DBridge_OnRoleCreated(bool:success, const guildId[], const roleId[]);
forward DBridge_OnRoleDeleted(bool:success, const guildId[], const roleId[]);

forward DBridge_OnMemberRoleAdded(bool:success, const guildId[], const userId[]);
forward DBridge_OnMemberRoleRemoved(bool:success, const guildId[], const userId[]);

forward DBridge_OnMemberKicked(bool:success, const guildId[], const userId[]);
forward DBridge_OnMemberBanned(bool:success, const guildId[], const userId[]);
forward DBridge_OnMemberUnbanned(bool:success, const guildId[], const userId[]);

forward DBridge_OnMemberNickSet(bool:success, const guildId[], const userId[]);
forward DBridge_OnBotProfileSet(bool:success, const field[]);

forward DBridge_OnCommandsDeployed(bool:success, const guildId[]);
forward DBridge_OnSlashCommand(const commandName[], const userId[], const guildId[], const channelId[], const interactionId[], const interactionToken[]);
forward DBridge_OnAutocomplete(const commandName[], const userId[], const guildId[], const channelId[], const interactionId[], const interactionToken[]);

forward DBridge_OnV2Sent(bool:success, const channelId[], const messageId[]);
forward DBridge_OnV2Edited(bool:success, const channelId[], const messageId[]);

forward DBridge_OnGuildFetched(bool:success, const guildId[]);
forward DBridge_OnChannelFetched(bool:success, const channelId[]);
forward DBridge_OnRoleFetched(bool:success, const guildId[], const roleId[]);
forward DBridge_OnMemberFetched(bool:success, const guildId[], const userId[]);
forward DBridge_OnUserFetched(bool:success, const userId[]);

forward DBridge_OnInteraction(DBridge_InteractionType:type, const userId[], const guildId[], const channelId[], const key[], const interactionId[], const interactionToken[]);