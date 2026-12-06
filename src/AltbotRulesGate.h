/*
 * mod-altbot-rules - AltbotRulesGate.h
 *
 * Compile-time proof of mod-playerbots access: this header includes
 * mod-playerbots' own PlayerbotAI.h and evaluates the module gate against
 * it. No mod-playerbots source is modified; the module only links against
 * the classes compiled into the shared `modules` static library.
 */

#ifndef MOD_ALTBOT_RULES_GATE_H
#define MOD_ALTBOT_RULES_GATE_H

#include "PlayerbotAI.h"

class PlayerbotAI;

// Gate: only act when the bot has a real (human) player as its master.
inline bool AltbotRulesHasRealPlayerMaster(PlayerbotAI* botAI)
{
    return botAI && IsRealPlayer(botAI->GetMaster());
}

#endif
