#include "bot_logic.h"
#include <WiFi.h>
#include "secrets.h"
#include "sensors.h" // Import sensor agar bisa baca sharedPH

void handleNewMessages(int numNewMessages, UniversalTelegramBot& bot) {
    for (int i = 0; i < numNewMessages; i++) {
        String chat_id = String(bot.messages[i].chat_id);
        String text = bot.messages[i].text;
        String from_name = bot.messages[i].from_name;

        // 1. SECURITY CHECK (Whitelist)
        if (chat_id != CHAT_ID) {
            bot.sendMessage(chat_id, "⛔ Akses Ditolak. ID Anda: " + chat_id, "");
            continue;
        }

        // 2. LOGIKA MENU (/start)
        if (text == "/start") {
            String welcome = "👋 Halo " + from_name + "!\nSistem Monitoring Air Online.\nCore System: FreeRTOS Enabled.";
            
            // Layout Tombol Keyboard
            String keyboardJson = "[[\"💧 Cek pH\", \"🌡 Cek Suhu\"],[\"📊 Laporan Lengkap\", \"/help\"]]";
            bot.sendMessageWithReplyKeyboard(chat_id, welcome, "", keyboardJson, true);
        }

        // 3. CEK PH (Data Instan dari Variabel Global)
        else if (text == "💧 Cek pH") {
            String status = (sharedPH < 6.5 || sharedPH > 8.0) ? "⚠️ (Perlu Tindakan)" : "✅ (Normal)";
            String msg = "Status pH Air:\nNilai: *" + String(sharedPH, 1) + "*\nStatus: " + status;
            bot.sendMessage(chat_id, msg, "Markdown");
        }

        // 4. CEK SUHU
        else if (text == "🌡 Cek Suhu") {
             String msg = "Suhu Air Saat Ini: *" + String(sharedTemp, 1) + "°C*";
             bot.sendMessage(chat_id, msg, "Markdown");
        }

        // 5. LAPORAN LENGKAP
        else if (text == "📊 Laporan Lengkap") {
            String msg = "*📈 DASHBOARD KOLAM*\n";
            msg += "--------------------\n";
            msg += "💧 pH Level : " + String(sharedPH, 1) + "\n";
            msg += "🌡 Temperatur : " + String(sharedTemp, 1) + "°C\n";
            msg += "📡 WiFi Signal : " + String(WiFi.RSSI()) + " dBm\n";
            msg += "⏳ Uptime : " + String(millis()/1000) + " detik";
            bot.sendMessage(chat_id, msg, "Markdown");
        }

        else if (text == "/help") {
            bot.sendMessage(chat_id, "Gunakan tombol menu. Jika tombol hilang, ketik /start", "");
        }
    }
}