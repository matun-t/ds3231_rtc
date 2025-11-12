#include <arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ArduinoOTA.h>
#include "RTClib.h"
#include <time.h>

RTC_DS3231 rtc;
char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
unsigned long jst = 9 * 3600;

void splitString(String data, char delimiter, String results[], int maxParts) {
    int start = 0;
    int end = data.indexOf(delimiter);
    int index = 0;

    while (end >= 0 && index < maxParts - 1) {
        results[index++] = data.substring(start, end);
        start = end + 1;
        end = data.indexOf(delimiter, start);
    }

    // 最後の要素を追加
    results[index++] = data.substring(start);

    // 残りを空文字で埋める
    for (; index < maxParts; index++) {
        results[index] = "";
    }
}


void setup() {
    Serial.begin(115200);

    WiFiManager wm;
    bool res = wm.autoConnect();
    if (!res) {
        Serial.println("Failed to connect and hit timeout");
        delay(3000);
        ESP.restart();
    }
    Serial.println("Connected to WiFi");

    configTzTime("JST-9", "pool.ntp.org", "time.nist.gov");
    delay(5000);

    String mac[6];
    splitString(WiFi.macAddress(), ':', mac, 6);
    String hostname = "ESP8266-" + mac[3] + mac[4] + mac[5];
    Serial.println(hostname);

    ArduinoOTA.setHostname(hostname.c_str());
    ArduinoOTA.begin();

    if (! rtc.begin()) {
        Serial.println("Couldn't find RTC");
        Serial.flush();
        while (1) delay(10);
    }
    Serial.println("RTC found");
    time_t ti = time(nullptr);
    rtc.adjust(DateTime(ti+jst));
}

void loop () {
    ArduinoOTA.handle();

    DateTime now = rtc.now();

    Serial.print(now.year(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.day(), DEC);
    Serial.print(" (");
    Serial.print(daysOfTheWeek[now.dayOfTheWeek()]);
    Serial.print(") ");
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.print(now.second(), DEC);
    Serial.println();

    Serial.print("Temperature: ");
    Serial.print(rtc.getTemperature());
    Serial.println(" C");

    Serial.println();
    delay(1000);
}