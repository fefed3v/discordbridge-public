#if defined _discordbridge_included
    #endinput
#endif
#define _discordbridge_included

#pragma semicolon 1

/* =========================================================
   VERSION
========================================================= */

enum
{
    DBRIDGE_VERSION_MAJOR = 0,
    DBRIDGE_VERSION_MINOR = 0,
    DBRIDGE_VERSION_PATCH = 4
};

/* =========================================================
   STATUS
========================================================= */

enum
{
    DBRIDGE_STATUS_ONLINE = 0,
    DBRIDGE_STATUS_IDLE,
    DBRIDGE_STATUS_DND,
    DBRIDGE_STATUS_INVISIBLE,
    DBRIDGE_STATUS_OFFLINE
};

/* =========================================================
   ACTIVITY
========================================================= */

enum
{
    DBRIDGE_ACTIVITY_PLAYING = 0,
    DBRIDGE_ACTIVITY_STREAMING,
    DBRIDGE_ACTIVITY_LISTENING,
    DBRIDGE_ACTIVITY_WATCHING,
    DBRIDGE_ACTIVITY_CUSTOM,
    DBRIDGE_ACTIVITY_COMPETING
};

/* =========================================================
   BUTTON STYLES
========================================================= */

enum
{
    DBRIDGE_BUTTON_PRIMARY = 1,
    DBRIDGE_BUTTON_SECONDARY,
    DBRIDGE_BUTTON_SUCCESS,
    DBRIDGE_BUTTON_DANGER,
    DBRIDGE_BUTTON_LINK
};

/* =========================================================
   TEXT INPUT STYLES
========================================================= */

enum
{
    DBRIDGE_TEXT_INPUT_SHORT = 1,
    DBRIDGE_TEXT_INPUT_PARAGRAPH
};

/* =========================================================
   HANDLE TYPES
========================================================= */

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

/* =========================================================
   VERSION
========================================================= */

native DBridge_GetVersionMajor();
native DBridge_GetVersionMinor();
native DBridge_GetVersionPatch();

/* =========================================================
   CONNECTION
========================================================= */

native DBridge_Connect(const token[]);
native DBridge_Disconnect();

/* =========================================================
   PRESENCE
========================================================= */

native DBridge_SetStatus(status);
native DBridge_SetActivity(type, const name[], const activityState[] = "", const url[] = "");
native DBridge_ClearActivity();
native DBridge_SetPresence(status, activityType, const name[], const activityState[] = "", const url[] = "", bool:afk = false);

/* =========================================================
   MESSAGES
========================================================= */

native DBridge_SendMessage(const channelId[], const message[]);
native DBridge_EditMessage(const channelId[], const messageId[], const content[]);
native DBridge_DeleteMessage(const channelId[], const messageId[]);

/* =========================================================
   EMBEDS
========================================================= */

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

/* =========================================================
   BUTTONS
========================================================= */

native DBridge_Button:DBridge_CreateButton();
native DBridge_DestroyButton(DBridge_Button:button);
native DBridge_ButtonSetLabel(DBridge_Button:button, const label[]);
native DBridge_ButtonSetCustomId(DBridge_Button:button, const customId[]);
native DBridge_ButtonSetUrl(DBridge_Button:button, const url[]);
native DBridge_ButtonSetEmoji(DBridge_Button:button, const emoji[]);
native DBridge_ButtonSetStyle(DBridge_Button:button, style);
native DBridge_ButtonSetDisabled(DBridge_Button:button, bool:disabled = false);
native DBridge_ButtonClear(DBridge_Button:button);

/* =========================================================
   SELECT MENUS
========================================================= */

native DBridge_SelectMenu:DBridge_CreateSelectMenu();
native DBridge_DestroySelectMenu(DBridge_SelectMenu:menu);
native DBridge_SelectMenuSetCustomId(DBridge_SelectMenu:menu, const customId[]);
native DBridge_SelectSetPlaceholder(DBridge_SelectMenu:menu, const placeholder[]);
native DBridge_SelectMenuSetRange(DBridge_SelectMenu:menu, minValues = 1, maxValues = 1);
native DBridge_SelectMenuSetDisabled(DBridge_SelectMenu:menu, bool:disabled = false);
native DBridge_SelectMenuAddOption(DBridge_SelectMenu:menu, const label[], const value[], const description[] = "", const emoji[] = "", bool:isDefault = false);

/* =========================================================
   ACTION ROWS
========================================================= */

native DBridge_ActionRow:DBridge_CreateActionRow();
native DBridge_DestroyActionRow(DBridge_ActionRow:row);
native DBridge_ActionRowAddButton(DBridge_ActionRow:row, DBridge_Button:button);
native DBridge_ActionRowRemoveButton(DBridge_ActionRow:row, DBridge_Button:button);
native DBridge_ActionRowSetSelectMenu(DBridge_ActionRow:row, DBridge_SelectMenu:menu);
native DBridge_ActionRowClear(DBridge_ActionRow:row);
native DBridge_SendComponents(const channelId[], DBridge_ActionRow:row);

/* =========================================================
   MODALS
========================================================= */

native DBridge_Modal:DBridge_CreateModal();
native DBridge_DestroyModal(DBridge_Modal:modal);
native DBridge_ModalSetCustomId(DBridge_Modal:modal, const customId[]);
native DBridge_ModalSetTitle(DBridge_Modal:modal, const title[]);
native DBridge_ModalAddTextInput(DBridge_Modal:modal, const customId[], const label[], style = DBRIDGE_TEXT_INPUT_SHORT, const placeholder[] = "", const value[] = "", bool:required = true, minLength = 0, maxLength = 4000);
native DBridge_ShowModal(const interactionId[], const interactionToken[], DBridge_Modal:modal);
native DBridge_ModalGetValue(const customId[], output[], size);

/* =========================================================
   INTERACTIONS
========================================================= */

native DBridge_RespondInteraction(const interactionId[], const interactionToken[], const content[], bool:ephemeral = true);

/* =========================================================
   EVENTS - CONNECTION
========================================================= */

forward DBridge_OnReady();

/* =========================================================
   EVENTS - MESSAGES
========================================================= */

forward DBridge_OnMessageCreate(const userId[], const channelId[], const message[]);
forward DBridge_OnMessageSent(bool:success, const channelId[], const messageId[]);
forward DBridge_OnMessageEdited(bool:success, const channelId[], const messageId[]);
forward DBridge_OnMessageDeleted(bool:success, const channelId[], const messageId[]);

/* =========================================================
   EVENTS - GUILD
========================================================= */

forward DBridge_OnGuildMemberAdd(const guildId[], const userId[]);
forward DBridge_OnGuildMemberRemove(const guildId[], const userId[]);

/* =========================================================
   EVENTS - EMBEDS
========================================================= */

forward DBridge_OnEmbedSent(bool:success, const channelId[], const messageId[]);

/* =========================================================
   EVENTS - COMPONENTS
========================================================= */

forward DBridge_OnComponentsSent(bool:success, const channelId[], const messageId[]);

/* =========================================================
   EVENTS - BUTTONS
========================================================= */

forward DBridge_OnButtonClick(const userId[], const channelId[], const customId[]);
forward DBridge_OnButtonInteraction(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[]);

/* =========================================================
   EVENTS - SELECT MENUS
========================================================= */

forward DBridge_OnSelectMenu(const userId[], const channelId[], const customId[], const value[], const interactionId[], const interactionToken[]);

/* =========================================================
   EVENTS - MODALS
========================================================= */

forward DBridge_OnModalSubmit(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[]);