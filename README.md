# mod-altbot-rules

A standalone AzerothCore module that extends mod-playerbots with zero edits to
the playerbots source. It subclasses playerbots' Strategy and Action classes,
links against them inside the shared static modules library, and only acts on
bots whose master is a real player (IsRealPlayer(botAI->GetMaster())).

## Requirements

- AzerothCore with modules/mod-playerbots present and built with -DMODULES=static.

## Install

1. Clone this repo into modules/mod-altbot-rules/ of your AzerothCore checkout.
2. Re-run CMake and rebuild worldserver (cmake --build build --target worldserver).
3. Optionally copy conf/mod_altbot_rules.conf.dist to mod_altbot_rules.conf.

## What it does

- Logs `mod-altbot-rules loaded` at worldserver startup (WorldScript OnStartup).
- Adds the `.altbot list` chat command, which prints every online bot that currently has a real player as master, using playerbots' own bot registry (sRandomPlayerbotMgr) and the IsRealPlayer(GetMaster()) gate.
- Provides AltbotRulesStrategy / AltbotRulesAction, playerbots engine subclasses whose behavior is gated on the same real-player-master check.

## Configuration

conf/mod_altbot_rules.conf.dist:

```
AltbotRules.Enabled = 1
```

## Removal

Delete `modules/mod-altbot-rules/` and re-run CMake + rebuild; the server returns
to its previous state.
