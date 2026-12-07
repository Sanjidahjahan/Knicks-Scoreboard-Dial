#include <ArduinoJson.h>
#include <ESP32Servo.h>

#include <TFT_eSPI.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

TFT_eSPI tft = TFT_eSPI();
Servo resultServo; 

const char* ssid = "Barnard Guest";
const char* password = "";
const char* apiKey = "92b9939b-890d-4985-888c-4690a6daf17a";

// SERVO DIAL POSITIONS
const int WIN_ANGLE = 45;
const int LOSE_ANGLE = 130;
const int TIED_ANGLE = 0;
const int WAITING_ANGLE = 90;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // SERVO SETUP
  resultServo.setPeriodHertz(50);
  resultServo.attach(27, 500, 2400);
  resultServo.write(WAITING_ANGLE);

  // DISPLAY SETUP
  pinMode(4, OUTPUT);
  digitalWrite(4, HIGH);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Connecting...", 15, 50, 2);

  // WIFI CONNECTION
  WiFi.begin(ssid, password);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(250);
    attempts++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    tft.fillScreen(TFT_BLACK);
    tft.drawString("WiFi failed!", 15, 50, 2);
    return;
  }

  // API CONNECTION
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  String url = "https://api.balldontlie.io/v1/games";
  url += "?team_ids%5B%5D=20";
  url += "&start_date=2026-10-01";
  url += "&end_date=2026-12-03";
  url += "&per_page=100";

  http.begin(client, url);
  http.addHeader("Authorization", apiKey);

  int httpCode = http.GET();

  if (httpCode == 200) {
    String response = http.getString();

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);

    if (!error) {
      JsonObject latestGame;

      // FIND THE LATEST KNICKS GAME
      for (JsonObject game : doc["data"].as<JsonArray>()) {
        if (latestGame.isNull() ||
            strcmp(game["date"] | "", latestGame["date"] | "") > 0) {
          latestGame = game;
        }
      }

      if (!latestGame.isNull()) {

        String homeTeam = latestGame["home_team"]["abbreviation"] | "";
        String visitorTeam = latestGame["visitor_team"]["abbreviation"] | "";

        int homeScore = latestGame["home_team_score"] | 0;
        int visitorScore = latestGame["visitor_team_score"] | 0;

        int knicksScore;
        int opponentScore;
        String opponent;

        String gameStatus = latestGame["status"] | "";
        String statusState = latestGame["status_state"] | "";

        // IDENTIFY KNICKS SCORE
        if (homeTeam == "NYK") {
          knicksScore = homeScore;
          opponentScore = visitorScore;
          opponent = visitorTeam;
        } else {
          knicksScore = visitorScore;
          opponentScore = homeScore;
          opponent = homeTeam;
        }

        // CHECK GAME RESULT
        int difference = knicksScore - opponentScore;

        String result = "TIED";

        if (difference > 0) {
          result = "WIN";
        }
        else if (difference < 0) {
          result = "LOSE";
        }

        // CHECK IF GAME IS FINAL
        bool isFinal = (statusState == "final" || gameStatus == "Final");

        // SERVO MOVEMENT
        if (isFinal) {

          if (difference > 0) {
            resultServo.write(WIN_ANGLE);
          }
          else if (difference < 0) {
            resultServo.write(LOSE_ANGLE);
          }
          else {
            resultServo.write(TIED_ANGLE);
          }

        } else {
          resultServo.write(WAITING_ANGLE);
        }

        // SERIAL MONITOR
        Serial.println("Latest Knicks Game:");
        Serial.println("Date: " + String(latestGame["date"].as<const char*>()));
        Serial.println("Opponent: " + opponent);
        Serial.println("Knicks: " + String(knicksScore));
        Serial.println("Opponent Score: " + String(opponentScore));
        Serial.println("Game Status: " + gameStatus);
        Serial.println("Result: " + result);

        // NYK GAME CENTER DISPLAY
        uint16_t navy = tft.color565(0, 64, 109);
        uint16_t accentBlue = tft.color565(38, 151, 245);

        tft.fillScreen(navy);

        // HEADER
        tft.fillCircle(10, 12, 3, TFT_GREEN);

        tft.setTextColor(TFT_LIGHTGREY, navy);
        tft.drawString("NYK GAME CENTER", 19, 8, 1);

        // FINAL / LIVE BOX
        String badgeText = "FINAL";

        if (statusState == "in_progress") {
          badgeText = "LIVE";
        }
        else if (!isFinal) {
          badgeText = "UPCOMING";
        }

        tft.fillRoundRect(190, 6, 44, 16, 4, TFT_RED);

        tft.setTextColor(TFT_WHITE, TFT_RED);
        tft.drawCentreString(badgeText, 212, 10, 1);

        // HEADER DIVIDER
        tft.drawFastHLine(5, 29, 230, accentBlue);

        // TEAM NAMES
        tft.setTextColor(TFT_ORANGE, navy);
        tft.drawString("KNICKS", 7, 38, 2);

        tft.setTextColor(TFT_GREEN, navy);
        tft.drawRightString(opponent, 233, 38, 2);

        // SCORES
        tft.setTextColor(TFT_WHITE, navy);
        tft.drawString(String(knicksScore), 7, 59, 4);
        tft.drawRightString(String(opponentScore), 233, 59, 4);

        // FOOTER DIVIDER
        tft.drawFastHLine(5, 106, 230, accentBlue);

        // FOOTER TEXT
        tft.setTextColor(TFT_LIGHTGREY, navy);
        tft.drawString("MSG - NEW YORK", 7, 115, 1);

        // KNICKS POINT DIFFERENCE
        String marginText;
        uint16_t marginColor;

        if (difference > 0) {
          marginText = "NYK +" + String(difference) + "pts";
          marginColor = TFT_GREEN;
        }
        else if (difference < 0) {
          marginText = "NYK " + String(difference) + "pts";
          marginColor = TFT_RED;
        }
        else {
          marginText = "NYK TIED";
          marginColor = TFT_WHITE;
        }

        tft.setTextColor(marginColor, navy);
        tft.drawRightString(marginText, 233, 115, 1);

      } else {
        Serial.println("No Knicks games found.");
      }

    } else {
      Serial.println("JSON parsing failed.");
    }

  } else {
    Serial.println("API request failed: " + String(httpCode));
  }

  http.end();
}

void loop() {
}
