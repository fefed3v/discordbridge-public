# DiscordBridge

**DiscordBridge** é um plugin desenvolvido em C++ para integrar servidores **SA-MP & Open.MP** com o Discord através de uma API simples para Pawn.

O objetivo do projeto é permitir que gamemodes e filterscripts utilizem recursos do Discord diretamente pelo Pawn, sem precisar implementar manualmente Gateway, HTTP, WebSocket ou tratamento das interações da API do Discord.

> DiscordBridge está atualmente em desenvolvimento. A API pode sofrer alterações durante as versões `0.0.4`.

---

## Funcionalidades

Atualmente o DiscordBridge possui suporte para:

- Conexão de bot com o Discord
- Discord Gateway
- Status do bot
- Activities
- Envio de mensagens
- Edição de mensagens
- Exclusão de mensagens
- Embeds
- Fields em embeds
- Author
- Footer
- Thumbnail
- Images
- Buttons
- Button interactions
- Select Menus
- Select Menu options
- Modals
- Text Inputs
- Modal Submit
- Respostas de interações
- Mensagens Ephemeral
- Eventos de mensagens
- Eventos de membros
- Callbacks Pawn
- Integração assíncrona com a API do Discord

---

# Requisitos

Para utilizar o plugin você precisa de:

- Servidor SA-MP
- Pawn
- Bot criado no Discord Developer Portal
- Token do bot
- DiscordBridge.dll
- discordbridge.inc

---

# Instalação

Coloque o plugin:

```text
DiscordBridge.dll
```

dentro da pasta:

```text
plugins/
```

Coloque a include:

```text
discordbridge.inc
```

dentro de:

```text
pawno/include/
```

ou na pasta de includes utilizada pelo seu compilador Pawn.

Depois adicione no `server.cfg`:

```text
plugins DiscordBridge
```

Se já possuir outros plugins:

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

Crie uma aplicação no Discord Developer Portal e adicione um Bot à aplicação.

Copie o token do bot e defina no seu gamemode:

```pawn
#define DISCORD_TOKEN "SEU_TOKEN"
#define DISCORD_CHANNEL "ID_DO_CANAL"
```

> Nunca publique o token real do seu bot no GitHub ou em outros locais públicos.

Para projetos públicos, é recomendado carregar o token através de um arquivo de configuração externo.

---

# Conectando ao Discord

A conexão pode ser iniciada em `OnGameModeInit`:

```pawn
public OnGameModeInit()
{
    if (!DBridge_Connect(DISCORD_TOKEN))
    {
        print("[DiscordBridge]: Falha ao conectar o bot.");
        return 1;
    }

    print("[DiscordBridge]: Conectando ao Discord...");
    return 1;
}
```

Quando o bot estiver completamente conectado ao Gateway:

```pawn
public DBridge_OnReady()
{
    print("[DiscordBridge]: Bot conectado e pronto!");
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

# Version

É possível consultar a versão do plugin através do Pawn:

```pawn
printf(
    "DiscordBridge v%d.%d.%d",
    DBridge_GetVersionMajor(),
    DBridge_GetVersionMinor(),
    DBridge_GetVersionPatch()
);
```

Versão atual:

```text
0.0.4
```

---

# Presence

O DiscordBridge permite alterar o status e a atividade do bot.

## Status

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

Activities disponíveis:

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

Também é possível definir status e atividade de uma vez:

```pawn
DBridge_SetPresence(DBRIDGE_STATUS_ONLINE, DBRIDGE_ACTIVITY_PLAYING, "Meu Servidor");
```

Para remover a atividade:

```pawn
DBridge_ClearActivity();
```

---

# Mensagens

## Enviar mensagem

```pawn
DBridge_SendMessage(DISCORD_CHANNEL, "Servidor iniciado!");
```

Quando a mensagem for enviada:

```pawn
public DBridge_OnMessageSent(bool:success, const channelId[], const messageId[])
{
    printf("Mensagem enviada: %d", success);
    printf("Canal: %s", channelId);
    printf("Mensagem ID: %s", messageId);
    return 1;
}
```

---

## Editar mensagem

```pawn
DBridge_EditMessage(channelId, messageId, "Nova mensagem");
```

Callback:

```pawn
public DBridge_OnMessageEdited(bool:success, const channelId[], const messageId[])
{
    printf("Mensagem editada: %d", success);
    return 1;
}
```

---

## Excluir mensagem

```pawn
DBridge_DeleteMessage(channelId, messageId);
```

Callback:

```pawn
public DBridge_OnMessageDeleted(bool:success, const channelId[], const messageId[])
{
    printf("Mensagem removida: %d", success);
    return 1;
}
```

---

# Recebendo mensagens

Quando uma mensagem for enviada em um canal acessível pelo bot:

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

Para criar um embed:

```pawn
new DBridge_Embed:embed = DBridge_CreateEmbed();
```

É recomendado verificar se a criação foi realizada:

```pawn
if (embed == DBridge_Embed_Invalid)
{
    print("Nao foi possivel criar o embed.");
    return 1;
}
```

---

## Configurando Embed

```pawn
DBridge_EmbedSetTitle(embed, "Discord Bridge");
DBridge_EmbedSetDescription(embed, "Meu primeiro embed!");
DBridge_EmbedSetColor(embed, 0x5865F2);
```

---

## Author

```pawn
DBridge_EmbedSetAuthor(embed, "Discord Bridge");
```

Com URL e ícone:

```pawn
DBridge_EmbedSetAuthor(embed, "Discord Bridge", "https://example.com", "https://example.com/icon.png");
```

Remover:

```pawn
DBridge_EmbedClearAuthor(embed);
```

---

## Footer

```pawn
DBridge_EmbedSetFooter(embed, "Discord Bridge v0.0.4");
```

Com ícone:

```pawn
DBridge_EmbedSetFooter(embed, "Discord Bridge", "https://example.com/icon.png");
```

---

## Thumbnail

```pawn
DBridge_EmbedSetThumbnail(embed, "https://example.com/image.png");
```

Remover:

```pawn
DBridge_EmbedClearThumbnail(embed);
```

---

## Image

```pawn
DBridge_EmbedSetImage(embed, "https://example.com/banner.png");
```

Remover:

```pawn
DBridge_EmbedClearImage(embed);
```

---

# Embed Fields

Adicionar field:

```pawn
DBridge_EmbedAddField(embed, "Status", "Online");
```

Field inline:

```pawn
DBridge_EmbedAddField(embed, "Status", "Online", true);
DBridge_EmbedAddField(embed, "Players", "50/100", true);
```

Limpar fields:

```pawn
DBridge_EmbedClearFields(embed);
```

---

# Enviando Embed

Depois de configurar:

```pawn
DBridge_SendEmbed(DISCORD_CHANNEL, embed);
```

Callback:

```pawn
public DBridge_OnEmbedSent(bool:success, const channelId[], const messageId[])
{
    printf("Embed enviado: %d", success);
    printf("Message ID: %s", messageId);
    return 1;
}
```

Depois que o objeto não for mais necessário:

```pawn
DBridge_DestroyEmbed(embed);
```

Exemplo completo:

```pawn
new DBridge_Embed:embed = DBridge_CreateEmbed();

DBridge_EmbedSetTitle(embed, "Meu Servidor");
DBridge_EmbedSetDescription(embed, "Servidor iniciado.");
DBridge_EmbedSetColor(embed, 0x5865F2);
DBridge_EmbedAddField(embed, "Status", "Online", true);
DBridge_EmbedAddField(embed, "Players", "0/100", true);
DBridge_EmbedSetFooter(embed, "DiscordBridge");

DBridge_SendEmbed(DISCORD_CHANNEL, embed);
DBridge_DestroyEmbed(embed);
```

---

# Buttons

O DiscordBridge suporta os estilos de botão:

```pawn
DBRIDGE_BUTTON_PRIMARY
DBRIDGE_BUTTON_SECONDARY
DBRIDGE_BUTTON_SUCCESS
DBRIDGE_BUTTON_DANGER
DBRIDGE_BUTTON_LINK
```

Criando um botão:

```pawn
new DBridge_Button:button = DBridge_CreateButton();
```

Configurando:

```pawn
DBridge_ButtonSetLabel(button, "Confirmar");
DBridge_ButtonSetCustomId(button, "confirm");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_SUCCESS);
```

Também é possível definir emoji:

```pawn
DBridge_ButtonSetEmoji(button, "👍");
```

Ou desabilitar:

```pawn
DBridge_ButtonSetDisabled(button, true);
```

---

# Action Rows

Componentes precisam ser adicionados em uma Action Row.

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();

DBridge_ActionRowAddButton(row, button);
DBridge_SendComponents(DISCORD_CHANNEL, row);
```

Depois:

```pawn
DBridge_DestroyActionRow(row);
DBridge_DestroyButton(button);
```

---

# Button Interaction

Quando alguém clicar em um botão:

```pawn
public DBridge_OnButtonInteraction(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[])
{
    if (!strcmp(customId, "confirm", true))
    {
        DBridge_RespondInteraction(interactionId, interactionToken, "Confirmado!", true);
    }

    return 1;
}
```

---

# Ephemeral Messages

Uma resposta ephemeral é visível somente para o usuário que executou a interação.

```pawn
DBridge_RespondInteraction(interactionId, interactionToken, "Somente voce pode ver isso.", true);
```

Para uma resposta normal:

```pawn
DBridge_RespondInteraction(interactionId, interactionToken, "Mensagem publica.", false);
```

---

# Select Menus

Criando:

```pawn
new DBridge_SelectMenu:menu = DBridge_CreateSelectMenu();
```

Configurando:

```pawn
DBridge_SelectMenuSetCustomId(menu, "server_select");
DBridge_SelectSetPlaceholder(menu, "Selecione um servidor");
DBridge_SelectMenuSetRange(menu, 1, 1);
```

Adicionando opções:

```pawn
DBridge_SelectMenuAddOption(menu, "SA-MP", "samp", "Servidor SA-MP");
DBridge_SelectMenuAddOption(menu, "open.mp", "openmp", "Servidor open.mp");
DBridge_SelectMenuAddOption(menu, "MTA:SA", "mta", "Servidor MTA:SA");
```

Criando a Action Row:

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();

DBridge_ActionRowSetSelectMenu(row, menu);
DBridge_SendComponents(DISCORD_CHANNEL, row);
```

---

# Select Menu Callback

```pawn
public DBridge_OnSelectMenu(const userId[], const channelId[], const customId[], const value[], const interactionId[], const interactionToken[])
{
    if (strcmp(customId, "server_select", true))
    {
        return 1;
    }

    if (!strcmp(value, "samp", true))
    {
        DBridge_RespondInteraction(interactionId, interactionToken, "Voce selecionou SA-MP.", true);
    }

    if (!strcmp(value, "openmp", true))
    {
        DBridge_RespondInteraction(interactionId, interactionToken, "Voce selecionou open.mp.", true);
    }

    return 1;
}
```

---

# Modals

Modals permitem abrir formulários diretamente no Discord.

Criando:

```pawn
new DBridge_Modal:modal = DBridge_CreateModal();
```

Configurando:

```pawn
DBridge_ModalSetCustomId(modal, "register");
DBridge_ModalSetTitle(modal, "Cadastro");
```

---

# Text Inputs

Existem dois estilos:

```pawn
DBRIDGE_TEXT_INPUT_SHORT
DBRIDGE_TEXT_INPUT_PARAGRAPH
```

Campo simples:

```pawn
DBridge_ModalAddTextInput(modal, "nickname", "Nickname", DBRIDGE_TEXT_INPUT_SHORT, "Digite seu nickname", "", true, 3, 32);
```

Campo de texto maior:

```pawn
DBridge_ModalAddTextInput(modal, "description", "Descricao", DBRIDGE_TEXT_INPUT_PARAGRAPH, "Digite uma descricao", "", false, 0, 500);
```

---

# Abrindo um Modal

Um Modal precisa ser aberto em resposta a uma interação.

Exemplo utilizando um botão:

```pawn
public DBridge_OnButtonInteraction(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[])
{
    if (strcmp(customId, "open_register", true))
    {
        return 1;
    }

    new DBridge_Modal:modal = DBridge_CreateModal();

    if (modal == DBridge_Modal_Invalid)
    {
        return 1;
    }

    DBridge_ModalSetCustomId(modal, "register");
    DBridge_ModalSetTitle(modal, "Cadastro");

    DBridge_ModalAddTextInput(modal, "nickname", "Nickname", DBRIDGE_TEXT_INPUT_SHORT, "Digite seu nickname", "", true, 3, 32);
    DBridge_ModalAddTextInput(modal, "email", "Email", DBRIDGE_TEXT_INPUT_SHORT, "Digite seu email", "", true, 5, 100);
    DBridge_ModalAddTextInput(modal, "description", "Descricao", DBRIDGE_TEXT_INPUT_PARAGRAPH, "Digite uma descricao", "", false, 0, 500);

    DBridge_ShowModal(interactionId, interactionToken, modal);
    DBridge_DestroyModal(modal);

    return 1;
}
```

---

# Recebendo dados de um Modal

Quando o usuário clicar em **Enviar**, será chamado:

```pawn
public DBridge_OnModalSubmit(const userId[], const channelId[], const customId[], const interactionId[], const interactionToken[])
{
    if (strcmp(customId, "register", true))
    {
        return 1;
    }

    new nickname[33];
    new email[101];
    new description[501];

    DBridge_ModalGetValue("nickname", nickname, sizeof nickname);
    DBridge_ModalGetValue("email", email, sizeof email);
    DBridge_ModalGetValue("description", description, sizeof description);

    printf("Nickname: %s", nickname);
    printf("Email: %s", email);
    printf("Descricao: %s", description);

    DBridge_RespondInteraction(interactionId, interactionToken, "Formulario enviado com sucesso.", true);
    return 1;
}
```

---

# Eventos de membros

Quando um membro entrar no servidor Discord:

```pawn
public DBridge_OnGuildMemberAdd(const guildId[], const userId[])
{
    printf("Usuario %s entrou no servidor %s.", userId, guildId);
    return 1;
}
```

Quando sair:

```pawn
public DBridge_OnGuildMemberRemove(const guildId[], const userId[])
{
    printf("Usuario %s saiu do servidor %s.", userId, guildId);
    return 1;
}
```

---

# Gerenciamento de Handles

DiscordBridge utiliza handles para objetos como:

```pawn
DBridge_Embed
DBridge_Button
DBridge_ActionRow
DBridge_SelectMenu
DBridge_Modal
```

Sempre destrua objetos que não serão mais utilizados.

Exemplo:

```pawn
DBridge_DestroyEmbed(embed);
DBridge_DestroyButton(button);
DBridge_DestroyActionRow(row);
DBridge_DestroySelectMenu(menu);
DBridge_DestroyModal(modal);
```

Isso evita manter objetos desnecessários na memória do plugin.

---

# Exemplo completo

```pawn
#include <a_samp>
#include <discordbridge>

#define DISCORD_TOKEN "SEU_TOKEN"
#define DISCORD_CHANNEL "ID_DO_CANAL"

public OnGameModeInit()
{
    if (!DBridge_Connect(DISCORD_TOKEN))
    {
        print("[DiscordBridge]: Falha ao conectar.");
        return 1;
    }

    return 1;
}

public DBridge_OnReady()
{
    print("[DiscordBridge]: Online!");

    new DBridge_Embed:embed = DBridge_CreateEmbed();

    DBridge_EmbedSetTitle(embed, "Discord Bridge");
    DBridge_EmbedSetDescription(embed, "Plugin carregado com sucesso.");
    DBridge_EmbedSetColor(embed, 0x5865F2);
    DBridge_EmbedAddField(embed, "Status", "Online", true);
    DBridge_EmbedAddField(embed, "Sistema", "SA-MP", true);

    DBridge_SendEmbed(DISCORD_CHANNEL, embed);
    DBridge_DestroyEmbed(embed);

    return 1;
}

public OnGameModeExit()
{
    DBridge_Disconnect();
    return 1;
}
```

---

# API

## Connection

```pawn
DBridge_Connect
DBridge_Disconnect
```

## Presence

```pawn
DBridge_SetStatus
DBridge_SetActivity
DBridge_ClearActivity
DBridge_SetPresence
```

## Messages

```pawn
DBridge_SendMessage
DBridge_EditMessage
DBridge_DeleteMessage
```

## Embeds

```pawn
DBridge_CreateEmbed
DBridge_DestroyEmbed
DBridge_EmbedSetTitle
DBridge_EmbedSetDescription
DBridge_EmbedSetUrl
DBridge_EmbedSetColor
DBridge_EmbedSetAuthor
DBridge_EmbedClearAuthor
DBridge_EmbedSetThumbnail
DBridge_EmbedClearThumbnail
DBridge_EmbedSetImage
DBridge_EmbedClearImage
DBridge_EmbedSetFooter
DBridge_EmbedClearFooter
DBridge_EmbedAddField
DBridge_EmbedClearFields
DBridge_EmbedClear
DBridge_SendEmbed
```

## Buttons

```pawn
DBridge_CreateButton
DBridge_DestroyButton
DBridge_ButtonSetLabel
DBridge_ButtonSetCustomId
DBridge_ButtonSetUrl
DBridge_ButtonSetEmoji
DBridge_ButtonSetStyle
DBridge_ButtonSetDisabled
DBridge_ButtonClear
```

## Select Menus

```pawn
DBridge_CreateSelectMenu
DBridge_DestroySelectMenu
DBridge_SelectMenuSetCustomId
DBridge_SelectSetPlaceholder
DBridge_SelectMenuSetRange
DBridge_SelectMenuSetDisabled
DBridge_SelectMenuAddOption
```

## Action Rows

```pawn
DBridge_CreateActionRow
DBridge_DestroyActionRow
DBridge_ActionRowAddButton
DBridge_ActionRowRemoveButton
DBridge_ActionRowSetSelectMenu
DBridge_ActionRowClear
DBridge_SendComponents
```

## Modals

```pawn
DBridge_CreateModal
DBridge_DestroyModal
DBridge_ModalSetCustomId
DBridge_ModalSetTitle
DBridge_ModalAddTextInput
DBridge_ShowModal
DBridge_ModalGetValue
```

## Interactions

```pawn
DBridge_RespondInteraction
```

---

# Callbacks

```pawn
DBridge_OnReady

DBridge_OnMessageCreate
DBridge_OnMessageSent
DBridge_OnMessageEdited
DBridge_OnMessageDeleted

DBridge_OnGuildMemberAdd
DBridge_OnGuildMemberRemove

DBridge_OnEmbedSent
DBridge_OnComponentsSent

DBridge_OnButtonClick
DBridge_OnButtonInteraction

DBridge_OnSelectMenu

DBridge_OnModalSubmit
```

# Segurança

Nunca coloque seu token diretamente em código que será publicado:

```pawn
#define DISCORD_TOKEN "TOKEN_REAL"
```

Não publique:

- token do bot;
- credenciais;
- chaves privadas;
- dados de banco;
- arquivos `.env`.

Se um token for publicado acidentalmente, regenere-o imediatamente no Discord Developer Portal.

---

# Estado do projeto

DiscordBridge ainda está em fase inicial de desenvolvimento.

Versão atual:

```text
v0.0.4
```

A API poderá receber alterações até que o projeto alcance uma versão estável.

---

# DiscordBridge

Integração entre **SA-MP, Open.MP, Pawn e Discord** utilizando um plugin desenvolvido em **C++**.

# Observações

O **DiscordBridge** ainda está em desenvolvimento e pode apresentar bugs ou comportamentos inesperados.

Caso encontre algum problema, erro ou bug durante a utilização do plugin, entre em nosso servidor do Discord e faça um relato. Seu feedback é muito importante para nos ajudar a melhorar o projeto.

**Discord:** https://discord.gg/CQHStSU3Nn
