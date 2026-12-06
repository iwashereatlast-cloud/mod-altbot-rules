/*
 * mod-altbot-rules - AltbotRulesAction.h
 *
 * Subclass of mod-playerbots' Action base class, defined entirely in this
 * module (zero edits to modules/mod-playerbots).
 */

#ifndef MOD_ALTBOT_RULES_ACTION_H
#define MOD_ALTBOT_RULES_ACTION_H

#include "Action.h"

class PlayerbotAI;

class AltbotRulesAction : public Action
{
public:
    AltbotRulesAction(PlayerbotAI* botAI) : Action(botAI, "altbot rules") {}

    bool isUseful() override;
    bool Execute(Event event) override;
};

#endif
