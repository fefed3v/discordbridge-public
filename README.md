# DiscordBridge

**DiscordBridge** é um plugin desenvolvido em **C++** para integrar servidores **SA-MP** com o Discord através de uma API simples para **Pawn**.

O objetivo do projeto é permitir que gamemodes e filterscripts utilizem recursos do Discord diretamente pelo Pawn, sem precisar implementar manualmente Gateway, HTTP, WebSocket, REST API, Components ou tratamento de Interactions do Discord.

> DiscordBridge ainda está em desenvolvimento. A API pode sofrer alterações durante as versões `0.x.x`.

---

# Versão atual

```text
DiscordBridge v0.0.9
```

A versão `0.0.9` representa uma grande atualização estrutural do DiscordBridge.

Entre as principais mudanças estão:

- Novo sistema global de Interactions
- Interactions compartilhadas entre Components tradicionais e Components V2
- Buttons tradicionais expandidos
- Premium Buttons
- Link Buttons
- Emojis Unicode e personalizados
- Component IDs
- Select Menu integrado ao sistema global
- Modal integrado ao sistema global
- Getters globais de valores de Select Menu
- Getters globais de campos de Modal
- Components V2 expandidos
- Melhor organização interna
- Pasta `src/discord` reorganizada por responsabilidade
- Melhorias de performance
- Filas limitadas
- Proteção contra flood
- Controle de eventos por tick
- Validações adicionais
- Métricas internas
- Melhor controle de respostas de Interactions

---

# Principais recursos

Atualmente o DiscordBridge possui suporte para:

- Conexão com bots do Discord
- Discord Gateway
- REST API do Discord
- WebSocket
- Presence
- Status
- Activities
- Envio de mensagens
- Edição de mensagens
- Exclusão de mensagens
- Recebimento de mensagens
- Embeds
- Slash Commands
- Subcommands
- Subcommand Groups
- Command Options
- Choices
- Numeric Choices
- Autocomplete
- Buttons tradicionais
- Premium Buttons
- Link Buttons
- Emojis em Buttons
- Select Menus tradicionais
- Modals tradicionais
- Text Inputs
- Components V2
- Containers
- Sections
- Text Displays
- Thumbnails
- Media Gallery
- Separators
- Labels
- File Components
- File Upload Components
- Radio Groups
- Checkbox Groups
- Checkboxes
- User Select
- Role Select
- Mentionable Select
- Channel Select
- Interactions globais
- Valores globais de Select Menu
- Campos globais de Modal
- Respostas Ephemeral
- Consulta de Guild
- Consulta de Channel
- Consulta de Role
- Consulta de Member
- Consulta de User
- Gerenciamento de canais
- Gerenciamento de cargos
- Gerenciamento de membros
- Kick
- Ban
- Unban
- Eventos do Gateway
- Callbacks Pawn
- Processamento assíncrono
- Filas limitadas
- Proteção contra flood
- Controle de eventos por tick
- Validação de Components
- Monitoramento interno de eventos descartados

> O componente de File Upload existe na API de Components V2. Upload binário multipart completo ainda faz parte das funcionalidades em desenvolvimento.

---

# Requisitos

Para utilizar o plugin você precisa de:

- Servidor SA-MP
- Pawn
- Bot criado no Discord Developer Portal
- Token do bot
- `DiscordBridge.dll`
- `discordbridge.inc`

A versão pública principal atualmente utiliza:

```text
Windows x86 / Win32
```

> Compatibilidade adicional com open.mp e Linux continuará sendo aprimorada durante o desenvolvimento.

---

# Instalação

Coloque:

```text
DiscordBridge.dll ou DiscordBridge.so
```

dentro da pasta:

```text
plugins/
```

Coloque:

```text
discordbridge.inc
```

dentro de:

```text
pawno/include/
```

ou no diretório de includes utilizado pelo seu compilador Pawn.

Depois adicione no `server.cfg`:

```text
plugins DiscordBridge
```

Caso utilize outros plugins:

```text
plugins streamer sscanf DiscordBridge
```

No seu gamemode:

```pawn
#include <a_samp>
#include <discordbridge>
```

---

# Configurando o bot

Crie uma aplicação através do Discord Developer Portal e adicione um Bot.

Defina seus IDs no gamemode:

```pawn
#define DISCORD_TOKEN "SEU_TOKEN"
#define DISCORD_GUILD "ID_DA_GUILD"
#define DISCORD_CHANNEL "ID_DO_CANAL"
```

> Nunca publique o token real do seu bot no GitHub ou em qualquer outro local público.

Caso um token seja exposto, regenere-o imediatamente através do Discord Developer Portal.

---

# Conectando ao Discord

```pawn
public OnGameModeInit()
{
    if (!DBridge_Connect(DISCORD_TOKEN))
    {
        print("[DiscordBridge]: Falha ao conectar o bot.");
        return 1;
    }

    print("[DiscordBridge]: Conexao solicitada.");
    return 1;
}
```

Quando o bot estiver conectado:

```pawn
public DBridge_OnReady()
{
    print("[DiscordBridge]: Bot conectado ao Discord.");
    return 1;
}
```

Ao desligar o servidor:

```pawn
public OnGameModeExit()
{
    DBridge_Disconnect();
    return 1;
}
```

---

# Versão

É possível consultar a versão diretamente pelo Pawn:

```pawn
printf("DiscordBridge v%d.%d.%d", DBridge_GetVersionMajor(), DBridge_GetVersionMinor(), DBridge_GetVersionPatch());
```

Versão atual:

```text
0.0.9
```

---

# Presence

Status disponíveis:

```pawn
DBRIDGE_STATUS_ONLINE
DBRIDGE_STATUS_IDLE
DBRIDGE_STATUS_DND
DBRIDGE_STATUS_INVISIBLE
DBRIDGE_STATUS_OFFLINE
```

Exemplo:

```pawn
DBridge_SetStatus(DBRIDGE_STATUS_ONLINE);
```

---

# Activity

Tipos disponíveis:

```pawn
DBRIDGE_ACTIVITY_PLAYING
DBRIDGE_ACTIVITY_STREAMING
DBRIDGE_ACTIVITY_LISTENING
DBRIDGE_ACTIVITY_WATCHING
DBRIDGE_ACTIVITY_CUSTOM
DBRIDGE_ACTIVITY_COMPETING
```

Exemplo:

```pawn
DBridge_SetActivity(DBRIDGE_ACTIVITY_PLAYING, "SA-MP");
```

Presence completa:

```pawn
DBridge_SetPresence(DBRIDGE_STATUS_ONLINE, DBRIDGE_ACTIVITY_PLAYING, "Meu Servidor");
```

Remover atividade:

```pawn
DBridge_ClearActivity();
```

---

# Mensagens

Enviar:

```pawn
DBridge_SendMessage(DISCORD_CHANNEL, "Servidor iniciado!");
```

Callback:

```pawn
public DBridge_OnMessageSent(bool:success, const channelId[], const messageId[])
{
    printf("[DiscordBridge]: Message | Success: %d | Channel: %s | Message: %s", success, channelId, messageId);
    return 1;
}
```

Editar:

```pawn
DBridge_EditMessage(channelId, messageId, "Nova mensagem");
```

Excluir:

```pawn
DBridge_DeleteMessage(channelId, messageId);
```

---

# Recebendo mensagens

```pawn
public DBridge_OnMessageCreate(const userId[], const channelId[], const message[])
{
    printf("Usuario: %s", userId);
    printf("Canal: %s", channelId);
    printf("Mensagem: %s", message);
    return 1;
}
```

---

# Embeds

O sistema tradicional de Embeds continua disponível.

```pawn
new DBridge_Embed:embed = DBridge_CreateEmbed();

if (embed == DBridge_Embed_Invalid)
{
    return 1;
}

DBridge_EmbedSetTitle(embed, "DiscordBridge");
DBridge_EmbedSetDescription(embed, "DiscordBridge v0.0.9");
DBridge_EmbedSetColor(embed, 0x5865F2);
DBridge_EmbedSetFooter(embed, "DiscordBridge");
DBridge_EmbedAddField(embed, "Versao", "v0.0.9", true);
DBridge_EmbedAddField(embed, "Status", "Online", true);

DBridge_SendEmbed(DISCORD_CHANNEL, embed);
DBridge_DestroyEmbed(embed);
```

Também estão disponíveis:

```text
Author
Footer
Thumbnail
Image
Fields
URL
Color
```

Embeds são conteúdos de mensagem e não geram Discord Interactions por conta própria.

---

# Slash Commands

Defina a Guild:

```pawn
DBridge_SetCommandGuild(DISCORD_GUILD, true);
```

Crie um comando:

```pawn
new DBridge_Command:command = DBridge_CreateCommand("status", "Mostra o status do servidor.");
```

Adicione opções:

```pawn
DBridge_CommandAddOption(command, DBRIDGE_OPTION_USER, "usuario", "Usuario do Discord", true);
```

Deploy:

```pawn
DBridge_DeployCommands(DISCORD_GUILD);
```

---

# Command Options

O DiscordBridge suporta:

```pawn
DBRIDGE_OPTION_SUB_COMMAND
DBRIDGE_OPTION_SUBCMD_GROUP
DBRIDGE_OPTION_STRING
DBRIDGE_OPTION_INTEGER
DBRIDGE_OPTION_BOOLEAN
DBRIDGE_OPTION_USER
DBRIDGE_OPTION_CHANNEL
DBRIDGE_OPTION_ROLE
DBRIDGE_OPTION_MENTIONABLE
DBRIDGE_OPTION_NUMBER
DBRIDGE_OPTION_ATTACHMENT
```

Também existe suporte para:

- Choices
- Numeric Choices
- Autocomplete
- Numeric Range
- String Length
- Channel Types
- Permissions
- NSFW
- Command Contexts
- Integration Types

---

# Components tradicionais

O DiscordBridge mantém uma API tradicional para:

```text
Buttons
Action Rows
Select Menus
Modals
Text Inputs
Embeds
```

Essas APIs continuam disponíveis independentemente do Components V2.

A partir da versão `0.0.9`, as Interactions dos componentes tradicionais podem utilizar o mesmo callback global usado pelo Components V2.

---

# Buttons tradicionais

Criando uma Action Row:

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
```

Criando um Button:

```pawn
new DBridge_Button:button = DBridge_CreateButton();
```

Exemplo completo:

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
new DBridge_Button:button = DBridge_CreateButton();

DBridge_ButtonSetCustomId(button, "server_status");
DBridge_ButtonSetLabel(button, "Status");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_SUCCESS);
DBridge_ButtonSetEmoji(button, "✅");
DBridge_ButtonSetComponentId(button, 1);

DBridge_ActionRowAddButton(row, button);
DBridge_SendComponents(DISCORD_CHANNEL, row);

DBridge_DestroyButton(button);
DBridge_DestroyActionRow(row);
```

---

# Button Styles

```pawn
DBRIDGE_BUTTON_PRIMARY
DBRIDGE_BUTTON_SECONDARY
DBRIDGE_BUTTON_SUCCESS
DBRIDGE_BUTTON_DANGER
DBRIDGE_BUTTON_LINK
DBRIDGE_BUTTON_PREMIUM
```

---

# Button Primary

```pawn
DBridge_ButtonSetCustomId(button, "primary");
DBridge_ButtonSetLabel(button, "Primary");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_PRIMARY);
```

---

# Button Secondary

```pawn
DBridge_ButtonSetCustomId(button, "secondary");
DBridge_ButtonSetLabel(button, "Secondary");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_SECONDARY);
```

---

# Button Success

```pawn
DBridge_ButtonSetCustomId(button, "success");
DBridge_ButtonSetLabel(button, "Success");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_SUCCESS);
```

---

# Button Danger

```pawn
DBridge_ButtonSetCustomId(button, "danger");
DBridge_ButtonSetLabel(button, "Danger");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_DANGER);
```

---

# Link Button

Buttons de Link utilizam uma URL em vez de `custom_id`.

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
new DBridge_Button:button = DBridge_CreateButton();

DBridge_ButtonSetLabel(button, "Discord");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_LINK);
DBridge_ButtonSetUrl(button, "https://discord.com/");
DBridge_ButtonSetEmoji(button, "🔗");

DBridge_ActionRowAddButton(row, button);
DBridge_SendComponents(DISCORD_CHANNEL, row);

DBridge_DestroyButton(button);
DBridge_DestroyActionRow(row);
```

---

# Premium Button

Premium Buttons utilizam um SKU.

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
new DBridge_Button:button = DBridge_CreateButton();

DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_PREMIUM);
DBridge_ButtonSetSkuId(button, "ID_DO_SKU");

DBridge_ActionRowAddButton(row, button);
DBridge_SendComponents(DISCORD_CHANNEL, row);

DBridge_DestroyButton(button);
DBridge_DestroyActionRow(row);
```

---

# Emoji em Buttons

Emoji Unicode:

```pawn
DBridge_ButtonSetEmoji(button, "✅");
```

Emoji personalizado:

```pawn
DBridge_ButtonSetEmojiEx(button, "discordbridge", "ID_DO_EMOJI", false);
```

Emoji personalizado animado:

```pawn
DBridge_ButtonSetEmojiEx(button, "discordbridge", "ID_DO_EMOJI", true);
```

---

# Disabled Button

```pawn
DBridge_ButtonSetDisabled(button, true);
```

---

# Component ID em Buttons

O ID numérico do componente pode ser definido separadamente do `custom_id`.

```pawn
DBridge_ButtonSetComponentId(button, 10);
```

---

# API de Buttons tradicionais

Principais funções:

```text
DBridge_CreateButton
DBridge_DestroyButton
DBridge_ButtonSetLabel
DBridge_ButtonSetCustomId
DBridge_ButtonSetUrl
DBridge_ButtonSetEmoji
DBridge_ButtonSetEmojiEx
DBridge_ButtonSetStyle
DBridge_ButtonSetDisabled
DBridge_ButtonSetSkuId
DBridge_ButtonSetComponentId
DBridge_CreateActionRow
DBridge_DestroyActionRow
DBridge_ActionRowAddButton
DBridge_SendComponents
```

---

# Select Menu tradicional

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
new DBridge_SelectMenu:select = DBridge_CreateSelectMenu();

DBridge_SelectMenuSetCustomId(select, "server_select");
DBridge_SelectSetPlaceholder(select, "Escolha uma opcao");
DBridge_SelectMenuSetRange(select, 1, 1);

DBridge_SelectMenuAddOption(select, "Status", "status", "Ver status do servidor");
DBridge_SelectMenuAddOption(select, "Players", "players", "Ver jogadores online");

DBridge_ActionRowSetSelectMenu(row, select);
DBridge_SendComponents(DISCORD_CHANNEL, row);

DBridge_DestroySelectMenu(select);
DBridge_DestroyActionRow(row);
```

O nome `DBridge_SelectSetPlaceholder` é propositalmente reduzido para permanecer dentro do limite de símbolos do Pawn.

---

# Modal tradicional

```pawn
new DBridge_Modal:modal = DBridge_CreateModal();

DBridge_ModalSetCustomId(modal, "register_modal");
DBridge_ModalSetTitle(modal, "Cadastro");

DBridge_ModalAddTextInput(modal, "nickname", "Nickname", DBRIDGE_TEXT_INPUT_SHORT, "Digite seu nickname", "", true, 3, 24);

DBridge_ShowModal(interactionId, interactionToken, modal);
DBridge_DestroyModal(modal);
```

Text Input em formato de parágrafo:

```pawn
DBridge_ModalAddTextInput(modal, "message", "Mensagem", DBRIDGE_TEXT_INPUT_PARAGRAPH, "Digite sua mensagem", "", true, 1, 500);
```

---

# Global Interactions

A versão `0.0.9` introduz um sistema global de Interactions.

O callback principal é:

```pawn
DBridge_OnInteraction()
```

Ele pode receber Interactions originadas tanto dos componentes tradicionais quanto do Components V2.

```pawn
public DBridge_OnInteraction(DBridge_InteractionType:type, const userId[], const guildId[], const channelId[], const key[], const interactionId[], const interactionToken[])
{
    switch (type)
    {
        case DBRIDGE_INTERACTION_COMMAND:
        {
            printf("Command: %s", key);
        }

        case DBRIDGE_INTERACTION_BUTTON:
        {
            printf("Button: %s", key);
        }

        case DBRIDGE_INTERACTION_SELECT:
        {
            printf("Select: %s", key);
        }

        case DBRIDGE_INTERACTION_MODAL:
        {
            printf("Modal: %s", key);
        }

        case DBRIDGE_INTERACTION_AUTOCOMP:
        {
            printf("Autocomplete: %s", key);
        }
    }

    return 1;
}
```

---

# Tipos de Interaction

```pawn
DBRIDGE_INTERACTION_UNKNOWN
DBRIDGE_INTERACTION_COMMAND
DBRIDGE_INTERACTION_BUTTON
DBRIDGE_INTERACTION_SELECT
DBRIDGE_INTERACTION_MODAL
DBRIDGE_INTERACTION_AUTOCOMP
```

---

# Button Interaction

Um Button tradicional:

```pawn
DBridge_ButtonSetCustomId(button, "server_status");
```

pode ser tratado diretamente pelo callback global:

```pawn
case DBRIDGE_INTERACTION_BUTTON:
{
    if (!strcmp(key, "server_status", true))
    {
        DBridge_RespondInteraction(interactionId, interactionToken, "Servidor online.", true);
        return 1;
    }
}
```

O mesmo callback também pode receber Buttons criados através do Components V2.

---

# Select Interaction

Os valores selecionados podem ser acessados diretamente através do contexto da Interaction atual.

Quantidade de valores:

```pawn
new count = DBridge_InteractionValueCount();
```

Obtendo um valor:

```pawn
new value[64];
DBridge_InteractionGetValue(0, value, sizeof value);
```

Exemplo:

```pawn
case DBRIDGE_INTERACTION_SELECT:
{
    new count = DBridge_InteractionValueCount();

    for (new i = 0; i < count; i++)
    {
        new value[64];

        DBridge_InteractionGetValue(i, value, sizeof value);

        printf("Value: %s", value);
    }
}
```

Isso permite trabalhar com Select Menus que possuem um ou vários valores.

---

# Modal Interaction

Campos enviados através de um Modal podem ser acessados através do sistema global.

```pawn
case DBRIDGE_INTERACTION_MODAL:
{
    new nickname[32];
    new message[512];

    DBridge_InteractionGetField("nickname", nickname, sizeof nickname);
    DBridge_InteractionGetField("message", message, sizeof message);

    printf("Nickname: %s", nickname);
    printf("Message: %s", message);
}
```

---

# Interaction Context API

```text
DBridge_InteractionValueCount
DBridge_InteractionGetValue
DBridge_InteractionGetField
```

Essas funções utilizam os dados da Interaction que está sendo processada atualmente.

---

# Respondendo Interactions

Resposta privada:

```pawn
DBridge_RespondInteraction(interactionId, interactionToken, "Somente voce pode ver isso.", true);
```

Resposta pública:

```pawn
DBridge_RespondInteraction(interactionId, interactionToken, "Mensagem publica.", false);
```

---

# Compatibilidade com callbacks antigos

Callbacks específicos continuam disponíveis para compatibilidade com códigos anteriores.

Entre eles:

```text
DBridge_OnButtonClick
DBridge_OnButtonInteraction
DBridge_OnSelectMenu
DBridge_OnModalSubmit
DBridge_OnSlashCommand
DBridge_OnAutocomplete
```

Para novos projetos, o recomendado é utilizar:

```pawn
DBridge_OnInteraction()
```

Quando o callback global está disponível no mesmo AMX, o DiscordBridge evita executar também o callback tradicional correspondente para a mesma Interaction.

Isso reduz processamento duplicado e evita tentativas de responder duas vezes à mesma Interaction.

---

# Components V2

A partir da versão `0.0.9`, o DiscordBridge possui uma API global para construção de Components V2.

A base da API é:

```pawn
DBridge_CreateComponent()
DBridge_ComponentAdd()
DBridge_DestroyComponent()
```

Isso permite trabalhar com vários componentes através da mesma arquitetura.

---

# Tipos de Components V2

```pawn
DBRIDGE_COMPONENT_ACTION_ROW
DBRIDGE_COMPONENT_BUTTON
DBRIDGE_COMPONENT_STRING_SELECT
DBRIDGE_COMPONENT_TEXT_INPUT
DBRIDGE_COMPONENT_USER_SELECT
DBRIDGE_COMPONENT_ROLE_SELECT
DBRIDGE_COMPONENT_MENTION_SEL
DBRIDGE_COMPONENT_CHANNEL_SEL
DBRIDGE_COMPONENT_SECTION
DBRIDGE_COMPONENT_TEXT_DISPLAY
DBRIDGE_COMPONENT_THUMBNAIL
DBRIDGE_COMPONENT_MEDIA_GALLERY
DBRIDGE_COMPONENT_FILE
DBRIDGE_COMPONENT_SEPARATOR
DBRIDGE_COMPONENT_CONTAINER
DBRIDGE_COMPONENT_LABEL
DBRIDGE_COMPONENT_FILE_UPLOAD
DBRIDGE_COMPONENT_RADIO_GROUP
DBRIDGE_COMPONENT_CHECKBOX_GRP
DBRIDGE_COMPONENT_CHECKBOX
```

---

# Criando Components V2

Exemplo simples:

```pawn
new container = DBridge_CreateComponent(DBRIDGE_COMPONENT_CONTAINER);
new title = DBridge_CreateComponent(DBRIDGE_COMPONENT_TEXT_DISPLAY);

DBridge_ComponentSetContent(title, "# DiscordBridge v0.0.9");

DBridge_ComponentAdd(container, title);
DBridge_SendComponent(DISCORD_CHANNEL, container);

DBridge_DestroyComponent(title);
DBridge_DestroyComponent(container);
```

---

# Button V2

```pawn
new row = DBridge_CreateComponent(DBRIDGE_COMPONENT_ACTION_ROW);
new button = DBridge_CreateComponent(DBRIDGE_COMPONENT_BUTTON);

DBridge_ComponentSetId(button, "server_status");
DBridge_ComponentSetLabel(button, "Status");
DBridge_ComponentSetStyle(button, DBRIDGE_BUTTON_SUCCESS);

DBridge_ComponentAdd(row, button);
```

Os mesmos estilos utilizados pelos Buttons tradicionais estão disponíveis:

```pawn
DBRIDGE_BUTTON_PRIMARY
DBRIDGE_BUTTON_SECONDARY
DBRIDGE_BUTTON_SUCCESS
DBRIDGE_BUTTON_DANGER
DBRIDGE_BUTTON_LINK
DBRIDGE_BUTTON_PREMIUM
```

---

# Select Menu V2

```pawn
new row = DBridge_CreateComponent(DBRIDGE_COMPONENT_ACTION_ROW);
new select = DBridge_CreateComponent(DBRIDGE_COMPONENT_STRING_SELECT);

DBridge_ComponentSetId(select, "server_select");
DBridge_ComponentSetPlaceholder(select, "Escolha uma opcao");
DBridge_ComponentSetRange(select, 1, 1);

DBridge_ComponentAddOptionEx(select, "Status", "status", "Ver status do servidor", "", false);
DBridge_ComponentAddOptionEx(select, "Players", "players", "Ver jogadores online", "", false);

DBridge_ComponentAdd(row, select);
```

Tipos disponíveis:

```text
String Select
User Select
Role Select
Mentionable Select
Channel Select
```

---

# Container

```pawn
new container = DBridge_CreateComponent(DBRIDGE_COMPONENT_CONTAINER);

DBridge_ComponentSetAccent(container, 0x5865F2);
DBridge_ComponentSetSpoiler(container, false);
```

Componentes podem ser adicionados através de:

```pawn
DBridge_ComponentAdd(container, component);
```

---

# Section

```pawn
new section = DBridge_CreateComponent(DBRIDGE_COMPONENT_SECTION);
new text = DBridge_CreateComponent(DBRIDGE_COMPONENT_TEXT_DISPLAY);
new thumbnail = DBridge_CreateComponent(DBRIDGE_COMPONENT_THUMBNAIL);

DBridge_ComponentSetContent(text, "Servidor online.");
DBridge_ComponentSetUrl(thumbnail, "https://example.com/image.png");

DBridge_ComponentAdd(section, text);
DBridge_ComponentAccessory(section, thumbnail);
```

---

# Text Display

```pawn
new text = DBridge_CreateComponent(DBRIDGE_COMPONENT_TEXT_DISPLAY);

DBridge_ComponentSetContent(text, "# DiscordBridge\nServidor online.");
```

---

# Separator

```pawn
new separator = DBridge_CreateComponent(DBRIDGE_COMPONENT_SEPARATOR);

DBridge_ComponentSetDivider(separator, true);
DBridge_ComponentSetSpacing(separator, DBRIDGE_SEPARATOR_SMALL);
```

---

# Thumbnail

```pawn
new thumbnail = DBridge_CreateComponent(DBRIDGE_COMPONENT_THUMBNAIL);

DBridge_ComponentSetUrl(thumbnail, "https://example.com/image.png");
DBridge_ComponentSetDesc(thumbnail, "DiscordBridge");
DBridge_ComponentSetSpoiler(thumbnail, false);
```

---

# Media Gallery

```pawn
new gallery = DBridge_CreateComponent(DBRIDGE_COMPONENT_MEDIA_GALLERY);

DBridge_ComponentAddMedia(gallery, "https://example.com/image.png", "DiscordBridge", false);
```

---

# Modals com Components V2

```pawn
new DBridge_Modal:modal = DBridge_CreateModal();
new label = DBridge_CreateComponent(DBRIDGE_COMPONENT_LABEL);
new input = DBridge_CreateComponent(DBRIDGE_COMPONENT_TEXT_INPUT);

DBridge_ModalSetCustomId(modal, "register_modal");
DBridge_ModalSetTitle(modal, "Cadastro");

DBridge_ComponentSetLabel(label, "Nickname");
DBridge_ComponentSetDesc(label, "Digite seu nickname.");

DBridge_ComponentSetId(input, "nickname");
DBridge_ComponentSetPlaceholder(input, "Digite seu nickname");
DBridge_ComponentSetLength(input, 3, 24);
DBridge_ComponentSetRequired(input, true);

DBridge_ComponentAdd(label, input);
DBridge_ModalAddComponent(modal, label);

DBridge_ShowModal(interactionId, interactionToken, modal);

DBridge_DestroyComponent(input);
DBridge_DestroyComponent(label);
DBridge_DestroyModal(modal);
```

---

# Radio Group

```pawn
new radio = DBridge_CreateComponent(DBRIDGE_COMPONENT_RADIO_GROUP);

DBridge_ComponentSetId(radio, "server_type");

DBridge_ComponentAddOptionEx(radio, "SA-MP", "samp", "Servidor SA-MP", "", true);
DBridge_ComponentAddOptionEx(radio, "open.mp", "openmp", "Servidor open.mp", "", false);
```

---

# Checkbox

```pawn
new checkbox = DBridge_CreateComponent(DBRIDGE_COMPONENT_CHECKBOX);

DBridge_ComponentSetId(checkbox, "confirm");
DBridge_ComponentSetLabel(checkbox, "Confirmar");
DBridge_ComponentSetRequired(checkbox, true);
```

---

# API Components V2

Principais funções:

```text
DBridge_CreateComponent
DBridge_DestroyComponent
DBridge_ComponentSetId
DBridge_ComponentSetLabel
DBridge_ComponentSetContent
DBridge_ComponentSetPlaceholder
DBridge_ComponentSetStyle
DBridge_ComponentSetDisabled
DBridge_ComponentSetDesc
DBridge_ComponentSetValue
DBridge_ComponentSetUrl
DBridge_ComponentSetEmoji
DBridge_ComponentSetSku
DBridge_ComponentSetRequired
DBridge_ComponentSetRange
DBridge_ComponentSetLength
DBridge_ComponentSetAccent
DBridge_ComponentSetSpoiler
DBridge_ComponentSetDivider
DBridge_ComponentSetSpacing
DBridge_ComponentAddOption
DBridge_ComponentAddOptionEx
DBridge_ComponentAddMedia
DBridge_ComponentAddChanType
DBridge_ComponentAdd
DBridge_ComponentAccessory
DBridge_SendComponent
DBridge_ModalAddComponent
```

---

# Discord Data

As funções `Fetch` realizam consultas assíncronas através da API do Discord.

---

# Guild

```pawn
DBridge_FetchGuild(DISCORD_GUILD);
```

```pawn
public DBridge_OnGuildFetched(bool:success, const guildId[])
{
    if (!success)
    {
        return 1;
    }

    new name[128];
    new ownerId[32];

    DBridge_GetGuildName(guildId, name, sizeof name);
    DBridge_GetGuildOwner(guildId, ownerId, sizeof ownerId);

    printf("Guild: %s | Owner: %s", name, ownerId);
    return 1;
}
```

---

# Channel

```pawn
DBridge_FetchChannel(DISCORD_CHANNEL);
```

```pawn
public DBridge_OnChannelFetched(bool:success, const channelId[])
{
    if (!success)
    {
        return 1;
    }

    new name[128];

    DBridge_GetChannelName(channelId, name, sizeof name);

    printf("Channel: %s", name);
    return 1;
}
```

---

# Role

```pawn
DBridge_FetchRole(DISCORD_GUILD, roleId);
```

---

# Member

```pawn
DBridge_FetchMember(DISCORD_GUILD, userId);
```

Verificar se possui um cargo:

```pawn
if (DBridge_MemberHasRole(DISCORD_GUILD, userId, roleId))
{
    print("O membro possui o cargo.");
}
```

---

# User

```pawn
DBridge_FetchUser(userId);
```

Dados disponíveis incluem:

```text
Username
Global Name
Avatar
Avatar URL
Bot
```

---

# Gerenciamento de canais

Criar:

```pawn
DBridge_CreateChannel(DISCORD_GUILD, "novo-canal", DBRIDGE_CHANNEL_TEXT);
```

Excluir:

```pawn
DBridge_DeleteChannel(channelId);
```

---

# Gerenciamento de cargos

Criar:

```pawn
DBridge_CreateRole(DISCORD_GUILD, "Administrador", 0x5865F2, true, true);
```

Excluir:

```pawn
DBridge_DeleteRole(DISCORD_GUILD, roleId);
```

Adicionar cargo:

```pawn
DBridge_AddMemberRole(DISCORD_GUILD, userId, roleId);
```

Remover cargo:

```pawn
DBridge_RemoveMemberRole(DISCORD_GUILD, userId, roleId);
```

---

# Moderação

Kick:

```pawn
DBridge_KickMember(DISCORD_GUILD, userId, "Motivo");
```

Ban:

```pawn
DBridge_BanMember(DISCORD_GUILD, userId, 0, "Motivo");
```

Unban:

```pawn
DBridge_UnbanMember(DISCORD_GUILD, userId, "Motivo");
```

---

# Performance

A versão `0.0.9` adiciona diversas melhorias internas para evitar travamentos durante grandes volumes de eventos.

Entre elas:

- Filas com limites
- Limite de eventos processados por tick
- Priorização de Interactions
- Proteção contra crescimento ilimitado das filas
- Proteção básica contra spam
- Controle de requisições
- Melhor distribuição do processamento assíncrono
- Contadores internos de eventos processados e descartados

Essas mudanças ajudam a impedir que grandes picos de atividade no Discord afetem diretamente o desempenho do servidor SA-MP.

---

# Anti-Abuse

O DiscordBridge possui mecanismos internos de proteção contra excesso de eventos como:

```text
Button Spam
Select Spam
Modal Spam
Slash Command Spam
Autocomplete Flood
```

Além disso, as filas internas possuem limites para evitar crescimento excessivo de memória.

---

# Métricas

Algumas informações internas podem ser consultadas através do Pawn:

```pawn
DBridge_GetDroppedEvents();
DBridge_GetDroppedRequests();
DBridge_GetProcessedEvents();
```

Essas funções podem ser utilizadas para diagnosticar situações de sobrecarga.

---

# Gerenciamento de Handles

Sempre destrua objetos que não serão mais utilizados.

Components V2:

```pawn
DBridge_DestroyComponent(component);
```

Buttons tradicionais:

```pawn
DBridge_DestroyButton(button);
```

Action Rows:

```pawn
DBridge_DestroyActionRow(row);
```

Select Menus:

```pawn
DBridge_DestroySelectMenu(select);
```

Modals:

```pawn
DBridge_DestroyModal(modal);
```

Commands:

```pawn
DBridge_DestroyCommand(command);
```

Embeds:

```pawn
DBridge_DestroyEmbed(embed);
```

Isso evita o acúmulo desnecessário de objetos durante a execução do servidor.

---

# API de Commands

```text
DBridge_CreateCommand
DBridge_DestroyCommand
DBridge_ClearCommands
DBridge_CommandAddOption
DBridge_CommandAddOptionEx
DBridge_CommandAddChoice
DBridge_CommandAddNumericChoice
DBridge_CommandSetAutocomplete
DBridge_CommandSetNumberRange
DBridge_CommandSetStringLength
DBridge_CommandAddChannelType
DBridge_CommandSetPermissions
DBridge_CommandSetNsfw
DBridge_CommandAddContext
DBridge_CommandAddIntegration
DBridge_SetCommandGuild
DBridge_DeployCommands
DBridge_CommandGetValue
DBridge_CommandGetString
DBridge_CommandGetBoolean
DBridge_CommandGetInteger
DBridge_CommandGetNumber
DBridge_CommandGetUser
DBridge_CommandGetChannel
DBridge_CommandGetRole
DBridge_CommandGetMentionable
DBridge_CommandGetAttachment
DBridge_CommandGetSubcommand
DBridge_CommandGetGroup
```

---

# Callbacks principais

```text
DBridge_OnReady
DBridge_OnInteraction
DBridge_OnMessageCreate
DBridge_OnMessageSent
DBridge_OnMessageEdited
DBridge_OnMessageDeleted
DBridge_OnGuildMemberAdd
DBridge_OnGuildMemberRemove
DBridge_OnGuildFetched
DBridge_OnChannelFetched
DBridge_OnRoleFetched
DBridge_OnMemberFetched
DBridge_OnUserFetched
DBridge_OnCommandsDeployed
DBridge_OnEmbedSent
```

Callbacks tradicionais adicionais continuam disponíveis para compatibilidade.

---

# Segurança

Nunca publique:

- Token do bot
- Senhas
- Credenciais
- Chaves privadas
- Dados de banco de dados
- Arquivos `.env`
- Tokens de APIs

Caso algum token seja publicado acidentalmente, regenere-o imediatamente.

---

# Estado do projeto

DiscordBridge continua em desenvolvimento.

Versão atual:

```text
v0.0.9
```

Durante as versões `0.x.x`, mudanças na API ainda podem ocorrer.

---

# Roadmap

Algumas funcionalidades planejadas para versões futuras:

- Melhor compatibilidade com open.mp
- Melhorias na versão Linux
- Threads
- Webhooks
- Reactions
- Attachments completos
- Upload multipart
- Melhor tratamento de Rate Limits
- Melhor tratamento de erros
- Reconexão ainda mais robusta
- Mais ferramentas de diagnóstico
- Testes automatizados
- Expansão das APIs de gerenciamento do Discord
- Mais getters para Interactions
- Melhorias no sistema de respostas de Interactions
- Expansão dos Components V2

---

# Observações

O **DiscordBridge** ainda está em desenvolvimento e pode apresentar bugs ou comportamentos inesperados.

Caso encontre algum problema, bug ou comportamento inesperado, entre em nosso servidor do Discord e faça um relato.

**Discord:** https://discord.gg/CQHStSU3Nn

---

# DiscordBridge

Integração entre **SA-MP, Pawn e Discord** através de um plugin desenvolvido em **C++**.

```text
DiscordBridge v0.0.9
```
