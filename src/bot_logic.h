#ifndef BOT_LOGIC_H
#define BOT_LOGIC_H
#include <Arduino.h>
#include <UniversalTelegramBot.h>

void handleNewMessages(int numNewMessages, UniversalTelegramBot& bot);

#endif