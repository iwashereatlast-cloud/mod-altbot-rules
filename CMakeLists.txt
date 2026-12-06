# mod-altbot-rules - AzerothCore module build registration.
#
# AzerothCore's module system discovers modules/<name>/src automatically:
# with -DMODULES=static the sources are globbed into the static `modules`
# library (see modules/CMakeLists.txt, CollectSourceFiles) and each module's
# src/ is added to the target's PUBLIC include directories, which is why
# mod-playerbots headers (PlayerbotAI.h, Strategy.h, ...) are includable by
# bare name here. This file mirrors the reference playerbots-extension
# module (mod-dungeon-clear); script registration happens through the
# generated loader calling Addmod_altbot_rulesScripts() (src/AltbotRulesModule.cpp).

AC_ADD_SCRIPT("${CMAKE_CURRENT_LIST_DIR}/src")
