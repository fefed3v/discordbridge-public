# DiscordBridge

**DiscordBridge** é um plugin desenvolvido em **C++** para integrar servidores **SA-MP** ao Discord através de uma API simples para **Pawn**.

O plugin permite utilizar recursos do Discord diretamente dentro de gamemodes e filterscripts, sem precisar implementar manualmente Gateway, WebSocket, REST API, Components ou Interactions.

---

## Versão atual

```text
DiscordBridge v1.0.0
```

A versão `1.0.0` é a primeira versão estável do DiscordBridge.

Principais recursos:

- Slash Commands
- Autocomplete
- Sistema global de Interactions
- Buttons
- Select Menus
- Modals
- Components V2
- Embeds
- Consulta de Guild, Channel, Role, Member e User
- Gerenciamento de membros
- Alteração de nickname
- Gerenciamento do perfil do bot
- Kick, Ban e Unban
- Reconexão automática
- Tratamento de Rate Limits
- Proteção contra flood
- Filas internas limitadas
- Métricas de diagnóstico
- Validação de IDs e payloads

> O suporte estrutural para File Components e File Upload existe na API de Components V2. Upload binário multipart completo ainda não está disponível.

---

## Requisitos

- Servidor SA-MP
- Pawn
- Bot criado no Discord Developer Portal
- Token do bot
- `DiscordBridge.dll` ou `DiscordBridge.so`
- `discordbridge.inc`

Plataformas:

```text
Windows x86
Linux x86
```

---

## Instalação

Coloque o plugin dentro de:

```text
plugins/
```

Windows:

```text
plugins/DiscordBridge.dll
```

Linux:

```text
plugins/DiscordBridge.so
```

Coloque o include em:

```text
pawno/include/discordbridge.inc
```

No `server.cfg`:

### Windows

```text
plugins DiscordBridge
```

### Linux

```text
plugins DiscordBridge.so
```

No gamemode ou filterscript:

```pawn
#include <a_samp>
#include <discordbridge>
```

---

## Configurando o bot

Crie uma aplicação no Discord Developer Portal e adicione um Bot.

```pawn
#define DISCORD_TOKEN "SEU_TOKEN"
#define DISCORD_GUILD "ID_DA_GUILD"
#define DISCORD_CHANNEL "ID_DO_CANAL"
```

> Nunca publique o token real do seu bot. Caso um token seja exposto, regenere-o imediatamente.

---

## Conectando ao Discord

```pawn
public OnGameModeInit()
{
    if (!DBridge_Connect(DISCORD_TOKEN))
    {
        print("[DiscordBridge]: Falha ao iniciar conexao.");
        return 1;
    }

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

## Presence

```pawn
DBridge_SetStatus(DBRIDGE_STATUS_ONLINE);
DBridge_SetActivity(DBRIDGE_ACTIVITY_PLAYING, "SA-MP");
```

Ou:

```pawn
DBridge_SetPresence(DBRIDGE_STATUS_ONLINE, DBRIDGE_ACTIVITY_PLAYING, "Meu Servidor");
```

---

## Mensagens

Enviar:

```pawn
DBridge_SendMessage(DISCORD_CHANNEL, "Servidor iniciado!");
```

Editar:

```pawn
DBridge_EditMessage(channelId, messageId, "Mensagem editada.");
```

Excluir:

```pawn
DBridge_DeleteMessage(channelId, messageId);
```

Receber mensagens:

```pawn
public DBridge_OnMessageCreate(const userId[], const channelId[], const message[])
{
    printf("%s: %s", userId, message);
    return 1;
}
```

---

## Embeds

```pawn
new DBridge_Embed:embed = DBridge_CreateEmbed();

if (embed == DBridge_Embed_Invalid)
{
    return 1;
}

DBridge_EmbedSetTitle(embed, "DiscordBridge");
DBridge_EmbedSetDescription(embed, "Servidor online.");
DBridge_EmbedSetColor(embed, 0x5865F2);
DBridge_EmbedAddField(embed, "Versao", "v1.0.0", true);
DBridge_EmbedAddField(embed, "Status", "Online", true);

DBridge_SendEmbed(DISCORD_CHANNEL, embed);
DBridge_DestroyEmbed(embed);
```

---

## Slash Commands

```pawn
new DBridge_Command:command = DBridge_CreateCommand("status", "Mostra o status do servidor.");
DBridge_CommandAddOption(command, DBRIDGE_OPTION_USER, "usuario", "Usuario do Discord", true);
DBridge_SetCommandGuild(DISCORD_GUILD, true);
DBridge_DeployCommands(DISCORD_GUILD);
```

Opções disponíveis:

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

---

## Interactions

Para novos projetos, use o callback global:

```pawn
public DBridge_OnInteraction(DBridge_InteractionType:type, const userId[], const guildId[], const channelId[], const key[], const interactionId[], const interactionToken[])
{
    switch (type)
    {
        case DBRIDGE_INTERACTION_COMMAND: printf("Command: %s", key);
        case DBRIDGE_INTERACTION_BUTTON: printf("Button: %s", key);
        case DBRIDGE_INTERACTION_SELECT: printf("Select: %s", key);
        case DBRIDGE_INTERACTION_MODAL: printf("Modal: %s", key);
        case DBRIDGE_INTERACTION_AUTOCOMP: printf("Autocomplete: %s", key);
    }
    return 1;
}
```

Resposta privada:

```pawn
DBridge_RespondInteraction(interactionId, interactionToken, "Somente voce pode ver.", true);
```

Resposta pública:

```pawn
DBridge_RespondInteraction(interactionId, interactionToken, "Mensagem publica.", false);
```

---

## Buttons

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
new DBridge_Button:button = DBridge_CreateButton();

DBridge_ButtonSetCustomId(button, "server_status");
DBridge_ButtonSetLabel(button, "Status");
DBridge_ButtonSetStyle(button, DBRIDGE_BUTTON_SUCCESS);
DBridge_ButtonSetEmoji(button, "✅");

DBridge_ActionRowAddButton(row, button);
DBridge_SendComponents(DISCORD_CHANNEL, row);

DBridge_DestroyButton(button);
DBridge_DestroyActionRow(row);
```

Estilos:

```pawn
DBRIDGE_BUTTON_PRIMARY
DBRIDGE_BUTTON_SECONDARY
DBRIDGE_BUTTON_SUCCESS
DBRIDGE_BUTTON_DANGER
DBRIDGE_BUTTON_LINK
DBRIDGE_BUTTON_PREMIUM
```

---

## Select Menu

```pawn
new DBridge_ActionRow:row = DBridge_CreateActionRow();
new DBridge_SelectMenu:select = DBridge_CreateSelectMenu();

DBridge_SelectMenuSetCustomId(select, "server_select");
DBridge_SelectSetPlaceholder(select, "Escolha uma opcao");
DBridge_SelectMenuSetRange(select, 1, 1);
DBridge_SelectMenuAddOption(select, "Status", "status");
DBridge_SelectMenuAddOption(select, "Players", "players");

DBridge_ActionRowSetSelectMenu(row, select);
DBridge_SendComponents(DISCORD_CHANNEL, row);

DBridge_DestroySelectMenu(select);
DBridge_DestroyActionRow(row);
```

---

## Modal

```pawn
new DBridge_Modal:modal = DBridge_CreateModal();

DBridge_ModalSetCustomId(modal, "register_modal");
DBridge_ModalSetTitle(modal, "Cadastro");
DBridge_ModalAddTextInput(modal, "nickname", "Nickname", DBRIDGE_TEXT_INPUT_SHORT, "Digite seu nickname", "", true, 3, 24);

DBridge_ShowModal(interactionId, interactionToken, modal);
DBridge_DestroyModal(modal);
```

---

## Components V2

```pawn
new container = DBridge_CreateComponent(DBRIDGE_COMPONENT_CONTAINER);
new title = DBridge_CreateComponent(DBRIDGE_COMPONENT_TEXT_DISPLAY);

DBridge_ComponentSetAccent(container, 0x5865F2);
DBridge_ComponentSetContent(title, "# DiscordBridge v1.0.0");

DBridge_ComponentAdd(container, title);
DBridge_SendComponent(DISCORD_CHANNEL, container);

DBridge_DestroyComponent(title);
DBridge_DestroyComponent(container);
```

Principais tipos:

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

## Discord Data

As funções `Fetch` são assíncronas:

```pawn
DBridge_FetchGuild(DISCORD_GUILD);
DBridge_FetchChannel(DISCORD_CHANNEL);
DBridge_FetchRole(DISCORD_GUILD, roleId);
DBridge_FetchMember(DISCORD_GUILD, userId);
DBridge_FetchUser(userId);
```

---

## Data State

Alguns dados podem ainda não estar disponíveis no cache:

```pawn
DBRIDGE_DATA_UNKNOWN
DBRIDGE_DATA_FALSE
DBRIDGE_DATA_TRUE
```

Exemplo:

```pawn
new DBridge_DataState:state = DBridge_GetUserBotState(userId);

switch (state)
{
    case DBRIDGE_DATA_UNKNOWN: print("Informacao ainda nao disponivel.");
    case DBRIDGE_DATA_FALSE: print("Usuario nao e bot.");
    case DBRIDGE_DATA_TRUE: print("Usuario e bot.");
}
```

---

## Gerenciamento de membros

```pawn
DBridge_SetMemberNick(DISCORD_GUILD, userId, "Novo Nickname");
DBridge_AddMemberRole(DISCORD_GUILD, userId, roleId);
DBridge_RemoveMemberRole(DISCORD_GUILD, userId, roleId);
DBridge_KickMember(DISCORD_GUILD, userId, "Motivo");
DBridge_BanMember(DISCORD_GUILD, userId, 0, "Motivo");
DBridge_UnbanMember(DISCORD_GUILD, userId, "Motivo");
```

> As permissões e a hierarquia de cargos configuradas no Discord continuam sendo aplicadas normalmente.

---

## Perfil do Bot

```pawn
DBridge_SetBotUsername("DiscordBridge");
DBridge_SetBotAvatar(imageData);
DBridge_SetBotBanner(imageData);
```

---

## Debug

```pawn
DBridge_SetDebug(true);
```

---

## Métricas

```pawn
DBridge_GetDroppedEvents();
DBridge_GetDroppedRequests();
DBridge_GetProcessedEvents();
DBridge_GetRateLimits();
DBridge_GetReconnects();
DBridge_GetHttpErrors();
```

---

## Estabilidade

A versão `1.0.0` inclui:

- Filas limitadas
- Controle de eventos por tick
- Priorização de Interactions
- Proteção contra flood
- Limite de handles
- Validação de IDs
- Validação de payloads
- Retry de HTTP `429`
- Retry de erros HTTP temporários
- Reconexão automática do Gateway
- Proteção contra respostas duplicadas
- Controle seguro de shutdown

---

## Compatibilidade

Callbacks antigos continuam disponíveis:

```text
DBridge_OnButtonClick
DBridge_OnButtonInteraction
DBridge_OnSelectMenu
DBridge_OnModalSubmit
DBridge_OnSlashCommand
DBridge_OnAutocomplete
```

Para novos projetos, prefira:

```pawn
DBridge_OnInteraction()
```

---

## Segurança

Nunca publique:

- Token do bot
- Senhas
- Credenciais
- Chaves privadas
- Arquivos `.env`
- Tokens de APIs
- Dados sensíveis de banco de dados

Caso um token seja exposto, regenere-o imediatamente.

---

## Limitações conhecidas

- Upload binário multipart completo
- Expansão da compatibilidade com open.mp
- Mais APIs do Discord
- Mais testes automatizados
- Expansão dos Components V2

---

## Roadmap

- Webhooks
- Reactions
- Threads
- Attachments completos
- Upload multipart
- Mais getters
- Mais operações de gerenciamento
- Melhor integração com open.mp
- Expansão da versão Linux
- Mais ferramentas de diagnóstico
- Mais testes automatizados

---

## Suporte

Encontrou algum bug ou comportamento inesperado?

Entre no nosso servidor do Discord e envie um relato.

**Discord:** https://discord.gg/CQHStSU3Nn

---

## DiscordBridge

Integração entre **SA-MP, Pawn e Discord** através de um plugin desenvolvido em **C++**.

```text
DiscordBridge v1.0.0
```
